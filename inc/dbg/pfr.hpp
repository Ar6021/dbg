#pragma once

#include "dbg/defs.hpp"

#include <array>
#include <concepts>
#include <cstddef>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

#define DBGLOG_INTERNAL_PFR_TIES_NEEDED
#include "./pfr_ties.gen.hpp"

namespace dbg {

    namespace inner {
        struct Any {
            template <class T>
            constexpr operator T() const;
        };

        template <class T, std::size_t... I>
        consteval bool constructible_with(std::index_sequence<I...>) {
            return requires { T{(static_cast<void>(I), Any{})...}; };
        }

        template <class T, std::size_t N>
        inline constexpr bool constructible_with_n =
            constructible_with<T>(std::make_index_sequence<N>{});

        template <class T, std::size_t Low, std::size_t High>
        consteval std::size_t search() {
            if constexpr (Low == High) {
                return Low;
            }
            else {
                constexpr auto Mid = Low + ((High - Low + 1) / 2);
                if constexpr (constructible_with_n<T, Mid>) {
                    return search<T, Mid, High>();
                }
                else {
                    return search<T, Low, Mid - 1>();
                }
            }
        }

        template <class T, std::size_t N = 64>
        consteval std::size_t field_count() {
            static_assert(
                std::is_aggregate_v<T>,
                "field_count requires an aggregate type."
            );
            static_assert(
                !constructible_with_n<T, N + 1>,
                "T has more than Max fields (raise Max)"
            );
            return search<T, 0, N>();
        }

        template <class T>
        constexpr auto tie_fields(const T& t) {
            constexpr std::size_t N = field_count<T>();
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

        template <class T>
        extern const T fake_object; // declared, never defined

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
                tie_fields(fake_object<T>)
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
            }(std::make_index_sequence<field_count<T>()>{});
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
        if constexpr (std::convertible_to<const T&, std::string_view>) {
            oss << '"' << std::string_view(v) << '"';
        }
        else if constexpr (std::same_as<T, bool>) {
            if (v) {
                oss << "true";
            }
            else {
                oss << "false";
            }
        }
        else if constexpr (std::ranges::range<T>) {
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
        else if constexpr (Aggregate<T>) {
            constexpr auto names = fieldNames<T>();
            oss << shortTypeName<T>() << " { ";
            [&]<std::size_t... I>(std::index_sequence<I...>) {
                ((oss << (I ? ", " : "") << names[I] << ": ",
                     aggToString(oss, std::get<I>(inner::tie_fields(v))),
                     void()),
                    ...);
            }(std::make_index_sequence<names.size()>{});
            oss << " }";
        }
        else if constexpr (OStringStreamable<T>) {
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

#undef TIE_CASE
#undef DBGLOG_INTERNAL_PFR_TIES_NEEDED
