#pragma once
namespace NativeLayoutG2 {
inline const char* decimalPosition(int count, bool center) {
    if (center) {
        if (count >= 1000) return "TPosition1000";
        if (count >= 100) return "TPosition0100";
        if (count >= 10) return "TPosition0010";
        return "TPosition0001";
    }
    if (count >= 1000) return "Position1000";
    if (count >= 100) return "Position0100";
    if (count >= 10) return "Position0010";
    return "Position0001";
}
}
