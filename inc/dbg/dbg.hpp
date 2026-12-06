#pragma once

#if __cplusplus < 202002L
    #error "dbglog needs C++ 20 or later to work."
#endif

#if defined(__clang__) || defined(__GNUG__)
    #define DBGLOG_COMPILER_SUPPORTED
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
#ifndef DBGLOG_NDEBUG
        dbg::FmtStream fs;
        dbg::innerFormat<Fmt>(fs, std::forward<Args>(args)...);
        dbg::globalDebugHandle->renderNoInfo(fs);
#endif // !DBGLOG_NDEBUG
    }

    template <dbg::FixedFmtString Fmt, typename... Args>
    void logf(Args&&... args) {
#ifndef DBGLOG_NDEBUG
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
#endif // !DBGLOG_NDEBUG
    }

    template <dbg::FixedFmtString Fmt, typename... Args>
    void fmt(dbg::FmtStream& stream, Args&&... args) {
#ifndef DBGLOG_NDEBUG
        dbg::innerFormat<Fmt>(stream, std::forward<Args>(args)...);
#endif // !DBGLOG_NDEBUG
    }
} // namespace dbg

#ifndef dbgprintf
    #ifndef DBGLOG_NDEBUG
        #define dbgprintf(FMT, ...) (dbg::printf<FMT>(__VA_ARGS__))
    #else
        #define dbgprintf(FMT, ...)
    #endif // !DBGLOG_NDEBUG
#endif     // !dbgprintf

#ifndef dbgfmt
    #ifndef DBGLOG_NDEBUG
        #define dbgfmt(FMT, stream, ...)                       \
            (dbg::fmt<FMT>(stream __VA_OPT__(, ) __VA_ARGS__))
    #else
        #define dbgfmt(FMT, stream, ...)
    #endif // !DBGLOG_NDEBUG
#endif     // !dbgfmt

#ifndef dbglogf
    #ifndef DBGLOG_NDEBUG
        #define dbglogf(FMT, ...) (dbg::logf<FMT>(__VA_ARGS__))
    #else
        #define dbglogf(FMT, ...)
    #endif // !DBGLOG_NDEBUG
#endif     // !dbglogf
