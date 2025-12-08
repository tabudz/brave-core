// Copyright (c) 2025 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "brave/components/search_query_metrics/search_query_metrics_service_impl.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "base/json/json_writer.h"
#include "base/logging.h"
#include "base/notreached.h"
#include "base/strings/string_util.h"
#include "base/strings/utf_string_conversions.h"
#include "base/task/sequenced_task_runner.h"
#include "base/time/time.h"
#include "base/types/cxx23_to_underlying.h"
#include "base/uuid.h"
#include "brave/components/search_query_metrics/locale/locale_util.h"
#include "brave/components/search_query_metrics/network_client/network_client_callback.h"
#include "brave/components/search_query_metrics/pref_names.h"
#include "brave/components/search_query_metrics/search_query_metrics_allowed_lists.h"
#include "brave/components/search_query_metrics/search_query_metrics_environment_util.h"
#include "brave/components/search_query_metrics/search_query_metrics_feature.h"
#include "brave/components/search_query_metrics/search_query_metrics_queue_item_info.h"
#include "brave/components/search_query_metrics/search_query_metrics_search_engine_util.h"
#include "brave/components/search_query_metrics/search_query_metrics_url_util.h"
#include "build/build_config.h"
#include "components/prefs/pref_service.h"
#include "components/search_engines/default_search_manager.h"
#include "components/variations/pref_names.h"
#include "net/http/http_request_headers.h"
#include "url/gurl.h"

namespace metrics {

namespace {

constexpr std::string_view kBookmarkEntryPoint = "Bookmark";
constexpr std::string_view kDirectEntryPoint = "Direct";
constexpr std::string_view kNTPEntryPoint = "NTP";
constexpr std::string_view kOmniboxHistoryEntryPoint = "Omnibox History";
constexpr std::string_view kOmniboxSearchEntryPoint = "Omnibox Search";
constexpr std::string_view kQuickSearchEntryPoint = "Quick Search";
constexpr std::string_view kShortcutEntryPoint = "Shortcut";
constexpr std::string_view kTopSiteEntryPoint = "Top Site";

constexpr std::string_view kPayloadCountryKey = "country";
constexpr std::string_view kPayloadDefaultSearchEngineKey =
    "defaultSearchEngine";
constexpr std::string_view kPayloadEntryPointKey = "entryPoint";
constexpr std::string_view kPayloadIsDefaultBrowserKey = "isDefaultBrowser";
constexpr std::string_view kPayloadIsFirstQueryKey = "isFirstQuery";
constexpr std::string_view kPayloadLanguageKey = "language";
constexpr std::string_view kPayloadPlatformKey = "platform";
constexpr std::string_view kPayloadSearchEngineKey = "searchEngine";
constexpr std::string_view kPayloadTransactionIdKey = "transactionId";
constexpr std::string_view kPayloadTypeKey = "type";
constexpr std::string_view kPayloadTypeValue = "query";
constexpr char kPayloadAnonymizedValue[] = "Other";

std::optional<std::string_view> EntryPointTypeToString(
    SearchQueryMetricsEntryPointType entry_point_type) {
  switch (entry_point_type) {
    case SearchQueryMetricsEntryPointType::kBookmark: {
      return kBookmarkEntryPoint;
    }

    case SearchQueryMetricsEntryPointType::kDirect: {
      return kDirectEntryPoint;
    }

    case SearchQueryMetricsEntryPointType::kNTP: {
      return kNTPEntryPoint;
    }

    case SearchQueryMetricsEntryPointType::kOmniboxHistory: {
      return kOmniboxHistoryEntryPoint;
    }

    case SearchQueryMetricsEntryPointType::kOmniboxSearch: {
      return kOmniboxSearchEntryPoint;
    }

    case SearchQueryMetricsEntryPointType::kQuickSearch: {
      return kQuickSearchEntryPoint;
    }

    case SearchQueryMetricsEntryPointType::kShortcut: {
      return kShortcutEntryPoint;
    }

    case SearchQueryMetricsEntryPointType::kTopSite: {
      return kTopSiteEntryPoint;
    }

    case SearchQueryMetricsEntryPointType::kOther: {
      return std::nullopt;
    }
  }

  NOTREACHED() << "Unexpected value for entry_point_type: "
               << base::to_underlying(entry_point_type);
}

std::optional<std::string_view> Language() {
  const std::string& language = CurrentLanguageCode();
  if (!kAllowedLanguages.contains(language)) {
    // Other language.
    return std::nullopt;
  }

  return language;
}

std::optional<std::string_view> Platform() {
#if BUILDFLAG(IS_MAC)
  return "macOS";
#elif BUILDFLAG(IS_WIN)
  return "Windows";
#elif BUILDFLAG(IS_LINUX)
  return "Linux";
#elif BUILDFLAG(IS_ANDROID)
  return "Android";
#elif BUILDFLAG(IS_IOS)
  return "iOS";
#else
  return std::nullopt;
#endif
}

std::string TransactionId() {
  return base::Uuid::GenerateRandomV4().AsLowercaseString();
}

}  // namespace

SearchQueryMetricsServiceImpl::SearchQueryMetricsServiceImpl(
    PrefService& prefs,
    PrefService& local_state,
    TemplateURLService* template_url_service,
    std::unique_ptr<NetworkClient> network_client,
    std::unique_ptr<SearchQueryMetricsServiceDelegate> delegate)
    : prefs_(prefs),
      local_state_(local_state),
      template_url_service_(template_url_service),
      network_client_(std::move(network_client)),
      delegate_(std::move(delegate)) {
  CHECK(network_client_);
}

SearchQueryMetricsServiceImpl::~SearchQueryMetricsServiceImpl() = default;

void SearchQueryMetricsServiceImpl::MaybeReport(
    const GURL& url,
    SearchQueryMetricsEntryPointType entry_point_type) {
  const std::string payload = BuildPayload(url, entry_point_type);
  QueueReport(payload);
}

//////////////////////////////////////////////////////////////////////////////

void SearchQueryMetricsServiceImpl::QueueReport(const std::string& payload) {
  prefs_->SetTime(prefs::kLastReportedAt, base::Time::Now());

  QueueItemInfo queue_item;
  queue_item.payload = payload;
  queue_item.retry_count = 0;

  Report(std::move(queue_item));
}

void SearchQueryMetricsServiceImpl::Report(QueueItemInfo queue_item) {
  prefs_->SetTime(prefs::kLastReportedAt, base::Time::Now());

  const GURL url = GetUrl(ShouldUseStagingEnvironment());
  const std::vector<std::string> headers = {"accept: application/json"};
  const std::string content_type = "application/json";
  const std::string method = net::HttpRequestHeaders::kPostMethod;

  VLOG(1) << "[METRIC] URL Request:\n"
          << "  URL: " << url << "\n"
          << "  Content: " << queue_item.payload << "\n"
          << "  Content Type: " << content_type << "\n"
          << "  Method: " << method;

  network_client_->SendRequest(
      url, headers, queue_item.payload, content_type, method,
      base::BindOnce(&SearchQueryMetricsServiceImpl::ReportCallback,
                     weak_ptr_factory_.GetWeakPtr(), std::move(queue_item)));
}

void SearchQueryMetricsServiceImpl::ReportCallback(
    QueueItemInfo queue_item,
    const GURL& url,
    int response_code,
    const std::string& response_body,
    const base::flat_map<std::string, std::string>& /*response_headers*/) {
  VLOG(1) << "[METRIC] URL Response:\n"
          << "  URL: " << url << "\n"
          << "  Response Code: " << response_code << "\n"
          << "  Response: " << response_body;

  const bool success = response_code == 200 || response_code == 204;
  if (!success) {
    VLOG(0) << "[METRIC] Failed to report search query metric";
    return;  // Retry(std::move(queue_item));
  }

  VLOG(1) << "[METRIC] Successfully reported search query metric";
}

void SearchQueryMetricsServiceImpl::Retry(QueueItemInfo queue_item) {
  const base::TimeDelta delay =
      std::min(kInitialBackoffDelay.Get() * (1 << queue_item.retry_count),
               kMaxBackoffDelay.Get());

  queue_item.retry_count++;
  if (queue_item.retry_count > kMaxRetryCount.Get()) {
    VLOG(0) << "[METRIC] Reached maximum retry attempts. Dropping metric.";
    return;
  }

  VLOG(0) << "[METRIC] Retry reporting search query metric at "
          << base::Time::Now() + delay << " (attempt " << queue_item.retry_count
          << " of " << kMaxRetryCount.Get() << ")";

  base::SequencedTaskRunner::GetCurrentDefault()->PostDelayedTask(
      FROM_HERE,
      base::BindOnce(&SearchQueryMetricsServiceImpl::Report,
                     weak_ptr_factory_.GetWeakPtr(), std::move(queue_item)),
      delay);
}

std::string SearchQueryMetricsServiceImpl::BuildPayload(
    const GURL& url,
    SearchQueryMetricsEntryPointType entry_point_type) {
  std::string json;
  CHECK(base::JSONWriter::Write(
      base::Value::Dict()
          .Set(kPayloadCountryKey, Country().value_or(kPayloadAnonymizedValue))
          .Set(kPayloadDefaultSearchEngineKey,
               DefaultSearchEngine().value_or(kPayloadAnonymizedValue))
          .Set(kPayloadEntryPointKey, EntryPointTypeToString(entry_point_type)
                                          .value_or(kPayloadAnonymizedValue))
          .Set(kPayloadIsDefaultBrowserKey, IsDefaultBrowser())
          .Set(kPayloadIsFirstQueryKey, IsFirstQuery())
          .Set(kPayloadLanguageKey,
               Language().value_or(kPayloadAnonymizedValue))
          .Set(kPayloadPlatformKey,
               Platform().value_or(kPayloadAnonymizedValue))
          .Set(kPayloadSearchEngineKey,
               MaybeGetSearchEngineName(url).value_or(kPayloadAnonymizedValue))
          .Set(kPayloadTransactionIdKey, TransactionId())
          .Set(kPayloadTypeKey, kPayloadTypeValue),
      &json));
  return json;
}

std::optional<std::string> SearchQueryMetricsServiceImpl::Country() const {
  const std::string& country = base::ToUpperASCII(
      local_state_->GetString(variations::prefs::kVariationsCountry));
  if (!kAllowedCountries.contains(country)) {
    // Other country.
    return std::nullopt;
  }

  return country;
}

std::optional<std::string> SearchQueryMetricsServiceImpl::DefaultSearchEngine()
    const {
  if (!template_url_service_) {
    return std::nullopt;
  }

  const TemplateURL* template_url =
      template_url_service_->GetDefaultSearchProvider();
  if (!template_url) {
    // No default search engine.
    return std::nullopt;
  }

  std::string short_name = base::UTF16ToUTF8(template_url->short_name());
  if (!kAllowedDefaultSearchEngines.contains(short_name)) {
    // Other default search engine.
    return std::nullopt;
  }

  return short_name;
}

bool SearchQueryMetricsServiceImpl::IsDefaultBrowser() const {
  return delegate_ && delegate_->IsDefaultBrowser();
}

bool SearchQueryMetricsServiceImpl::IsFirstQuery() const {
  if (!prefs_->HasPrefPath(prefs::kLastReportedAt)) {
    // First search query ever.
    return true;
  }

  base::Time::Exploded now_exploded;
  base::Time::Now().UTCExplode(&now_exploded);

  base::Time::Exploded last_reported_at_exploded;
  prefs_->GetTime(prefs::kLastReportedAt)
      .UTCExplode(&last_reported_at_exploded);

  return now_exploded.year != last_reported_at_exploded.year ||
         now_exploded.month != last_reported_at_exploded.month ||
         now_exploded.day_of_month != last_reported_at_exploded.day_of_month;
}

void SearchQueryMetricsServiceImpl::Shutdown() {
  if (network_client_) {
    network_client_->CancelRequests();
  }

  weak_ptr_factory_.InvalidateWeakPtrs();
}

}  // namespace metrics
