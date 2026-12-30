#define YMDS_STR_IMPL
#include "ymds_str.h"
#include "types.h"
#include <stdio.h>
#include "panic.h"

void test_eq() {
    YMDS_Str astr, bstr, cstr, dstr;
    if (ymds_str_from_c_str(&astr, "Hello, my name is George") != OK)
        PANIC("");
    if (ymds_str_from_c_str(&bstr, "Hello, my name is George") != OK)
        PANIC("");
    if (ymds_str_from_c_str(&cstr, "oh no") != OK) PANIC("");
    if (ymds_str_from_c_str(&dstr, "Hello, my name is Goerge") != OK)
        PANIC("");

    if (!ymds_str_eq(astr, bstr)) PANIC("");
    if (ymds_str_eq(astr, cstr)) PANIC("");
    if (ymds_str_eq(bstr, dstr)) PANIC("");
}

void test_prefix() {
    YMDS_Str astr, bstr, prefix;
    if (ymds_str_from_c_str(&astr, "Hello, World!") != OK) PANIC("");
    if (ymds_str_from_c_str(&bstr, "ello, World!") != OK) PANIC("");
    if (ymds_str_from_c_str(&prefix, "Hel") != OK) PANIC("");

    if (!ymds_str_is_prefixed(astr, prefix)) PANIC("");
    if (ymds_str_is_prefixed(bstr, prefix)) PANIC("");
}

void test_trim() {
    YMDS_Str actual1 = YMDS_STR("Hello, World!"); 
    ymds_str_trim(&actual1, 100, 22382398);
    if (!ymds_str_eq(YMDS_STR(""), actual1)) PANIC("");

    YMDS_Str actual2 = YMDS_STR("Hello, World!"); 
    ymds_str_trim(&actual2, 1, 3);
    if (!ymds_str_eq(YMDS_STR("ello, Wor"), actual2)) PANIC("");

    YMDS_Str actual3 = YMDS_STR("Hello, World!"); 
    ymds_str_trim(&actual2, 0, 0);
    if (!ymds_str_eq(YMDS_STR("Hello, World!"), actual3)) PANIC("");
}

void test_split() {
    YMDS_Str base, delim;
    YMDS_Str actual[3], exp[3];

    if (ymds_str_from_c_str(&base, ",-,Hello,-,world,, test,-,") != OK)
        PANIC("");
    if (ymds_str_from_c_str(&delim, ",-,") != OK) PANIC("");

    if (ymds_str_from_c_str(&exp[0], "Hello") != OK) PANIC("");
    if (ymds_str_from_c_str(&exp[1], "world,, test") != OK) PANIC("");

    if (ymds_str_split_by_delim(base, delim, actual, 3) != OK) PANIC("");

    if (!ymds_str_eq(actual[0], exp[0])) PANIC("");
    if (!ymds_str_eq(actual[1], exp[1])) PANIC("");
}

void ymds_str_run_tests(){
    test_eq();
    test_prefix();
    test_trim();
    test_split();
}

int main() {
    ymds_str_run_tests();
}