#pragma once

#include "dbg/defs.hpp"

#include <array>
#include <bitset>
#include <concepts>
#include <cstddef>
#include <optional>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>

#define DBGLOG_INTERNAL_PFR_TIES_NEEDED
#include "./pfr_ties.gen.hpp"

#ifndef DBGLOG_PFR_STRING_MAX_PRINT
    #define DBGLOG_PFR_STRING_MAX_PRINT 128
#endif // !DBGLOG_PFR_STRING_MAX_PRINT

namespace dbg {

    namespace inner {
        struct Any {
            template <class T>
            constexpr operator T() const;
        };

        template <class T, std::size_t... I>
        consteval bool is_constructible_with(std::index_sequence<I...>) {
            return requires { T{(static_cast<void>(I), Any{})...}; };
        }

        template <class T, std::size_t N>
        inline constexpr bool is_constructible_with_n =
            is_constructible_with<T>(std::make_index_sequence<N>{});

        template <class T, std::size_t Low, std::size_t High>
        consteval std::size_t max_initializer_count() {
            if constexpr (Low == High) {
                return Low;
            }
            else {
                constexpr auto Mid = Low + ((High - Low + 1) / 2);
                if constexpr (is_constructible_with_n<T, Mid>) {
                    return max_initializer_count<T, Mid, High>();
                }
                else {
                    return max_initializer_count<T, Low, Mid - 1>();
                }
            }
        }

        template <typename T, std::size_t Low, std::size_t High>
        consteval std::size_t min_initializer_count() {
            if constexpr (Low == High || is_constructible_with_n<T, Low>) {
                return Low;
            }
            else {
                return min_initializer_count<T, Low + 1, High>();
            }
        }

        template <
            class T, std::size_t MaxSlots = DBGLOG_INTERNAL_PFR_TIES_COUNT
        >
            requires std::is_aggregate_v<T>
        consteval std::size_t aggregate_field_count() {
            static_assert(
                std::is_aggregate_v<T>,
                "field_count requires an aggregate type."
            );
            static_assert(
                !is_constructible_with_n<T, MaxSlots + 1>,
                "T has more than Max fields (raise MaxSlots)"
            );
            return max_initializer_count<
                T, min_initializer_count<T, 0, MaxSlots>(), MaxSlots
            >();
        }

        template <class T>
            requires std::is_aggregate_v<T>
        constexpr auto aggregate_tie_fields(const T& t) {
            constexpr std::size_t N = aggregate_field_count<T>();
            if constexpr (N == 0) {
                return std::tie();
            }
            DBGLOG_INTERNAL_PFR_TIES(t)
            else static_assert(
                N <= DBGLOG_INTERNAL_PFR_TIES_COUNT,
                "Add more arities. Currently limited "
                "to " DBGLOG_INTERNAL_PFR_TIES_COUNT_STR
            );
        }

        // defined for function local types
        // T is never constructed
        template <class T>
        union FakeStorage {
            char dummy;
            T value;
            constexpr FakeStorage() : dummy{} { }
            constexpr ~FakeStorage() { }
        };

        template <class T>
        inline constexpr FakeStorage<T> fake_storage{};

        template <class T>
        inline constexpr const T& fake_object = fake_storage<T>.value;

        template <auto* P>
        consteval std::string_view name_from_pointer() {
            std::string_view s = __PRETTY_FUNCTION__; // GCC / Clang
            // GCC:   ... [with auto* P = (& fake_object<Person>.Person::name)]
            // Clang: ... [P = &fake_object.name]
            s = s.substr(s.find("P = ") + 4); // start of the pointer expression
            s = s.substr(
                0,
                s.find_first_of(";]")
            ); // drop GCC's "; std::string_view = ..." tail
            s = s.substr(0, s.find_last_not_of(") ") + 1);
            return s.substr(s.find_last_of(".:") + 1);
        }

#if defined(__clang__)
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wundefined-var-template"
#endif
        template <class T, std::size_t I>
        consteval std::string_view field_name() {
            return name_from_pointer<&std::get<I>(
                aggregate_tie_fields(fake_object<T>)
            )>();
        }
#if defined(__clang__)
    #pragma clang diagnostic pop
#endif

        template <class T>
        consteval auto field_names() {
            return []<std::size_t... I>(std::index_sequence<I...>) {
                return std::array<std::string_view, sizeof...(I)>{
                    field_name<T, I>()...
                };
            }(std::make_index_sequence<aggregate_field_count<T>()>{});
        }

        template <class T>
        consteval std::string_view type_name() {
            // GCC:   auto type_name() [with T = ns::Person]
            // Clang: auto type_name() [T = ns::Person]
            std::string_view s = __PRETTY_FUNCTION__;
            auto start = s.find("T = ") + 4;
            auto end = s.find_first_of(";]", start);
            return s.substr(start, end - start);
        }

        template <class T>
        consteval std::string_view short_type_name() {
            constexpr std::string_view full = type_name<T>();
            constexpr auto pos = full.rfind("::");
            return pos == full.npos ? full : full.substr(pos + 2);
        }

        template <typename T>
        struct is_optional : std::false_type { };

        template <typename T>
        struct is_optional<std::optional<T>> : std::true_type { };

        template <typename T>
        inline constexpr bool is_optional_v = is_optional<T>::value;

        template <typename T>
        struct is_variant : std::false_type { };

        template <typename... Ts>
        struct is_variant<std::variant<Ts...>> : std::true_type { };

        template <typename T>
        inline constexpr bool is_variant_v = is_variant<T>::value;

        template <typename T>
        struct is_bitset : std::false_type { };

        template <std::size_t N>
        struct is_bitset<std::bitset<N>> : std::true_type { };

        template <typename T>
        inline constexpr bool is_bitset_v = is_bitset<T>::value;

        inline void
        stream_escaped_char(std::ostringstream& oss, char ch, char quote) {
            static constexpr char hex[] = "0123456789abcdef";
            const auto uchval = static_cast<unsigned char>(ch);
            if (ch == quote || ch == '\\') {
                oss << '\\' << ch;
            }
            else if (ch == '\n') {
                oss << "\\n";
            }
            else if (ch == '\r') {
                oss << "\\r";
            }
            else if (ch == '\t') {
                oss << "\\t";
            }
            else if (uchval < 0x20 || uchval == 0x7f) {
                oss << "\\x" << hex[uchval >> 4] << hex[uchval & 0x0f];
            }
            else {
                oss << ch;
            }
        }

        inline void stream_escaped_string(
            std::ostringstream& oss, std::string_view sv, char quote
        ) {
            oss << quote;
            for (const auto c : sv.substr(0, DBGLOG_PFR_STRING_MAX_PRINT)) {
                stream_escaped_char(oss, c, quote);
            }
            if (sv.length() > DBGLOG_PFR_STRING_MAX_PRINT) {
                oss << "...";
            }
            oss << quote;
        }
    } // namespace inner

    template <class T, std::size_t I>
    consteval std::string_view fieldName() {
        return inner::field_name<T, I>();
    }

    template <class T>
    consteval auto fieldNames() {
        return inner::field_names<T>();
    }

    template <class T>
    consteval std::string_view typeName() {
        return inner::type_name<T>();
    }

    template <class T>
    consteval std::string_view shortTypeName() {
        return inner::short_type_name<T>();
    }

    template <class T>
    concept Aggregate = std::is_aggregate_v<T> && !std::ranges::range<T>;

    template <class T>
    std::ostringstream& aggToString(std::ostringstream& oss, const T& v) {
        using Clean = std::remove_cvref_t<T>;

        if constexpr (std::same_as<Clean, std::nullptr_t>) {
            oss << "nullptr";
        }
        if constexpr (std::same_as<Clean, char>) {
            oss << '\'';
            if (v != 0) {
                inner::stream_escaped_char(oss, v, '\'');
            }
            oss << '\'';
        }
        // something for 'const char*' and 'const char* const'
        // Clean = 'const char*' OR 'const char*'
        // so, it IS pointer - check via is_pointer_v (1)
        // remove pointer -> const char (2)
        // remove const -> char (3)
        // check that (4)
        // phew???
        else if constexpr (
            std::is_pointer_v<Clean> && // 1
            std::same_as< // to -> 4
                std::remove_cv_t< // to -> 3
                    std::remove_pointer_t<Clean> // 2
                >, // 3
            char> // 4
        ) {
            if (v == nullptr) {
                oss << "nullptr";
            }
            else {
                inner::stream_escaped_string(oss, v, '"');
            }
        }
        else if constexpr (std::convertible_to<const T&, std::string_view>) {
            inner::stream_escaped_string(oss, v, '"');
        }
        else if constexpr (std::same_as<Clean, bool>) {
            if (v) {
                oss << "true";
            }
            else {
                oss << "false";
            }
        }
        else if constexpr (std::same_as<Clean, std::byte>) {
            oss << std::to_integer<unsigned int>(v);
        }
        else if constexpr (std::same_as<Clean, std::nullopt_t>) {
            oss << "std::nullopt";
        }
        else if constexpr (inner::is_optional_v<Clean>) {
            if (v) {
                oss << "opt(";
                aggToString(oss, *v);
                oss << ")";
            }
            else {
                oss << "std::nullopt";
            }
        }
        else if constexpr (std::same_as<Clean, std::monostate>) {
            oss << "std::monostate";
        }
        else if constexpr (inner::is_variant_v<Clean>) {
            std::visit(
                [&oss, &v](const auto& val) {
                    oss << "var[" << v.index() << "](";
                    aggToString(oss, val);
                    oss << ")";
                },
                v
            );
        }
        else if constexpr (inner::is_bitset_v<Clean>) {
            if constexpr (Clean{}.size() == 0) {
                oss << "bitset<0>{}";
            }
            else {
                oss << "0b" << v.to_string();
            }
        }
        else if constexpr (std::ranges::range<Clean>) {
            oss << "[";
            auto first = true;
            for (const auto& e : v) {
                if (!first) {
                    oss << ", ";
                }
                first = false;
                aggToString(oss, e);
            }
            oss << "]";
        }
        else if constexpr (Aggregate<Clean>) {
            constexpr auto names = fieldNames<T>();
            oss << shortTypeName<T>() << " { ";
            [&]<std::size_t... I>(std::index_sequence<I...>) {
                ((oss << (I ? ", " : "") << names[I] << ": ",
                     aggToString(
                         oss, std::get<I>(inner::aggregate_tie_fields(v))
                     ),
                     void()),
                    ...);
            }(std::make_index_sequence<names.size()>{});
            oss << " }";
        }
        else if constexpr (OStringStreamable<Clean>) {
            oss << v;
        }
        else {
            static_assert(
                !std::is_same_v<T, T>,
                "Unrecognized type for conversion in ostringstream"
            );
        }
        return oss;
    }

    template <class T>
    std::string aggToString(const T& v) {
        std::ostringstream oss;
        aggToString(oss, v);
        return oss.str();
    }
} // namespace dbg

#undef DBGLOG_INTERNAL_PFR_TIES_NEEDED
