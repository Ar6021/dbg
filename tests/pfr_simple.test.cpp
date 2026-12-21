#include "./testsuite.hpp"

#include <bitset>
#include <cstddef>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>


template <typename T>
using nl = std::numeric_limits<T>;

template <typename T>
using vec = std::vector<T>;

template <typename T>
using opt = std::optional<T>;

template <typename... Ts>
using var = std::variant<Ts...>;

using namespace std::literals;

struct Vec2D {
    float x, y;
};

struct CharOnlyTest {
    char ch;
    char upcase = 'A', lowcase = 'a', digit = '1';
};

struct IntOnlyTest {
    int num1, num2, num3 = -3;
};

struct LongOnlyTest {
    long num1, num2, num3;
};

struct FloatOnlyTest {
    float x = nl<float>::infinity(), y = -0.0f;
    float z = nl<float>::quiet_NaN();
};

struct DoubleOnlyTest {
    double x = nl<double>::infinity(), y = -0.0;
    double z = nl<double>::quiet_NaN();
};

struct MixedIntTest {
    char ch = 'a';
    short si = 1;
    int i = 2;
    long li = 4;
    long long lli = 5;
};

struct MixedFloatTest {
    float xf = nl<float>::infinity(), yf = -0.0f;
    float zf = nl<float>::quiet_NaN();
    double xd = nl<double>::infinity(), yd = -0.0;
    double zd = nl<double>::quiet_NaN();
};

struct RawCStringTest {
    const char* strNull;
    const char* empty = "";
    const char* hello = "hello";
    const char* const strNullc;
    const char* const emptyc = "";
    const char* const helloc = "hello";
};

struct CppStringTest {
    std::string none;
    std::string empty = "";
    std::string hello = "hello";
    std::string_view svnone;
    std::string_view svempty = "";
    std::string_view svhello = "hello";
};


struct EmptyStdVectorTest {
    vec<int> vInt;
    vec<char> vChar;
    vec<float> vFloat;
    vec<const char*> vCStr;
    vec<std::string> vStr;
    vec<std::string_view> vSv;
    vec<Vec2D> vV2d;
};

struct SameStdVectorTest {
    vec<int> vInt = vec<int>(3, 5);
    vec<char> vCharEmpty = vec<char>(3);
    vec<char> vChar = vec<char>(3, 'A');
    vec<float> vFloat = vec<float>(3, 1.0f);
    vec<const char*> vCStr = vec<const char*>(3, "aA");
    vec<std::string> vStr = vec<std::string>(3, "bB");
    vec<std::string_view> vSv = vec<std::string_view>(3, "cC");
    vec<Vec2D> vV2d = vec<Vec2D>(3, {1.0f, 1.0f});
};

struct StdVectorTest {
    vec<int> vInt = {1, -2, 3};
    vec<char> vChar = {0, 'A', 'b', '1'};
    vec<float> vFloat = {nl<float>::infinity(), -0.0f, nl<float>::quiet_NaN()};
    vec<const char*> vCStr = {"aC1", "bB2", nullptr, ""};
    vec<std::string> vStr = {"dE1", "eD2", ""};
    vec<std::string_view> vSv = {"xY1", "yX2", ""};
    vec<Vec2D> vV2d = {
        {},
        {0, 0},
        {1, -1}
    };
};

struct EmptyStdOptionalTest {
    opt<int> nInt;
    opt<char> nChar;
    opt<float> nFloat;
    opt<const char*> nCStr;
    opt<std::string> nStr;
    opt<std::string_view> nSv;
    opt<Vec2D> nV2d;
};

struct StdOptionalTest {
    opt<int> oInt = 1;
    opt<char> oCharEmpty = char{};
    opt<char> oChar = 'A';
    opt<float> oFloat = 1.0f;
    opt<const char*> oCStr1 = "hello";
    opt<const char*> oCStr2 = nullptr;
    opt<std::string> oStr = "hello";
    opt<std::string_view> oSv = "hello";
    opt<Vec2D> oV2d = {
        {1.0f, 2.0f}
    };
};

struct EmptySingleStdVariantTest {
    var<int> rInt;
    var<char> rCharEmpty{char{}};
    var<char> rChar{'A'};
    var<float> rFloat;
    var<const char*> rCStr;
    var<std::string> rStr;
    var<std::string_view> rSv;
    var<Vec2D> rV2d;
};

struct EmptyMultiStdVariantTest {
    struct dummy { };

    var<int, dummy> rInt1{1};
    var<dummy, int> rInt2{2};
    var<char, dummy> rCharEmpty1{char{}};
    var<dummy, char> rCharEmpty2{char{}};
    var<char, dummy> rChar1{'A'};
    var<dummy, char> rChar2{'b'};
    var<float, dummy> rFloat1{nl<float>::infinity()};
    var<dummy, float> rFloat2{nl<float>::quiet_NaN()};
    var<const char*, dummy> rCStr1{nullptr};
    var<dummy, const char*> rCStr2{nullptr};
    var<const char*, dummy> rCStr3{"hello"};
    var<dummy, const char*> rCStr4{"hello"};
    var<std::string, dummy> rStr1{"what?"};
    var<dummy, std::string> rStr2{"yooo"};
    var<std::string_view, dummy> rSv1{"dead"};
    var<dummy, std::string_view> rSv2{"eeee"};
    var<Vec2D, dummy> rV2d1{Vec2D{}};
    var<dummy, Vec2D> rV2d2{
        Vec2D{1, 2}
    };
};

struct MonoStdVariantTest {
    using mono = std::monostate;

    var<mono> rMono;
    var<mono, int> rInt;
    var<mono, char> rChar;
    var<mono, float> rFloat;
    var<mono, const char*> rCStr;
    var<mono, std::string> rStr;
    var<mono, std::string_view> rSv;
};

struct ValuedMonoStdVariantTest {
    using mono = std::monostate;

    var<mono, int> rInt{1};
    var<mono, char> rCharEmpty{char{}};
    var<mono, char> rChar{'A'};
    var<mono, float> rFloat{1.0f};
    var<mono, const char*> rCStr1{nullptr};
    var<mono, const char*> rCStr2{"hello"};
    var<mono, std::string> rStr{"str"};
    var<mono, std::string_view> rSv{"sv"};
};

struct StdVariantTest {
    using tvar =
        var<std::monostate, int, char, float, const char*, std::string,
            std::string_view>;

    tvar rMono{};
    tvar rInt{1};
    tvar rCharEmpty{char{}};
    tvar rChar{'A'};
    tvar rFloat{nl<float>::quiet_NaN()};
    tvar rCStr1{nullptr};
    tvar rCStr2{"hello"};
    tvar rStr{"str"s};
    tvar rSv{"sv"sv};
};

struct StdBitsetTest {
    template <std::size_t N>
    using bs = std::bitset<N>;

    bs<0> nilBs;
    bs<1> bs1;
    bs<5> bs5;
    bs<8> bs8;
    bs<25> bs25;
    bs<32> bs32;
    bs<33> bs33;
    bs<64> bs64;
};

struct StdByteTest {
    std::byte empty;
    std::byte b1{0};
    std::byte b2{10};
};

void test_globals_primitive_pfr(TestSuite& ts) {
    TestBlock t("Primitive Global Struct PFR", &ts);
    dbgprintf("{}\n", Vec2D{});
    t.check("<unreg>Vec2D { x: 0, y: 0 }\n");
    dbgprintf("{}\n", CharOnlyTest{});
    t.check(
        "<unreg>CharOnlyTest { ch: '', upcase: 'A', lowcase: 'a', digit: '1' "
        "}\n"
    );
    dbgprintf("{}\n", IntOnlyTest{});
    t.check("<unreg>IntOnlyTest { num1: 0, num2: 0, num3: -3 }\n");
    dbgprintf("{}\n", LongOnlyTest{});
    t.check("<unreg>LongOnlyTest { num1: 0, num2: 0, num3: 0 }\n");
    dbgprintf("{}\n", FloatOnlyTest{});
    t.check("<unreg>FloatOnlyTest { x: inf, y: -0, z: nan }\n");
    dbgprintf("{}\n", DoubleOnlyTest{});
    t.check("<unreg>DoubleOnlyTest { x: inf, y: -0, z: nan }\n");
    dbgprintf("{}\n", MixedIntTest{});
    t.check("<unreg>MixedIntTest { ch: 'a', si: 1, i: 2, li: 4, lli: 5 }\n");
    dbgprintf("{}\n", MixedFloatTest{});
    t.check(
        "<unreg>MixedFloatTest { xf: inf, yf: -0, zf: nan, xd: inf, yd: "
        "-0, zd: nan }\n"
    );
    dbgprintf("{}\n", RawCStringTest{});
    t.check(
        "<unreg>RawCStringTest { strNull: nullptr, empty: \"\", hello: "
        "\"hello\", strNullc: nullptr, emptyc: \"\", helloc: \"hello\" }\n"
    );
    dbgprintf("{}\n", CppStringTest{});
    t.check(
        "<unreg>CppStringTest { none: \"\", empty: \"\", hello: \"hello\", "
        "svnone: \"\", svempty: \"\", svhello: \"hello\" }\n"
    );
}

void test_globals_stdlib_vector_pfr(TestSuite& ts) {
    TestBlock t("Stdlib Global Vector Struct PFR", &ts);
    dbgprintf("{}\n", EmptyStdVectorTest{});
    t.check(
        "<unreg>EmptyStdVectorTest { vInt: [], vChar: [], vFloat: [], vCStr: "
        "[], vStr: [], vSv: [], vV2d: [] }\n"
    );
    dbgprintf("{}\n", SameStdVectorTest{});
    t.check(
        "<unreg>SameStdVectorTest { vInt: [5, 5, 5], vCharEmpty: ['', '', ''], "
        "vChar: ['A', 'A', 'A'], vFloat: [1, 1, 1], vCStr: [\"aA\", \"aA\", "
        "\"aA\"], vStr: [\"bB\", \"bB\", \"bB\"], vSv: [\"cC\", \"cC\", "
        "\"cC\"], vV2d: [Vec2D { x: 1, y: 1 }, Vec2D { x: 1, y: 1 }, Vec2D { "
        "x: 1, y: 1 }] }\n"
    );
    dbgprintf("{}\n", StdVectorTest{});
    t.check(
        "<unreg>StdVectorTest { vInt: [1, -2, 3], vChar: ['', 'A', 'b', '1'], "
        "vFloat: [inf, -0, nan], vCStr: [\"aC1\", \"bB2\", nullptr, \"\"], "
        "vStr: [\"dE1\", \"eD2\", \"\"], vSv: [\"xY1\", \"yX2\", \"\"], vV2d: "
        "[Vec2D { x: 0, y: 0 }, Vec2D { x: 0, y: 0 }, Vec2D { x: 1, y: -1 }] "
        "}\n"
    );
}

void test_globals_stdlib_optional_pfr(TestSuite& ts) {
    TestBlock t("Stdlib Global Optional Struct PFR", &ts);
    dbgprintf("{}\n", EmptyStdOptionalTest{});
    t.check(
        "<unreg>EmptyStdOptionalTest { nInt: std::nullopt, nChar: "
        "std::nullopt, nFloat: std::nullopt, nCStr: std::nullopt, nStr: "
        "std::nullopt, nSv: std::nullopt, nV2d: std::nullopt }\n"
    );
    dbgprintf("{}\n", StdOptionalTest{});
    t.check(
        "<unreg>StdOptionalTest { oInt: opt(1), oCharEmpty: opt(''), oChar: "
        "opt('A'), oFloat: opt(1), oCStr1: opt(\"hello\"), oCStr2: "
        "opt(nullptr), oStr: opt(\"hello\"), oSv: opt(\"hello\"), oV2d: "
        "opt(Vec2D { x: 1, y: 2 }) }\n"
    );
}

void test_globals_stdlib_variant_pfr(TestSuite& ts) {
    TestBlock t("Stdlib Global Variant Struct PFR", &ts);
    dbgprintf("{}\n", EmptySingleStdVariantTest{});
    t.check(
        "<unreg>EmptySingleStdVariantTest { rInt: var[0](0), rCharEmpty: "
        "var[0](''), rChar: var[0]('A'), rFloat: var[0](0), rCStr: "
        "var[0](nullptr), rStr: var[0](\"\"), rSv: var[0](\"\"), rV2d: "
        "var[0](Vec2D { x: 0, y: 0 }) }\n"
    );
    dbgprintf("{}\n", EmptyMultiStdVariantTest{});
    t.check(
        "<unreg>EmptyMultiStdVariantTest { rInt1: var[0](1), rInt2: var[1](2), "
        "rCharEmpty1: var[0](''), rCharEmpty2: var[1](''), rChar1: "
        "var[0]('A'), rChar2: var[1]('b'), rFloat1: var[0](inf), rFloat2: "
        "var[1](nan), rCStr1: var[0](nullptr), rCStr2: var[1](nullptr), "
        "rCStr3: var[0](\"hello\"), rCStr4: var[1](\"hello\"), rStr1: "
        "var[0](\"what?\"), rStr2: var[1](\"yooo\"), rSv1: var[0](\"dead\"), "
        "rSv2: var[1](\"eeee\"), rV2d1: var[0](Vec2D { x: 0, y: 0 }), rV2d2: "
        "var[1](Vec2D { x: 1, y: 2 }) }\n"
    );
    dbgprintf("{}\n", MonoStdVariantTest{});
    t.check(
        "<unreg>MonoStdVariantTest { rMono: var[0](std::monostate), rInt: "
        "var[0](std::monostate), rChar: var[0](std::monostate), rFloat: "
        "var[0](std::monostate), rCStr: var[0](std::monostate), rStr: "
        "var[0](std::monostate), rSv: var[0](std::monostate) }\n"
    );
    dbgprintf("{}\n", ValuedMonoStdVariantTest{});
    t.check(
        "<unreg>ValuedMonoStdVariantTest { rInt: var[1](1), rCharEmpty: "
        "var[1](''), rChar: var[1]('A'), rFloat: var[1](1), rCStr1: "
        "var[1](nullptr), rCStr2: var[1](\"hello\"), rStr: var[1](\"str\"), "
        "rSv: var[1](\"sv\") }\n"
    );
    dbgprintf("{}\n", StdVariantTest{});
    t.check(
        "<unreg>StdVariantTest { rMono: var[0](std::monostate), rInt: "
        "var[1](1), rCharEmpty: var[2](''), rChar: var[2]('A'), rFloat: "
        "var[3](nan), rCStr1: var[4](nullptr), rCStr2: var[4](\"hello\"), "
        "rStr: var[5](\"str\"), rSv: var[6](\"sv\") }\n"
    );
}

void test_globals_stdlib_bitset_pfr(TestSuite& ts) {
    TestBlock t("Stdlib Global Bitset Struct PFR", &ts);
    dbgprintf("{}\n", StdBitsetTest{});
    t.check(
        "<unreg>StdBitsetTest { nilBs: bitset<0>{}, bs1: 0b0, bs5: 0b00000, "
        "bs8: 0b00000000, bs25: 0b0000000000000000000000000, bs32: "
        "0b00000000000000000000000000000000, bs33: "
        "0b000000000000000000000000000000000, bs64: "
        "0b0000000000000000000000000000000000000000000000000000000000000000 }\n"
    );
}

void test_globals_stdlib_byte_pfr(TestSuite& ts) {
    TestBlock t("Stdlib Global Byte Struct PFR", &ts);
    dbgprintf("{}\n", StdByteTest{});
    t.check("<unreg>StdByteTest { empty: 0, b1: 0, b2: 10 }\n");
}

int main() {
    TestSuite ts("Auto PFR Simple");
    test_globals_primitive_pfr(ts);
    test_globals_stdlib_vector_pfr(ts);
    test_globals_stdlib_optional_pfr(ts);
    test_globals_stdlib_variant_pfr(ts);
    test_globals_stdlib_bitset_pfr(ts);
    test_globals_stdlib_byte_pfr(ts);
    return ts.status();
}
