/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/components/search_query_metrics/search_query_metrics_search_engine_util.h"

#include "base/logging.h"
#include "components/search_engines/search_engine_type.h"
#include "components/search_engines/search_engine_utils.h"
#include "url/gurl.h"

namespace metrics {

namespace {

constexpr std::string_view kBraveSearchEngine = "Brave";
constexpr std::string_view kGoogleSearchEngine = "Google";
constexpr std::string_view kDuckDuckGoSearchEngine = "DuckDuckGo";
constexpr std::string_view kQwantSearchEngine = "Qwant";
constexpr std::string_view kBingSearchEngine = "Bing";
constexpr std::string_view kStartpageSearchEngine = "Startpage";
constexpr std::string_view kEcosiaSearchEngine = "Ecosia";
constexpr std::string_view kYahooJpSearchEngine = "Yahoo JP";
constexpr std::string_view kChatGptSearchEngine = "ChatGPT";
constexpr std::string_view kPerlexitySearchEngine = "Perplexity";

constexpr std::string_view kYahooJpSearchEngineHost = "www.yahoo.co.jp";
constexpr std::string_view kYahooJpSearchEngineResultsPageHost =
    "search.yahoo.co.jp";
constexpr std::string_view kChatGptSearchEngineHost = "chatgpt.com";
constexpr std::string_view kPerlexitySearchEngineHost = "www.perplexity.ai";

}  // namespace

bool IsSearchEngine(const GURL& url) {
  VLOG(0) << "FOOBAR.IsSearchEngine: " << url;
  return search_engine_utils::GetEngineType(url) != SEARCH_ENGINE_UNKNOWN ||
         url.host() == kYahooJpSearchEngineHost ||
         url.host() == kChatGptSearchEngineHost ||
         url.host() == kPerlexitySearchEngineHost;
}

std::optional<std::string_view> MaybeGetSearchEngineName(const GURL& url) {
  if (!url.is_valid()) {
    // Invalid URL.
    return std::nullopt;
  }

  switch (search_engine_utils::GetEngineType(url)) {
    case SEARCH_ENGINE_BRAVE: {
      return kBraveSearchEngine;
    }

    case SEARCH_ENGINE_GOOGLE: {
      return kGoogleSearchEngine;
    }

    case SEARCH_ENGINE_DUCKDUCKGO: {
      return kDuckDuckGoSearchEngine;
    }

    case SEARCH_ENGINE_QWANT: {
      return kQwantSearchEngine;
    }

    case SEARCH_ENGINE_BING: {
      return kBingSearchEngine;
    }

    case SEARCH_ENGINE_STARTPAGE: {
      return kStartpageSearchEngine;
    }

    case SEARCH_ENGINE_ECOSIA: {
      return kEcosiaSearchEngine;
    }

    default: {
      // Fallthrough to check for other search engines by host.
      break;
    }
  }

  if (url.host() == kYahooJpSearchEngineResultsPageHost) {
    return kYahooJpSearchEngine;
  }

  if (url.host() == kChatGptSearchEngineHost) {
    return kChatGptSearchEngine;
  }

  if (url.host() == kPerlexitySearchEngineHost) {
    return kPerlexitySearchEngine;
  }

  // Other search engine.
  return std::nullopt;
}

}  // namespace metrics
