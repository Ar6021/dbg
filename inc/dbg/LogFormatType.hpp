#pragma once

#include "dbg/SrcLoc.hpp"
#include "dbg/ThreadInfo.hpp"
#include "dbg/defs.hpp"
#include <bits/chrono.h>
#include <chrono>
#include <format>
#include <iomanip>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <variant>
namespace dbg {
    enum class LogFmt {
        Thread,
        SourceFile,
        IsoTime,
        FnName,
        LineNo,
        Msg,

        TimeYYYY,
        TimeMM,
        TimeDD,

        TimeHH,
        Timemm,
        TimeSS,
        TimeMS,
    };

    using LogFormat = std::variant<LogFmt, std::string_view>;

    template <typename T>
    concept LogFormatType = std::is_convertible_v<T, LogFormat>;

    inline std::optional<std::string> logFormatTypeAsString(const LogFmt ptype,
        const SysClk::time_point& pt, const SrcLoc& sloc,
        const ThreadInfo* tinfo)
    {
        using namespace std::chrono;
        std::stringstream ss;
        const auto localpt = zoned_time { current_zone(), pt }.get_local_time();
        const auto today = floor<days>(localpt);
        const year_month_day date(today);
        const hh_mm_ss time(localpt - today);
        const auto now_millis = floor<milliseconds>(localpt);

        ss << std::setfill('0') << std::setw(2);

        switch (ptype) {
        case LogFmt::Thread:
            ss << std::setw(0);
            if (tinfo != nullptr) {
                ss << tinfo->name;
            } else {
                ss << std::this_thread::get_id();
            }
            break;
        case LogFmt::SourceFile:
            return sloc.filename;
        case LogFmt::LineNo:
            return std::to_string(sloc.lineno);
        case LogFmt::FnName:
            return sloc.functionName;
        case LogFmt::TimeDD:
            ss << date.day();
            break;
        case LogFmt::TimeMM:
            ss << date.month();
            break;
        case LogFmt::TimeYYYY:
            ss << std::setw(4) << date.year();
            break;
        case LogFmt::TimeHH:
            ss << time.hours().count();
            break;
        case LogFmt::Timemm:
            ss << time.minutes().count();
            break;
        case LogFmt::TimeSS:
            ss << time.seconds().count();
            break;
        case LogFmt::TimeMS:
            ss << std::setw(3)
               << duration_cast<milliseconds>(time.subseconds()).count();
            break;
        case LogFmt::IsoTime:
            ss << std::format("{:%F %T}", now_millis);
            break;
        default:
            return { };
        }

        return ss.str();
    }
}