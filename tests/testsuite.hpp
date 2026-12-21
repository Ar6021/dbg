#pragma once

#include <cstddef>
#include <cstdio>
#include <iomanip>
#include <ios>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <streambuf>
#include <string>
#include <string_view>
#include <utility>


// use styles
// #define DBGLOG_RM_STYLE_FROM_PREDEF_STDOUT

#include "dbg/dbg.hpp"

#define RESET      "\x1b[0m"
#define RESET_FG   "\x1b[39m"
#define RESET_BG   "\x1b[49m"
#define RESET_BOLD "\x1b[22m"

#define BOLD "\x1b[1m"

#define RED    "\x1b[91m"
#define GREEN  "\x1b[92m"
#define YELLOW "\x1b[93m"
#define BLUE   "\x1b[94m"
#define PURPLE "\x1b[95m"
#define CYAN   "\x1b[96m"
#define WHITE  "\x1b[97m"

#define BG_RED    "\x1b[101m"
#define BG_GREEN  "\x1b[102m"
#define BG_YELLOW "\x1b[103m"
#define BG_BLUE   "\x1b[104m"
#define BG_PURPLE "\x1b[105m"
#define BG_CYAN   "\x1b[106m"
#define BG_WHITE  "\x1b[107m"

class CoutShadow {
private:
    class TeeBuf : public std::streambuf {
    private:
        std::streambuf* mtarget;
        bool mpassthrough;
        std::string mcaptured;

    public:
        TeeBuf(std::streambuf* target, bool passthrough)
            : mtarget(target), mpassthrough(passthrough) { }

        const std::string& all() const { return mcaptured; }

        void clear() { mcaptured.clear(); }

    protected:
        int_type overflow(int_type ch) override {
            if (traits_type::eq_int_type(ch, traits_type::eof())) {
                return traits_type::not_eof(ch);
            }

            mcaptured.push_back(traits_type::to_char_type(ch));

            if (mpassthrough) {
                return mtarget->sputc(traits_type::to_char_type(ch));
            }
            return ch;
        }

        std::streamsize xsputn(const char* s, std::streamsize n) override {
            mcaptured.append(s, static_cast<std::size_t>(n));
            if (mpassthrough) {
                return mtarget->sputn(s, n);
            }
            return n;
        }

        int sync() override {
            if (mpassthrough) {
                return mtarget->pubsync();
            }
            else {
                return 0;
            }
        }
    };

    std::streambuf* moriginal;
    TeeBuf mtee;

public:
    explicit CoutShadow(bool pPassthrough)
        : moriginal(std::cout.rdbuf()), mtee(moriginal, pPassthrough) {
        std::cout.rdbuf(&mtee);
    }

    ~CoutShadow() { std::cout.rdbuf(moriginal); }

    CoutShadow(const CoutShadow&) = delete;
    CoutShadow(CoutShadow&&) = delete;
    CoutShadow& operator=(const CoutShadow&) = delete;
    CoutShadow& operator=(CoutShadow&&) = delete;

    [[nodiscard]]
    std::string all() const {
        return mtee.all();
    }

    void clear() { mtee.clear(); }

    [[nodiscard]]
    bool equals(std::string_view expected) const {
        return mtee.all() == expected;
    }

    bool consumeIfEquals(std::string_view expected) {
        if (!equals(expected)) {
            return false;
        }
        clear();
        return true;
    }
};

class TestBlock;

class TestSuite {
private:
    friend class TestBlock;
    std::string mname;
    int mtotaltests = 0;
    int mpassedtests = 0;
    bool mpassthrough = false;

private:
    void m_addTestStatus(bool pass) {
        mtotaltests++;
        if (pass) {
            mpassedtests++;
        }
    }

    void m_reportGroup() const {
        std::stringstream ss;

        if (mpassedtests == mtotaltests) {
            ss << "[PASSED-SUITE]==> " << mname << " (100% = " << mpassedtests
               << "/" << mtotaltests << ")\n";
        }
        else {
            auto passrate =
                (static_cast<float>(mpassedtests) / mtotaltests) * 100;

            ss << "[FAILED-SUITE]==> " << mname
               << "\nTotal tests:  " << mtotaltests
               << "\nFailed tests: " << (mtotaltests - mpassedtests)
               << "\nPassed tests: " << mpassedtests
               << "\nPass Rate:    " << std::fixed << std::setprecision(2)
               << passrate << "\n";
        }
        std::printf("%s", ss.str().c_str());
    }

public:
    explicit TestSuite(const std::string& name, bool passthrough = false)
        : mname(name), mpassthrough(passthrough) { }
    ~TestSuite() { m_reportGroup(); }

    int status() { return !(mpassedtests == mtotaltests); }

    TestSuite(const TestSuite&) = delete;
    TestSuite(TestSuite&&) = delete;
    TestSuite& operator=(const TestSuite&) = delete;
    TestSuite& operator=(TestSuite&&) = delete;
};

class TestBlock {
private:
    int mpassed = 0;
    int mtotal = 0;
    bool mfailImmediately = false;
    std::string mname;
    CoutShadow mshadow;
    TestSuite* msuite = nullptr;

private:
    void m_reportFailure(
        std::optional<std::pair<std::string_view, std::string_view>> duo =
            std::nullopt
    ) const {
        std::stringstream ss;
        ss << "[FAILED]==> " << mname;

        if (duo) {
            ss << "\n[!] In test " << mtotal << "\nExpected: \"" << duo->first
               << "\"\nGot:      \"" << duo->second << "\"\n";
        }
        else {
            ss << " (" << mpassed << "/" << mtotal << ")\n";
        }
        std::printf("%s", ss.str().c_str());
    }

    void m_reportPass() const {
        std::stringstream ss;
        ss << "[PASSED]==> " << mname << " (" << mpassed << "/" << mtotal
           << ")\n";
        std::printf("%s", ss.str().c_str());
    }

public:
    explicit TestBlock(
        std::string_view name, TestSuite* suite = nullptr,
        std::optional<bool> passthrough = std::nullopt,
        bool failImmediately = false
    )
        : mfailImmediately(failImmediately), mname(name),
          mshadow(passthrough.value_or(
              suite != nullptr ? suite->mpassthrough : true
          )),
          msuite(suite) { }

    ~TestBlock() {
        if (mpassed != mtotal) {
            m_reportFailure();
        }
        else {
            m_reportPass();
        }
    }

    TestBlock(const TestBlock&) = delete;
    TestBlock(TestBlock&&) = delete;
    TestBlock& operator=(const TestBlock&) = delete;
    TestBlock& operator=(TestBlock&&) = delete;

    int status() { return !(mpassed == mtotal); }

    bool check(std::string_view oth) {
        if (mfailImmediately && (mpassed != mtotal)) {
            throw std::runtime_error(
                std::string("Stale TestBlock \"") + mname
                + "\". Use a new TestBlock."
            );
        }

        mtotal++;
        auto res = mshadow.consumeIfEquals(oth);
        if (msuite) {
            msuite->m_addTestStatus(res);
        }
        if (res) {
            mpassed++;
        }
        else if (mfailImmediately) {
            m_reportFailure({
                {oth, mshadow.all()}
            });
            mshadow.clear();
        }
        else {
            mshadow.clear();
        }

        return res;
    }
};
