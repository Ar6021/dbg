#pragma once

#include "dbg/FmtStream.hpp"
#include "dbg/Style.hpp"
#include "dbg/defs.hpp"

#include <cstddef>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace dbg {
    class Sinks {
    private:
        struct SinkData {
            std::function<void(const FmtStream&)> handler;
            mutable std::mutex mtx;
        };
        std::vector<std::unique_ptr<SinkData>> sinkData;
        mutable std::shared_mutex listMtx;

        static inline thread_local auto inRender = false;

    public:
        Sinks() = default;
        Sinks(const Sinks&) = delete;
        Sinks(Sinks&&) = delete;
        ~Sinks() = default;

        bool registerSink(std::function<void(const FmtStream&)> pFn) {
            if (!pFn) {
                return false; // uhh... why?
            }

            if (inRender) {
                // throw "Just because you can do something doesn't mean"
                //     " you'd do anything. I hate you.";
                return false;
                // don't allow registrations within a render call
            }

            auto sink = std::make_unique<SinkData>();
            sink->handler = std::move(pFn);

            std::unique_lock lock(listMtx);
            sinkData.push_back(std::move(sink));
            return true;
        }

        std::size_t sinkCount() const noexcept {
            std::shared_lock lock(listMtx);
            return sinkData.size();
        }

        bool render(const FmtStream& pStream) const {
            if (inRender) {
                return false;
                // there's something genuinely wrong with you...
            }

            inRender = true;

            auto properRender = true;
            std::shared_lock lock(listMtx);
            for (const auto& data : sinkData) {
                std::lock_guard l(data->mtx);
                try {
                    data->handler(pStream);
                }
                catch (...) {
                    properRender = false;
                }
            }
            inRender = false; // don't need RAII now
            // to reset this... all exceptions are caught...
            return properRender;
        }
    };
} // namespace dbg

namespace dbg::predefined {
    inline void defaultStdoutSinkWithClr(const FmtStream& pStream) {
        std::string line{};
        for (const auto& item : pStream.data()) {
            std::visit(
                Overloaded{
                    [&line](dbg::Style style) {
#ifndef DBGLOG_RM_STYLE_FROM_PREDEF_STDOUT
                        auto fmtStr = styleToANSI(style);
                        if (fmtStr.has_value()) {
                            line += fmtStr.value();
                        }
#endif // !DBGLOG_RM_STYLE_FROM_PREDEF_STDOUT
                    },
                    [&line](const std::string& s) { line += s; }
                },
                item
            );
        }
        std::cout.write(line.data(), line.size());
    }
} // namespace dbg::predefined
