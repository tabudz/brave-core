/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/browser/search_query_metrics/search_query_metrics_service_factory.h"

#include "testing/gtest/include/gtest/gtest.h"

// npm run test -- brave_unit_tests --filter=SearchQueryMetrics*

namespace metrics {

TEST(SearchQueryMetricsServiceFactoryTest, CreateService) {
  FAIL();
}

TEST(SearchQueryMetricsServiceFactoryTest,
     DoNotCreateServiceWhenFeatureIsDisabled) {
  FAIL();
}

TEST(SearchQueryMetricsServiceFactoryTest,
     DoNotCreateServiceForNonRegularProfile) {
  FAIL();
}

TEST(SearchQueryMetricsServiceFactoryTest, CreateServiceForNonRegularProfile) {
  FAIL();
}

}  // namespace metrics
