#pragma once

#if __cplusplus < 202002L
    #error "dbglog needs C++ 20 or later to work."
#endif

#if defined(__clang__) || defined(__GNUG__)
    #define COMPILER_SUPPORTED
#else
    #error "dbglog currently only supports clang++ and g++."
#endif

#include "dbg/DebugHandle.hpp"
#include "dbg/FixedFmtString.hpp"
#include "dbg/FmtStream.hpp"
#include "dbg/format_validator.hpp"

#include <utility>

namespace dbg {
    template <dbg::FixedFmtString Fmt, typename... Args>
    void printf(Args&&... args) {
#ifndef DBG_NDEBUG
        dbg::FmtStream fs;
        dbg::innerFormat<Fmt>(fs, std::forward<Args>(args)...);
        dbg::globalDebugHandle->renderNoInfo(fs);
#endif // !DBG_NDEBUG
    }

    template <dbg::FixedFmtString Fmt, typename... Args>
    void logf(Args&&... args) {
#ifndef DBG_NDEBUG
        dbg::FmtStream fs;
        dbg::innerFormat<Fmt>(fs, std::forward<Args>(args)...);
        dbg::globalDebugHandle->render(
            fs, {
                    .loc = {
                            .filename = Fmt.filename,
                            .functionName = Fmt.function_name,
                            .lineno = Fmt.line
                    }
        }
        );
#endif // !DBG_NDEBUG
    }

    template <dbg::FixedFmtString Fmt, typename... Args>
    void fmt(dbg::FmtStream& stream, Args&&... args) {
#ifndef DBG_NDEBUG
        dbg::innerFormat<Fmt>(stream, std::forward<Args>(args)...);
#endif // !DBG_NDEBUG
    }
} // namespace dbg

#ifndef dbgprintf
    #ifndef DBG_NDEBUG
        #define dbgprintf(FMT, ...) (dbg::printf<FMT>(__VA_ARGS__))
    #else
        #define dbgprintf(FMT, ...)
    #endif // !DBG_NDEBUG
#endif     // !dbgprintf

#ifndef dbgfmt
    #ifndef DBG_NDEBUG
        #define dbgfmt(FMT, stream, ...)                       \
            (dbg::fmt<FMT>(stream __VA_OPT__(, ) __VA_ARGS__))
    #else
        #define dbgfmt(FMT, stream, ...)
    #endif // !DBG_NDEBUG
#endif     // !dbgfmt

#ifndef dbglogf
    #ifndef DBG_NDEBUG
        #define dbglogf(FMT, ...) (dbg::logf<FMT>(__VA_ARGS__))
    #else
        #define dbglogf(FMT, ...)
    #endif // !DBG_NDEBUG
#endif     // !dbglogf
