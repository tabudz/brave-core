/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/components/search_query_metrics/search_query_metrics_allowed_lists.h"

#include <string_view>

#include "base/containers/fixed_flat_set.h"
#include "testing/gtest/include/gtest/gtest.h"

// npm run test -- brave_unit_tests --filter=SearchQueryMetrics*

namespace metrics {

TEST(SearchQueryMetricsSearchEngineUtilTest, AllowedCountries) {
  EXPECT_EQ(
      kAllowedCountries,
      base::MakeFixedFlatSet<std::string_view>(
          base::sorted_unique, {"BR", "CA", "CO", "DE", "ES", "FR", "GB", "IN",
                                "IT", "JP", "MX", "NL", "PH", "PL", "US"}));
}

TEST(SearchQueryMetricsSearchEngineUtilTest, AllowedLanguages) {
  EXPECT_EQ(kAllowedLanguages,
            base::MakeFixedFlatSet<std::string_view>(
                base::sorted_unique, {"de", "en", "es", "fr", "hi", "it", "ja",
                                      "nl", "pl", "pt", "tl"}));
}

TEST(SearchQueryMetricsSearchEngineUtilTest, AllowedDefaultSearchEngines) {
  EXPECT_EQ(kAllowedDefaultSearchEngines,
            base::MakeFixedFlatSet<std::string_view>(
                base::sorted_unique, {"Bing", "Brave", "DuckDuckGo", "Ecosia",
                                      "Google", "Qwant", "Startpage"}));
}

}  // namespace metrics
