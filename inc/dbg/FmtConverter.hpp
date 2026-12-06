#pragma once

#include "dbg/FmtStream.hpp"
#include "dbg/FmtUtils.hpp"
#include "dbg/Style.hpp"
#include "dbg/defs.hpp"
#include "dbg/pfr.hpp"

#include <functional>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <type_traits>
#include <typeindex>
#include <unordered_map>

namespace dbg {
    class FmtConverter {
    private:
        using Fn = std::function<FmtStream(const void*)>;
        std::unordered_map<std::type_index, Fn> table;

        mutable std::shared_mutex mmtx;

    public:
        FmtConverter() = default;
        FmtConverter(const FmtConverter&) = delete;
        FmtConverter& operator=(const FmtConverter&) = delete;

        static inline FmtStream
        fallback(std::type_index pType, const void* pData) {
            FmtStream ss;
            ss << Style::Yellow << "<" << Style::Red << Style::Bold
               << "unregistered type" << Style::Reset << Style::Yellow << ":"
               << Style::Reset << " " << dbg::getDemangledName(pType)
               << Style::Yellow << ">" << Style::Reset << " = " << Style::Bold
               << pData << Style::Reset;
            return ss;
        }

        template <typename T>
        void registerType(const std::function<FmtStream(const T&)>& fn) {
            using Clean = std::remove_cvref_t<T>;
            // remove cv _ = 'const' , 'volatile'
            // remove _ ref = & , &&

            std::unique_lock lock(mmtx);

            table[typeid(Clean)] = [fn](const void* p) -> FmtStream {
                return fn(*static_cast<const Clean*>(p));
            };
        }

        template <typename T>
        FmtStream& toStream(FmtStream& pStream, const T& obj) const {
            using Clean = std::remove_cvref_t<T>;
            Fn fn;
            {
                std::shared_lock lock(mmtx);
                auto it = table.find(typeid(Clean));
                if (it != table.end()) {
                    fn = it->second;
                }
            }

            const void* p = std::addressof(obj);
            if (fn) {
                return (pStream << fn(p));
            }
            else if constexpr (Aggregate<Clean>) {
                return (pStream << "<unreg>" << aggToString(obj));
            }
            else if constexpr (OStringStreamable<Clean>) {
                // whatever is streamable to ostringstream
                // is also streamable to pStream!
                return pStream << obj;
            }
            else {
                // truly used in fallbacks!!
                return (pStream << fallback(typeid(Clean), p));
            }
        }
    };
} // namespace dbg
