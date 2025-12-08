/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/components/search_query_metrics/network_client/network_client_util.h"

#include "brave/components/search_query_metrics/network_client/oblivious_http_constants.h"
#include "net/traffic_annotation/network_traffic_annotation.h"
#include "url/gurl.h"

namespace metrics {

GURL ObliviousHttpKeyConfigUrl(bool use_staging) {
  return GURL(use_staging ? kStagingObliviousHttpKeyConfigUrl
                          : kProductionObliviousHttpKeyConfigUrl);
}

GURL ObliviousHttpRelayUrl(bool use_staging) {
  return GURL(use_staging ? kStagingObliviousHttpRelayUrl
                          : kProductionObliviousHttpRelayUrl);
}

net::NetworkTrafficAnnotationTag GetNetworkTrafficAnnotationTag() {
  return net::DefineNetworkTrafficAnnotation("search_query_metrics", R"(
      semantics {
        sender: "Search Query Metrics Service"
        description:
          "..."
        trigger:
          "..."
        data:
          "..."
        destination: WEBSITE
      }
      policy {
        cookies_allowed: NO
        setting:
          "..."
        policy_exception_justification:
          "..."
      }
    )");
}

}  // namespace metrics
