/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/components/search_query_metrics/search_query_metrics_feature.h"

#include "base/feature_list.h"
#include "testing/gtest/include/gtest/gtest.h"

// npm run test -- brave_unit_tests --filter=SearchQueryMetrics*

namespace metrics {

TEST(SearchQueryMetricsFeatureTest, IsDisabled) {
  EXPECT_FALSE(base::FeatureList::IsEnabled(kSearchQueryMetricsFeature));
}

TEST(SearchQueryMetricsFeatureTest, ShouldNotReportForNonRegularProfile) {
  EXPECT_FALSE(kShouldReportForNonRegularProfile.Get());
}

}  // namespace metrics
