#include "./testsuite.hpp"

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <numbers>
#include <string>
#include <type_traits>

#define NS(x) std::to_string(x)

template <typename T>
using nl = std::numeric_limits<T>;

template <std::floating_point T>
std::string fs(T val) {
    char buf[128] = {};
    if constexpr (std::is_same_v<T, long double>) {
        std::snprintf(buf, sizeof(buf), "%Lg", val);
    }
    else {
        std::snprintf(buf, sizeof(buf), "%g", val);
    }
    return std::string(buf);
}

void test_boolean_types(TestSuite& suite) {
    TestBlock t("Boolean Types", &suite);
    dbgprintf("bool: {} {}\n", true, false);
    t.check("bool: 1 0\n");

    dbgprintf("bool min: {}\n", nl<bool>::min());
    t.check("bool min: " + NS(nl<bool>::min()) + "\n");

    dbgprintf("bool max: {}\n", nl<bool>::max());
    t.check("bool max: " + NS(nl<bool>::max()) + "\n");

    dbgprintf(
        "bool from int: {} {}\n", static_cast<bool>(0), static_cast<bool>(42)
    );
    t.check("bool from int: " + NS(false) + " " + NS(true) + "\n");
}

void test_char_derivative_types(TestSuite& suite) {
    TestBlock t("Char Derivative Types", &suite);

    dbgprintf("char: {}\n", 'A');
    t.check("char: A\n");
    dbgprintf("uchar: {}\n", static_cast<unsigned char>('A'));
    t.check("uchar: A\n");
    dbgprintf("schar: {}\n", static_cast<signed char>('A'));
    t.check("schar: A\n");
}

void test_integral_types(TestSuite& suite) {
    TestBlock t("Integral Types", &suite);

    dbgprintf("short: {}\n", static_cast<short>(1));
    t.check("short: 1\n");
    dbgprintf("ushort: {}\n", static_cast<unsigned short>(1));
    t.check("ushort: 1\n");
    dbgprintf("int: {}\n", 1);
    t.check("int: 1\n");
    dbgprintf("uint: {}\n", 1u);
    t.check("uint: 1\n");
    dbgprintf("long: {}\n", 1l);
    t.check("long: 1\n");
    dbgprintf("ulong: {}\n", 1ul);
    t.check("ulong: 1\n");
    dbgprintf("llong: {}\n", 1ll);
    t.check("llong: 1\n");
    dbgprintf("ullong: {}\n", 1ull);
    t.check("ullong: 1\n");

    using nls = nl<short>;
    using nlus = nl<unsigned short>;
    using nli = nl<int>;
    using nlui = nl<unsigned int>;
    using nll = nl<long>;
    using nlul = nl<unsigned long>;
    using nlll = nl<long long>;
    using nlull = nl<unsigned long long>;

    dbgprintf("short min: {}\n", nls::min());
    t.check("short min: " + NS(nls::min()) + "\n");
    dbgprintf("short max: {}\n", nls::max());
    t.check("short max: " + NS(nls::max()) + "\n");

    dbgprintf("ushort min: {}\n", nlus::min());
    t.check("ushort min: " + NS(nlus::min()) + "\n");
    dbgprintf("ushort max: {}\n", nlus::max());
    t.check("ushort max: " + NS(nlus::max()) + "\n");

    dbgprintf("int min: {}\n", nli::min());
    t.check("int min: " + NS(nli::min()) + "\n");
    dbgprintf("int max: {}\n", nli::max());
    t.check("int max: " + NS(nli::max()) + "\n");

    dbgprintf("uint min: {}\n", nlui::min());
    t.check("uint min: " + NS(nlui::min()) + "\n");
    dbgprintf("uint max: {}\n", nlui::max());
    t.check("uint max: " + NS(nlui::max()) + "\n");

    dbgprintf("long min: {}\n", nll::min());
    t.check("long min: " + NS(nll::min()) + "\n");
    dbgprintf("long max: {}\n", nll::max());
    t.check("long max: " + NS(nll::max()) + "\n");

    dbgprintf("ulong min: {}\n", nlul::min());
    t.check("ulong min: " + NS(nlul::min()) + "\n");
    dbgprintf("ulong max: {}\n", nlul::max());
    t.check("ulong max: " + NS(nlul::max()) + "\n");

    dbgprintf("llong min: {}\n", nlll::min());
    t.check("llong min: " + NS(nlll::min()) + "\n");
    dbgprintf("llong max: {}\n", nlll::max());
    t.check("llong max: " + NS(nlll::max()) + "\n");

    dbgprintf("ullong min: {}\n", nlull::min());
    t.check("ullong min: " + NS(nlull::min()) + "\n");
    dbgprintf("ullong max: {}\n", nlull::max());
    t.check("ullong max: " + NS(nlull::max()) + "\n");

    dbgprintf("int min+1: {}\n", nli::min() + 1);
    t.check("int min+1: " + NS(nli::min() + 1) + "\n");
    dbgprintf("int max-1: {}\n", nli::max() - 1);
    t.check("int max-1: " + NS(nli::max() - 1) + "\n");

    dbgprintf("int zero: {}\n", 0);
    t.check("int zero: " + NS(0) + "\n");
    dbgprintf("int -1: {}\n", -1);
    t.check("int -1: " + NS(-1) + "\n");

    dbgprintf("llong min+1: {}\n", nlll::min() + 1);
    t.check("llong min+1: " + NS(nlll::min() + 1) + "\n");
    dbgprintf("llong max-1: {}\n", nlll::max() - 1);
    t.check("llong max-1: " + NS(nlll::max() - 1) + "\n");

    dbgprintf("digit boundaries: {} {} {} {}\n", 9, 10, 99, 100);
    t.check(
        "digit boundaries: " + NS(9) + " " + NS(10) + " " + NS(99) + " "
        + NS(100) + "\n"
    );

    dbgprintf("power of two boundaries: {} {}\n", 1 << 15, 1 << 16);
    t.check(
        "power of two boundaries: " + NS(1 << 15) + " " + NS(1 << 16) + "\n"
    );

    unsigned short us = 0;
    --us;
    dbgprintf("ushort 0-1: {}\n", us);
    t.check("ushort 0-1: " + NS(nlus::max()) + "\n");

    unsigned int ui = 0;
    --ui;
    dbgprintf("uint 0-1: {}\n", ui);
    t.check("uint 0-1: " + NS(nlui::max()) + "\n");

    unsigned long long ull = nlull::max();
    ++ull;
    dbgprintf("ullong max+1: {}\n", ull);
    t.check("ullong max+1: " + NS(nlull::min()) + "\n");

    dbgprintf("(uint)-1: {}\n", static_cast<unsigned int>(-1));
    t.check("(uint)-1: " + NS(nlui::max()) + "\n");
}

void test_fixed_width_integral_types(TestSuite& suite) {
    TestBlock t("Fixed width integral types", &suite);

    dbgprintf("int16_t: {}\n", static_cast<std::int16_t>(1));
    t.check("int16_t: 1\n");
    dbgprintf("uint16_t: {}\n", static_cast<std::uint16_t>(1));
    t.check("uint16_t: 1\n");
    dbgprintf("int32_t: {}\n", static_cast<std::int32_t>(1));
    t.check("int32_t: 1\n");
    dbgprintf("uint32_t: {}\n", static_cast<std::uint32_t>(1));
    t.check("uint32_t: 1\n");
    dbgprintf("int64_t: {}\n", static_cast<std::int64_t>(1));
    t.check("int64_t: 1\n");
    dbgprintf("uint64_t: {}\n", static_cast<std::uint64_t>(1));
    t.check("uint64_t: 1\n");

    using nli8 = nl<std::int8_t>;
    using nlu8 = nl<std::uint8_t>;
    using nli16 = nl<std::int16_t>;
    using nlu16 = nl<std::uint16_t>;
    using nli32 = nl<std::int32_t>;
    using nlu32 = nl<std::uint32_t>;
    using nli64 = nl<std::int64_t>;
    using nlu64 = nl<std::uint64_t>;

    // 8-bit types are cast to int; they are char types and may format
    // as characters.
    dbgprintf(
        "int8_t min/max: {} {}\n", static_cast<int>(nli8::min()),
        static_cast<int>(nli8::max())
    );
    t.check(
        "int8_t min/max: " + std::to_string(static_cast<int>(nli8::min())) + " "
        + NS(static_cast<int>(nli8::max())) + "\n"
    );

    dbgprintf(
        "uint8_t min/max: {} {}\n", static_cast<int>(nlu8::min()),
        static_cast<int>(nlu8::max())
    );
    t.check(
        "uint8_t min/max: " + NS(static_cast<int>(nlu8::min())) + " "
        + NS(static_cast<int>(nlu8::max())) + "\n"
    );

    dbgprintf("int16_t min: {}\n", nli16::min());
    t.check("int16_t min: " + NS(nli16::min()) + "\n");
    dbgprintf("int16_t max: {}\n", nli16::max());
    t.check("int16_t max: " + NS(nli16::max()) + "\n");

    dbgprintf("uint16_t min: {}\n", nlu16::min());
    t.check("uint16_t min: " + NS(nlu16::min()) + "\n");
    dbgprintf("uint16_t max: {}\n", nlu16::max());
    t.check("uint16_t max: " + NS(nlu16::max()) + "\n");

    dbgprintf("int32_t min: {}\n", nli32::min());
    t.check("int32_t min: " + NS(nli32::min()) + "\n");
    dbgprintf("int32_t max: {}\n", nli32::max());
    t.check("int32_t max: " + NS(nli32::max()) + "\n");

    dbgprintf("uint32_t min: {}\n", nlu32::min());
    t.check("uint32_t min: " + NS(nlu32::min()) + "\n");
    dbgprintf("uint32_t max: {}\n", nlu32::max());
    t.check("uint32_t max: " + NS(nlu32::max()) + "\n");

    dbgprintf("int64_t min: {}\n", nli64::min());
    t.check("int64_t min: " + NS(nli64::min()) + "\n");
    dbgprintf("int64_t max: {}\n", nli64::max());
    t.check("int64_t max: " + NS(nli64::max()) + "\n");

    dbgprintf("uint64_t min: {}\n", nlu64::min());
    t.check("uint64_t min: " + NS(nlu64::min()) + "\n");
    dbgprintf("uint64_t max: {}\n", nlu64::max());
    t.check("uint64_t max: " + NS(nlu64::max()) + "\n");

    using nlim = nl<std::intmax_t>;
    using nlum = nl<std::uintmax_t>;
    using nlsz = nl<std::size_t>;
    using nlpd = nl<std::ptrdiff_t>;

    dbgprintf("intmax_t min: {}\n", nlim::min());
    t.check("intmax_t min: " + NS(nlim::min()) + "\n");
    dbgprintf("intmax_t max: {}\n", nlim::max());
    t.check("intmax_t max: " + NS(nlim::max()) + "\n");
    dbgprintf("uintmax_t max: {}\n", nlum::max());
    t.check("uintmax_t max: " + NS(nlum::max()) + "\n");

    dbgprintf("size_t max: {}\n", nlsz::max());
    t.check("size_t max: " + NS(nlsz::max()) + "\n");
    dbgprintf("ptrdiff_t min: {}\n", nlpd::min());
    t.check("ptrdiff_t min: " + NS(nlpd::min()) + "\n");
    dbgprintf("ptrdiff_t max: {}\n", nlpd::max());
    t.check("ptrdiff_t max: " + NS(nlpd::max()) + "\n");
}

void test_floating_point_types(TestSuite& suite) {
    TestBlock t("Floating point types", &suite);
    dbgprintf("float: {}\n", std::numbers::pi_v<float>);
    t.check("float: 3.14159\n");
    dbgprintf("double: {}\n", std::numbers::pi_v<double>);
    t.check("double: 3.14159\n");
    dbgprintf("long double: {}\n", 1.25L);
    t.check("long double: 1.25\n");
    dbgprintf("float zero: {}\n", 0.0f);
    t.check("float zero: 0\n");
    dbgprintf("float negative: {}\n", -1.5f);
    t.check("float negative: -1.5\n");
    dbgprintf("double infinity: {}\n", nl<double>::infinity());
    t.check("double infinity: inf\n");
    dbgprintf("double nan: {}\n", nl<double>::quiet_NaN());
    t.check("double nan: nan\n");

    using nlf = nl<float>;

    dbgprintf("float max: {}\n", nlf::max());
    t.check("float max: " + fs(nlf::max()) + "\n");

    dbgprintf("float lowest: {}\n", nlf::lowest());
    t.check("float lowest: " + fs(nlf::lowest()) + "\n");

    dbgprintf("float min (smallest normal): {}\n", nlf::min());
    t.check("float min (smallest normal): " + fs(nlf::min()) + "\n");

    dbgprintf("float denorm_min: {}\n", nlf::denorm_min());
    t.check("float denorm_min: " + fs(nlf::denorm_min()) + "\n");

    dbgprintf("float epsilon: {}\n", nlf::epsilon());
    t.check("float epsilon: " + fs(nlf::epsilon()) + "\n");

    dbgprintf("float infinity: {}\n", nlf::infinity());
    t.check("float infinity: " + fs(nlf::infinity()) + "\n");

    dbgprintf("float -infinity: {}\n", -nlf::infinity());
    t.check("float -infinity: " + fs(-nlf::infinity()) + "\n");

    dbgprintf("float nan: {}\n", nlf::quiet_NaN());
    t.check("float nan: " + fs(nlf::quiet_NaN()) + "\n");

    using nld = nl<double>;

    dbgprintf("double max: {}\n", nld::max());
    t.check("double max: " + fs(nld::max()) + "\n");

    dbgprintf("double lowest: {}\n", nld::lowest());
    t.check("double lowest: " + fs(nld::lowest()) + "\n");

    dbgprintf("double min (smallest normal): {}\n", nld::min());
    t.check("double min (smallest normal): " + fs(nld::min()) + "\n");

    dbgprintf("double denorm_min: {}\n", nld::denorm_min());
    t.check("double denorm_min: " + fs(nld::denorm_min()) + "\n");

    dbgprintf("double epsilon: {}\n", nld::epsilon());
    t.check("double epsilon: " + fs(nld::epsilon()) + "\n");

    dbgprintf("double -infinity: {}\n", -nld::infinity());
    t.check("double -infinity: " + fs(-nld::infinity()) + "\n");
    dbgprintf("negative zero: {}\n", -0.0);
    t.check("negative zero: " + fs(-0.0) + "\n");

    dbgprintf("float negative zero: {}\n", -0.0f);
    t.check("float negative zero: " + fs(-0.0f) + "\n");

    dbgprintf("signaling nan: {}\n", nl<double>::signaling_NaN());
    t.check("signaling nan: " + fs(nl<double>::signaling_NaN()) + "\n");

    const double dmax = nl<double>::max();
    dbgprintf("max*2 overflow: {}\n", dmax * 2.0);
    t.check("max*2 overflow: " + fs(dmax * 2.0) + "\n");

    const float fmax = nl<float>::max();
    dbgprintf("float overflow: {}\n", fmax * 2.0f);
    t.check("float overflow: " + fs(fmax * 2.0f) + "\n");

    dbgprintf("large/small: {} {}\n", 1e10, 1e-10);
    t.check("large/small: " + fs(1e10) + " " + fs(1e-10) + "\n");

    // %g switches to exponent notation when exp >= precision (6)
    dbgprintf("exponent switch: {} {}\n", 100000.0, 1000000.0);
    t.check("exponent switch: " + fs(100000.0) + " " + fs(1000000.0) + "\n");

    using nlld = nl<long double>;

    dbgprintf("long double max: {}\n", nlld::max());
    t.check("long double max: " + fs(nlld::max()) + "\n");

    dbgprintf("long double lowest: {}\n", nlld::lowest());
    t.check("long double lowest: " + fs(nlld::lowest()) + "\n");

    dbgprintf("long double min: {}\n", nlld::min());
    t.check("long double min: " + fs(nlld::min()) + "\n");

    dbgprintf("long double epsilon: {}\n", nlld::epsilon());
    t.check("long double epsilon: " + fs(nlld::epsilon()) + "\n");

    dbgprintf("long double infinity: {}\n", nlld::infinity());
    t.check("long double infinity: " + fs(nlld::infinity()) + "\n");

    dbgprintf("long double nan: {}\n", nlld::quiet_NaN());
    t.check("long double nan: " + fs(nlld::quiet_NaN()) + "\n");
}

int main() {
    TestSuite s("Primitive Types");
    test_boolean_types(s);
    test_char_derivative_types(s);
    test_integral_types(s);
    test_fixed_width_integral_types(s);
    test_floating_point_types(s);

    return s.status();
}
