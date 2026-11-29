#pragma once
#include "FrameParser.h"

namespace voltra {
inline constexpr int maximumRuntimeTargetTenthsLb=10000;
// One recognized independent B4 sample. Measurement and target are separate.
// A recognized sample without a valid target clears the previous target.
struct RuntimeTarget {
    std::optional<int> targetTenthsLb;
    std::optional<int> forceTenthsLb;
};
std::optional<RuntimeTarget> decodeRuntimeTarget(const Frame&);
}
