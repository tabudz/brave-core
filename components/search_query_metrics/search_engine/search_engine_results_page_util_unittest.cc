/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/components/search_query_metrics/search_engine/search_engine_results_page_util.h"

#include "brave/components/search_query_metrics/search_engine/search_engine_results_page_test_constants.h"
#include "testing/gtest/include/gtest/gtest.h"
#include "url/gurl.h"

// npm run test -- brave_unit_tests --filter=SearchQueryMetrics*

namespace metrics {

TEST(SearchQueryMetricsSearchEngineResultsPageUtilTest,
     IsSearchEngineResultsPage) {
  // Act & Assert
  for (const auto& url : test::GetSearchEngineResultsPageUrls()) {
    EXPECT_TRUE(IsSearchEngineResultsPage(url));
  }
}

TEST(SearchQueryMetricsSearchEngineResultsPageUtilTest,
     IsNotSearchEngineResultsPage) {
  // Act & Assert
  EXPECT_FALSE(IsSearchEngineResultsPage(GURL("https://brave.com/")));
}

TEST(SearchQueryMetricsSearchEngineResultsPageUtilTest,
     IsNotSearchEngineResultsPageWithInvalidUrl) {
  // Act & Assert
  EXPECT_FALSE(IsSearchEngineResultsPage(GURL("INVALID")));
}

TEST(SearchQueryMetricsSearchEngineResultsPageUtilTest,
     ExtractSearchTermQueryValue) {
  // Act & Assert
  for (const auto& url : test::GetSearchEngineResultsPageUrls()) {
    if (std::optional<std::string> search_term_query_value =
            ExtractSearchTermQueryValue(url)) {
      EXPECT_EQ("foobar", search_term_query_value);
    }
  }
}

TEST(SearchQueryMetricsSearchEngineResultsPageUtilTest,
     FailToExtractSearchTermQueryValueFromUrlWithMissingQuery) {
  // Act & Assert
  EXPECT_FALSE(ExtractSearchTermQueryValue(GURL("https://google.com/")));
}

TEST(SearchQueryMetricsSearchEngineResultsPageUtilTest,
     FailToExtractSearchTermQueryValueFromInvalidUrl) {
  // Act & Assert
  EXPECT_FALSE(ExtractSearchTermQueryValue(GURL("INVALID")));
}

}  // namespace metrics
