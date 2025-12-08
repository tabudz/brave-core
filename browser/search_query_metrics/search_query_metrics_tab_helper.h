/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef BRAVE_BROWSER_SEARCH_QUERY_METRICS_SEARCH_QUERY_METRICS_TAB_HELPER_H_
#define BRAVE_BROWSER_SEARCH_QUERY_METRICS_SEARCH_QUERY_METRICS_TAB_HELPER_H_

#include <optional>

#include "base/memory/raw_ptr.h"
#include "brave/components/search_query_metrics/search_query_metrics_entry_point_type.h"
#include "build/build_config.h"
#include "content/public/browser/web_contents_observer.h"
#include "content/public/browser/web_contents_user_data.h"

class GURL;

namespace metrics {

class SearchQueryMetricsService;

class SearchQueryMetricsTabHelper final
    : public content::WebContentsObserver,
      public content::WebContentsUserData<SearchQueryMetricsTabHelper> {
 public:
  explicit SearchQueryMetricsTabHelper(content::WebContents*);

  SearchQueryMetricsTabHelper(const SearchQueryMetricsTabHelper&) = delete;
  SearchQueryMetricsTabHelper& operator=(const SearchQueryMetricsTabHelper&) =
      delete;

  ~SearchQueryMetricsTabHelper() override;

  SearchQueryMetricsService* search_query_metrics_service() {
    return search_query_metrics_service_;
  }

  void SetSearchQueryMetricsServiceForTesting(
      SearchQueryMetricsService* service);

  void MarkEntryPointAsNewTabPage() {
    DVLOG(1) << "[METRIC] Marking entry point as NTP";
    entry_point_type_ = SearchQueryMetricsEntryPointType::kNTP;
  }

  void MarkEntryPointAsOmniboxHistory() {
    DVLOG(1) << "[METRIC] Marking entry point as omnibox history";
    entry_point_type_ = SearchQueryMetricsEntryPointType::kOmniboxHistory;
  }

  void MarkEntryPointAsQuickSearch() {
    DVLOG(1) << "[METRIC] Marking entry point as quick search";
    entry_point_type_ = SearchQueryMetricsEntryPointType::kQuickSearch;
  }

  void MarkEntryPointAsTopSite() {
    DVLOG(1) << "[METRIC] Marking entry point as top site";
    entry_point_type_ = SearchQueryMetricsEntryPointType::kTopSite;
  }

 private:
  friend class content::WebContentsUserData<SearchQueryMetricsTabHelper>;

  void MaybeReportMetric(const GURL& url, ui::PageTransition page_transition);

  // content::WebContentsObserver:
  void DidFinishNavigation(
      content::NavigationHandle* navigation_handle) override;

  std::optional<SearchQueryMetricsEntryPointType> MaybeClassifyEntryPoint(
      const GURL& url,
      ui::PageTransition page_transition);

  raw_ptr<SearchQueryMetricsService> search_query_metrics_service_ =
      nullptr;  // Not owned.

  bool is_first_navigation_ = true;
  std::optional<SearchQueryMetricsEntryPointType> entry_point_type_;
  bool defer_entry_point_metric_ = false;

  WEB_CONTENTS_USER_DATA_KEY_DECL();
};

}  // namespace metrics

#endif  // BRAVE_BROWSER_SEARCH_QUERY_METRICS_SEARCH_QUERY_METRICS_TAB_HELPER_H_
