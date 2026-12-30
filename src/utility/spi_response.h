// SPDX-License-Identifier: LGPL-2.1-or-later
#pragma once

#include <spi_drv.h>
#include <string.h>
#include "wl_definitions.h"

namespace WiFiNINAReply {

inline uint8_t scan(uint8_t cmd, char (&names)[WL_NETWORKS_LIST_MAXNUM][WL_SSID_MAX_LENGTH + 1])
{
    uint8_t* rows[WL_NETWORKS_LIST_MAXNUM];
    size_t sizes[WL_NETWORKS_LIST_MAXNUM];
    for (size_t i = 0; i < WL_NETWORKS_LIST_MAXNUM; ++i) {
        rows[i] = (uint8_t*)names[i];
        sizes[i] = sizeof(names[i]);
    }
    uint8_t count = 0;
    if (!SpiDrv::waitResponseBounded(cmd, &count, rows, sizes, WL_NETWORKS_LIST_MAXNUM))
        count = 0;
    for (size_t i = count; i < WL_NETWORKS_LIST_MAXNUM; ++i)
        names[i][0] = 0;
    return count;
}

// Commit fixed-width results only after checking both the frame and its size.
template<typename T>
bool fixed(uint8_t cmd, T& value)
{
    uint8_t bytes[sizeof(T)];
    uint8_t length = 0;
    if (!SpiDrv::waitResponseCmdBounded(cmd, PARAM_NUMS_1, bytes, &length, sizeof(bytes)) || length != sizeof(bytes))
        return false;
    memcpy(&value, bytes, sizeof(bytes));
    return true;
}

template<size_t N>
void addresses(uint8_t cmd, tParam (&params)[N], const size_t (&sizes)[N])
{
    bool valid = SpiDrv::waitResponseParamsBounded(cmd, N, params, sizes);
    for (size_t i = 0; i < N; ++i)
        valid = valid && params[i].paramLen == sizes[i];
    if (!valid) {
        for (size_t i = 0; i < N; ++i)
            memset(params[i].param, 0, sizes[i]);
    }
}

} // namespace WiFiNINAReply
