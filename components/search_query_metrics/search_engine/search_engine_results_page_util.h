/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef BRAVE_COMPONENTS_SEARCH_QUERY_METRICS_SEARCH_ENGINE_SEARCH_ENGINE_RESULTS_PAGE_UTIL_H_
#define BRAVE_COMPONENTS_SEARCH_QUERY_METRICS_SEARCH_ENGINE_SEARCH_ENGINE_RESULTS_PAGE_UTIL_H_

#include <optional>
#include <string>

class GURL;

namespace metrics {

bool IsSearchEngineResultsPage(const GURL& url);

std::optional<std::string> ExtractSearchTermQueryValue(const GURL& url);

}  // namespace metrics

#endif  // BRAVE_COMPONENTS_SEARCH_QUERY_METRICS_SEARCH_ENGINE_SEARCH_ENGINE_RESULTS_PAGE_UTIL_H_
