#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <source_location>
#include <string_view>

#ifndef DBGLOG_FMT_MAX_NAME
    #define DBGLOG_FMT_MAX_NAME 128
#endif // !DBGLOG_FMT_MAX_NAME

namespace dbg {

    [[noreturn]]
    void Diagnostic_FixedFmtString_function_name_exceeds_FMT_MAX_NAME__raise_the_capacity();

    [[noreturn]]
    void Diagnostic_FixedFmtString_file_name_exceeds_FMT_MAX_NAME__raise_the_capacity();

    template <std::size_t N>
    struct FixedFmtString {
        char fmt[N];
        std::uint32_t line;
        char filename[DBGLOG_FMT_MAX_NAME]{};
        char function_name[DBGLOG_FMT_MAX_NAME]{};

        consteval FixedFmtString(
            const char (&pFmt)[N],
            std::source_location loc = std::source_location::current()
        )
            : line(loc.line()) {
            std::ranges::copy_n(pFmt, N, fmt);
            copy_trunc<
                &Diagnostic_FixedFmtString_file_name_exceeds_FMT_MAX_NAME__raise_the_capacity
            >(filename, loc.file_name());
            copy_trunc<
                &Diagnostic_FixedFmtString_function_name_exceeds_FMT_MAX_NAME__raise_the_capacity
            >(function_name, loc.function_name());
        }

        template <auto OnOverflow>
        consteval void
        copy_trunc(char (&dst)[DBGLOG_FMT_MAX_NAME], const char* src) {
            std::size_t i = 0;
            while (src[i] != 0 && i < DBGLOG_FMT_MAX_NAME - 1) {
                dst[i] = src[i];
                i++;
            }
            if (src[i] != 0) {
#ifndef DBGLOG_NOERR_SILENT_TRUNC_NAMES
                OnOverflow();
#endif // !DBGLOG_NOERR_SILENT_TRUNC_NAMES
                dst[i - 5] = '[';
                dst[i - 4] = '.';
                dst[i - 3] = '.';
                dst[i - 2] = '.';
                dst[i - 1] = ']';
            }
            dst[i] = '\0';
        }

        consteval std::size_t size() const { return N; }

        consteval std::string_view view() const {
            return std::string_view(fmt, size());
        }
    };

    template <std::size_t N>
    FixedFmtString(const char (&)[N]) -> FixedFmtString<N>;
} // namespace dbg
