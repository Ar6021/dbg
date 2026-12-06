#pragma once

#include <chrono>
#include <source_location>
#include <sstream>

namespace dbg {
    using StdSrcLoc = std::source_location;
    using SysClk = std::chrono::system_clock;

    template <class... Ts>
    struct Overloaded : Ts... {
        using Ts::operator()...;
    };

    template <class... Ts>
    Overloaded(Ts...) -> Overloaded<Ts...>;

    template <typename T>
    concept OStringStreamable =
        requires(std::ostringstream& pOss, const T& pVal) { pOss << pVal; };
} // namespace dbg
