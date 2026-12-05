#pragma once

#include "dbg/FmtStream.hpp"
#include "dbg/LogFormatType.hpp"
#include "dbg/SrcLoc.hpp"
#include "dbg/ThreadInfo.hpp"
#include "dbg/defs.hpp"

#include <array>
#include <atomic>
#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace dbg {

    namespace inner {
        struct LogFormatStat {
            int msgCount;
            int msgIndex;
            int msgRIndex;
        };

        template <std::size_t N>
        consteval LogFormatStat logFormatStats(
            const std::array<LogFormat, N>& formats)
        {
            LogFormatStat stat { };
            auto index = 0;
            for (const auto& f : formats) {
                std::visit(Overloaded {
                               [&](LogFmt fmt) {
                                   if (fmt == LogFmt::Msg) {
                                       stat.msgCount++;
                                       stat.msgIndex = index;
                                       stat.msgRIndex
                                           = formats.size() - index - 1;
                                   }
                               },
                               [](std::string_view sv) { },
                           },
                    f);
                index++;
            }
            return stat;
        }
    } // namespace inner

    template <LogFormatType... Args>
    consteval std::array<LogFormat, sizeof...(Args)> createLogString(
        Args&&... args)
    {
        std::array<LogFormat, sizeof...(Args)> formats { std::forward<Args>(
            args)... };

        auto [msgCount, _, msgRIndex] = inner::logFormatStats(formats);

        if (msgCount != 1) {
            throw "Need exactly ONE (1) message (LogFmt::Msg) format specifier";
        }
        if (msgRIndex != 0) {
            throw "Message (LogFmt::Msg) must be the last format specifier.";
        }

        return formats;
    }

    consteval auto createDefaultLogString()
    {
        return createLogString("[", LogFmt::IsoTime, "] @ ", LogFmt::FnName,
            " >> ", LogFmt::SourceFile, ":", LogFmt::LineNo, " => ",
            LogFmt::Msg);
    }

    struct LogStringInfo {
        SrcLoc loc;
        SysClk::time_point pt = SysClk::now();
    };

    class LogString {
    private:
        using fmtlist = std::vector<LogFormat>;
        using ptrfmtlist = std::shared_ptr<fmtlist>;
        std::atomic<ptrfmtlist> mformats;

    public:
        LogString()
        {
            auto res = createDefaultLogString();
            fmtlist lst { res.begin(), res.end() };
            mformats = std::make_shared<fmtlist>(lst);
        }

        ptrfmtlist getCurrent() const {
            return mformats.load();
        }

        void setNew(const ptrfmtlist& pformats) {
            mformats = std::move(pformats);
        }

        template <std::size_t N>
        void setNew(const std::array<LogFormat, N>& pformats)
        {
            mformats = std::make_shared<fmtlist>(pformats.begin(), pformats.end());
        }

        FmtStream asFormat(const FmtStream& msg, const LogStringInfo& lsi,
            const ThreadInfo* tinfo) const noexcept
        {
            FmtStream fs;
            auto current = getCurrent();

            for (const auto& f : *current) {
                std::visit(Overloaded {
                               [&](std::string_view sv) { fs << sv; },
                               [&](LogFmt lf) {
                                   if (lf == LogFmt::Msg) {
                                       fs << msg;
                                   } else {
                                        std::optional<std::string> s = std::nullopt;
                                        try {
                                            s = logFormatTypeAsString(
                                           lf, lsi.pt, lsi.loc, tinfo);
                                        } catch(...) {}
                                        fs << s.value_or("(null)");
                                   }
                               },
                           },
                    f);
            }

            return fs;
        }
    };
}