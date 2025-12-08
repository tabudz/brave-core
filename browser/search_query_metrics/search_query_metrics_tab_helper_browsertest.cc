/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/browser/search_query_metrics/search_query_metrics_tab_helper.h"

#include "chrome/test/base/platform_browser_test.h"
#include "content/public/test/browser_test.h"

// npm run test -- brave_browser_tests --filter=SearchQueryMetrics*

namespace metrics {

class SearchQueryMetricsTabHelperTest : public PlatformBrowserTest {};

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       ReportMetricForSearchResultsPage) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       DoNotReportMetricForNonSearchResultsPage) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       DoNotReportMetricIfServiceIsNull) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       ClassifyEntryPointAsBookmark) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       ClassifyEntryPointAsDirect) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       ClassifyEntryPointAsNewTabPage) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       ClassifyEntryPointAsOmniboxHistory) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       ClassifyEntryPointAsOmniboxSearch) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       ClassifyEntryPointAsQuickSearch) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       ClassifyEntryPointAsShortcut) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       ClassifyEntryPointAsTopSite) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       ClassifyEntryPointAsOther) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       DoNotClassifyWithoutUserGesture) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       DoNotClassifyRestoredSession) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       DoNotClassifyPageReload) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       DoNotClassifyBackNavigation) {
  FAIL();
}

IN_PROC_BROWSER_TEST_F(SearchQueryMetricsTabHelperTest,
                       DoNotClassifyForwardNavigation) {
  FAIL();
}

}  // namespace metrics
