#pragma once

#include "dbg/DebugHandle.hpp"
#include "dbg/FixedFmtString.hpp"
#include "dbg/FmtStream.hpp"

#include <cstddef>
#include <functional>
#include <optional>
#include <string_view>
#include <utility>
namespace dbg {
    enum class PlaceholderStatus {
        NO_PLACEHOLDER = -1,
        FOUND_PLACEHOLDER = 0,
        CLOSING_BRACE_NOT_FOUND,
        OPENING_BRACE_NOT_FOUND,
    };

    using OptStream = std::optional<std::reference_wrapper<FmtStream>>;
    // let's glide with the ceremony...
    // like since it IS there, why not use it? ;)

    struct FmtValidationData {
        PlaceholderStatus status = PlaceholderStatus::FOUND_PLACEHOLDER;
        std::size_t placeholderCount = 0;
    };

    constexpr PlaceholderStatus
    consumeUntilPlaceholder(std::string_view& pCur, OptStream pStream) {
        std::size_t pos = 0;
        while ((pos = pCur.find_first_of("{}")) != std::string_view::npos) {

            if (pos > 0) {
                if (pStream) {
                    pStream->get() << pCur.substr(0, pos);
                }
                pCur.remove_prefix(pos);
            }

            char ch = pCur[0];
            char ch1 = pCur[1]; // WILL WORK!
            if (ch == '{') {
                if (ch1 == '}') {
                    pCur.remove_prefix(2);
                    return PlaceholderStatus::FOUND_PLACEHOLDER;
                }
                else if (ch1 == '{') {
                    // escape open curly
                    if (pStream) {
                        pStream->get() << '{';
                    }
                    pCur.remove_prefix(2);
                }
                else {
                    pCur.remove_prefix(1);
                    return PlaceholderStatus::CLOSING_BRACE_NOT_FOUND;
                }
            }
            else { // ch == '}'
                if (ch1 == '}') {
                    // escape close curly
                    if (pStream) {
                        pStream->get() << '}';
                    }
                    pCur.remove_prefix(2);
                }
                else {
                    return PlaceholderStatus::OPENING_BRACE_NOT_FOUND;
                }
            }
        }

        if (pStream) {
            // again, pCur is guaranteed to have NUL at the end
            // WE DON'T NEED an extra pCur.ends_with('\0') check!!
            // if just 1 character, it's already the NUL, move on
            if (pCur.length() > 1) {
                pCur.remove_suffix(1);
                pStream->get() << pCur;
            }
        }

        return PlaceholderStatus::NO_PLACEHOLDER;
    }

    template <FixedFmtString Fmt>
    consteval FmtValidationData validateFormat() {
        auto cur = Fmt.view();
        FmtValidationData res{};

        PlaceholderStatus s;
        while (
            (s = consumeUntilPlaceholder(cur, std::nullopt))
            != PlaceholderStatus::NO_PLACEHOLDER
        ) {
            if (s != PlaceholderStatus::FOUND_PLACEHOLDER) {
                res.status = s;
                return res;
            }
            res.placeholderCount += 1;
        }
        return res;
    }

    namespace inner {
        template <typename T>
        constexpr void streamArg(FmtStream& pStream, T&& arg) {
            if constexpr (FmtStreamableExclusive<T>) {
                pStream << std::forward<T>(arg);
            }
            else {
                globalDebugHandle->getConverter().toStream(
                    pStream, std::forward<T>(arg)
                );
            }
        }
    } // namespace inner

    template <FixedFmtString Fmt, typename... Args>
    void innerFormat(FmtStream& pStream, Args&&... pArgs) {
        constexpr auto stat = validateFormat<Fmt>();

        static_assert(
            stat.status != PlaceholderStatus::CLOSING_BRACE_NOT_FOUND,
            "Closing Brace not found!"
        );
        static_assert(
            stat.status != PlaceholderStatus::OPENING_BRACE_NOT_FOUND,
            "Opening Brace not found!"
        );
        static_assert(
            !(stat.placeholderCount < sizeof...(pArgs)),
            "More arguments than placeholders!"
        );
        static_assert(
            !(stat.placeholderCount > sizeof...(pArgs)),
            "More placeholders than arguments!"
        );

        auto cur = Fmt.view();

        // don't use a lambda variable, since that makes the
        // it have an unused-variable warning when pArgs is empty
        // the build output just looks ugly for no reason... :/
        (
            [&]<typename T>(T&& arg) {
                consumeUntilPlaceholder(cur, OptStream{pStream});
                inner::streamArg(pStream, std::forward<T>(arg));
            }(std::forward<Args>(pArgs)),
            ...);

        consumeUntilPlaceholder(cur, OptStream{pStream});
        // flush trailing literal text
    }

    template <typename... Args>
    void mergeToFormat(FmtStream& pStream, Args&&... pArgs) {
        (
            [&]<typename T>(T&& arg) {
                inner::streamArg(pStream, std::forward<T>(arg));
            }(std::forward<Args>(pArgs)),
            ...);
    }
} // namespace dbg
