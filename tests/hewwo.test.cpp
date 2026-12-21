#include "./testsuite.hpp"

int main() {
    TestBlock t("Hewwo World");

    dbgprintf("Hewwo World!\n");
    t.check("Hewwo World!\n");

    return t.status();
}
