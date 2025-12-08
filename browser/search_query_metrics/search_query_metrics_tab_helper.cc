/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/browser/search_query_metrics/search_query_metrics_tab_helper.h"

#include "base/check_is_test.h"
#include "base/logging.h"
#include "brave/browser/search_query_metrics/search_query_metrics_service_factory.h"
#include "brave/components/search_query_metrics/search_engine/search_engine_results_page_util.h"
#include "brave/components/search_query_metrics/search_query_metrics_entry_point_type.h"
#include "brave/components/search_query_metrics/search_query_metrics_search_engine_util.h"
#include "brave/components/search_query_metrics/search_query_metrics_service.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/browser/search_engines/template_url_service_factory.h"
#include "components/search_engines/search_engine_utils.h"
#include "components/search_engines/template_url_service.h"
#include "components/sessions/content/session_tab_helper.h"
#include "components/sessions/core/session_id.h"
#include "content/public/browser/navigation_handle.h"
#include "content/public/browser/render_frame_host.h"
#include "content/public/browser/storage_partition.h"
#include "content/public/browser/web_contents.h"
#include "ui/base/page_transition_types.h"
#include "url/gurl.h"

namespace metrics {

namespace {

void LogPageTransitionForDebugging(ui::PageTransition page_transition) {
  DVLOG(1) << "[METRIC] Page transition for debugging:";

  if (ui::PageTransitionCoreTypeIs(page_transition, ui::PAGE_TRANSITION_LINK)) {
    DVLOG(1) << "  PAGE_TRANSITION_LINK";
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_TYPED)) {
    DVLOG(1) << "  PAGE_TRANSITION_TYPED";
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_AUTO_BOOKMARK)) {
    DVLOG(1) << "  PAGE_TRANSITION_AUTO_BOOKMARK";
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_AUTO_SUBFRAME)) {
    DVLOG(1) << "  PAGE_TRANSITION_AUTO_SUBFRAME";
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_MANUAL_SUBFRAME)) {
    DVLOG(1) << "  PAGE_TRANSITION_MANUAL_SUBFRAME";
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_GENERATED)) {
    DVLOG(1) << "  PAGE_TRANSITION_GENERATED";
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_AUTO_TOPLEVEL)) {
    DVLOG(1) << "  PAGE_TRANSITION_AUTO_TOPLEVEL";
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_FORM_SUBMIT)) {
    DVLOG(1) << "  PAGE_TRANSITION_FORM_SUBMIT";
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_RELOAD)) {
    DVLOG(1) << "  PAGE_TRANSITION_RELOAD";
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_KEYWORD)) {
    DVLOG(1) << "  PAGE_TRANSITION_KEYWORD";
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_KEYWORD_GENERATED)) {
    DVLOG(1) << "  PAGE_TRANSITION_KEYWORD_GENERATED";
  }

  if ((ui::PageTransitionGetQualifier(page_transition) &
       ui::PAGE_TRANSITION_BLOCKED) != 0) {
    DVLOG(1) << "  PAGE_TRANSITION_BLOCKED";
  }

  if ((ui::PageTransitionGetQualifier(page_transition) &
       ui::PAGE_TRANSITION_FORWARD_BACK) != 0) {
    DVLOG(1) << "  PAGE_TRANSITION_FORWARD_BACK";
  }

  if ((ui::PageTransitionGetQualifier(page_transition) &
       ui::PAGE_TRANSITION_FROM_ADDRESS_BAR) != 0) {
    DVLOG(1) << "  PAGE_TRANSITION_FROM_ADDRESS_BAR";
  }

  if ((ui::PageTransitionGetQualifier(page_transition) &
       ui::PAGE_TRANSITION_HOME_PAGE) != 0) {
    DVLOG(1) << "  PAGE_TRANSITION_HOME_PAGE";
  }

  if ((ui::PageTransitionGetQualifier(page_transition) &
       ui::PAGE_TRANSITION_FROM_API) != 0) {
    DVLOG(1) << "  PAGE_TRANSITION_FROM_API";
  }

  if ((ui::PageTransitionGetQualifier(page_transition) &
       ui::PAGE_TRANSITION_CHAIN_START) != 0) {
    DVLOG(1) << "  PAGE_TRANSITION_CHAIN_START";
  }

  if ((ui::PageTransitionGetQualifier(page_transition) &
       ui::PAGE_TRANSITION_CHAIN_END) != 0) {
    DVLOG(1) << "  PAGE_TRANSITION_CHAIN_END";
  }

  if ((ui::PageTransitionGetQualifier(page_transition) &
       ui::PAGE_TRANSITION_CLIENT_REDIRECT) != 0) {
    DVLOG(1) << "  PAGE_TRANSITION_CLIENT_REDIRECT";
  }

  if ((ui::PageTransitionGetQualifier(page_transition) &
       ui::PAGE_TRANSITION_SERVER_REDIRECT) != 0) {
    DVLOG(1) << "  PAGE_TRANSITION_SERVER_REDIRECT";
  }
}

}  // namespace

SearchQueryMetricsTabHelper::SearchQueryMetricsTabHelper(
    content::WebContents* const web_contents)
    : content::WebContentsObserver(web_contents),
      content::WebContentsUserData<SearchQueryMetricsTabHelper>(*web_contents) {
  const SessionID session_id =
      sessions::SessionTabHelper::IdForTab(web_contents);
  if (!session_id.is_valid()) {
    return;
  }

  Profile* const profile =
      Profile::FromBrowserContext(web_contents->GetBrowserContext());
  search_query_metrics_service_ =
      SearchQueryMetricsServiceFactory::GetForProfile(profile);
}

SearchQueryMetricsTabHelper::~SearchQueryMetricsTabHelper() = default;

void SearchQueryMetricsTabHelper::SetSearchQueryMetricsServiceForTesting(
    SearchQueryMetricsService* const service) {
  CHECK_IS_TEST();

  search_query_metrics_service_ = service;
}

///////////////////////////////////////////////////////////////////////////////

void SearchQueryMetricsTabHelper::MaybeReportMetric(
    const GURL& url,
    ui::PageTransition page_transition) {
  if (!search_query_metrics_service_) {
    return;
  }

  LogPageTransitionForDebugging(page_transition);

  std::optional<SearchQueryMetricsEntryPointType> entry_point_type =
      MaybeClassifyEntryPoint(url, page_transition);
  if (!entry_point_type) {
    // Not a search engine results page.
    return;
  }

  if (!defer_entry_point_metric_) {
    search_query_metrics_service_->MaybeReport(url, *entry_point_type);
  }
  defer_entry_point_metric_ = false;
}

std::optional<SearchQueryMetricsEntryPointType>
SearchQueryMetricsTabHelper::MaybeClassifyEntryPoint(
    const GURL& url,
    ui::PageTransition page_transition) {
  if (IsSearchEngine(url) &&
      ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_AUTO_BOOKMARK)) {
    // Navigation from a bookmark, defer metric reporting until the next search
    // query.
    defer_entry_point_metric_ = true;
    entry_point_type_ = SearchQueryMetricsEntryPointType::kBookmark;
    return entry_point_type_;
  }

  if (is_first_navigation_ &&
      entry_point_type_ == SearchQueryMetricsEntryPointType::kTopSite) {
    // For the first navigation, if the entry point was marked as Top Site,
    // return that.
    is_first_navigation_ = false;
    defer_entry_point_metric_ = true;
    return entry_point_type_;
  }

  if (!is_first_navigation_) {
    if (IsSearchEngine(url) &&
        ui::PageTransitionCoreTypeIs(page_transition,
                                     ui::PAGE_TRANSITION_TYPED) &&
        (ui::PageTransitionGetQualifier(page_transition) &
         ui::PAGE_TRANSITION_FROM_ADDRESS_BAR) != 0) {
      // Direct navigation by typing a URL in the omnibox, defer the metric
      // reporting to the next search query.
      defer_entry_point_metric_ = true;
      entry_point_type_ = SearchQueryMetricsEntryPointType::kDirect;
      return entry_point_type_;
    }
  }

  if (!IsSearchEngineResultsPage(url)) {
    is_first_navigation_ = false;
    return std::nullopt;
  }

  if (!is_first_navigation_) {
    if (ui::PageTransitionCoreTypeIs(page_transition,
                                     ui::PAGE_TRANSITION_GENERATED)) {
      // Navigation by typing a search query in the omnibox.
      entry_point_type_ = SearchQueryMetricsEntryPointType::kOmniboxSearch;
      return entry_point_type_;
    }

    if (ui::PageTransitionCoreTypeIs(page_transition,
                                     ui::PAGE_TRANSITION_KEYWORD)) {
      entry_point_type_ = SearchQueryMetricsEntryPointType::kShortcut;
      return entry_point_type_;
    }
  }

  is_first_navigation_ = false;

  if (entry_point_type_ == SearchQueryMetricsEntryPointType::kNTP ||
      entry_point_type_ == SearchQueryMetricsEntryPointType::kQuickSearch ||
      entry_point_type_ == SearchQueryMetricsEntryPointType::kOmniboxHistory ||
      entry_point_type_ == SearchQueryMetricsEntryPointType::kTopSite) {
    // If the entry point was explicitly marked then return it.
    return entry_point_type_;
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_GENERATED)) {
    entry_point_type_ = SearchQueryMetricsEntryPointType::kOmniboxSearch;
    return entry_point_type_;
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_KEYWORD)) {
    entry_point_type_ = SearchQueryMetricsEntryPointType::kShortcut;
    return entry_point_type_;
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_TYPED) &&
      (ui::PageTransitionGetQualifier(page_transition) &
       ui::PAGE_TRANSITION_FROM_ADDRESS_BAR) != 0) {
    // Direct navigation by typing a URL in the omnibox.
    entry_point_type_ = SearchQueryMetricsEntryPointType::kDirect;
    return entry_point_type_;
  }

  if (ui::PageTransitionCoreTypeIs(page_transition,
                                   ui::PAGE_TRANSITION_FORM_SUBMIT) ||
      ui::PageTransitionCoreTypeIs(page_transition, ui::PAGE_TRANSITION_LINK)) {
    // Navigation from the NTP search widget.
    return entry_point_type_;
  }

  entry_point_type_ = SearchQueryMetricsEntryPointType::kOther;
  return entry_point_type_;
}

// This method is called when a navigation in the main frame or a subframe has
// completed. It indicates that the navigation has finished, but the document
// might still be loading resources.
void SearchQueryMetricsTabHelper::DidFinishNavigation(
    content::NavigationHandle* navigation_handle) {
  if (!navigation_handle->IsInPrimaryMainFrame()) {
    // Only consider navigations in the primary main frame. Subframe activity
    // does not represent a top-level user action.
    return;
  }

  if (!navigation_handle->HasCommitted()) {
    // Ignore navigations that did not fully commit (aborted, replaced, or error
    // pages). Only committed navigations represent completed actions.
    return;
  }

  if (navigation_handle->GetRestoreType() == content::RestoreType::kRestored) {
    // Skip navigations restored from session history (e.g., tab restore). These
    // reflect previously saved state rather than a new user action.
    return;
  }

  if (!navigation_handle->HasUserGesture()) {
    // Require an explicit user gesture to avoid processing navigations that
    // occur automatically or are triggered by scripts.
    return;
  }

  if (!ui::PageTransitionIsNewNavigation(
          navigation_handle->GetPageTransition())) {
    // Process only navigations that represent a new action. Forward/back
    // navigations and reloads reuse history entries and should be skipped.
    return;
  }

  MaybeReportMetric(navigation_handle->GetURL(),
                    navigation_handle->GetPageTransition());
}

WEB_CONTENTS_USER_DATA_KEY_IMPL(SearchQueryMetricsTabHelper);

}  // namespace metrics
