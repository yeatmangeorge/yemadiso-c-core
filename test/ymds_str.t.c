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

void test_suffix() {
    if(ymds_str_is_suffixed(YMDS_STR("abc"), YMDS_STR("1"))) PANIC("");
    if(!ymds_str_is_suffixed(YMDS_STR("abc"), YMDS_STR("c"))) PANIC("");
}

void test_trim() {
    if (!ymds_str_eq(YMDS_STR(""), 
        ymds_str_trim(YMDS_STR("Hello, World!"), 100, 22382398))) PANIC("");
    if (!ymds_str_eq(YMDS_STR("ello, Wor"), 
        ymds_str_trim(YMDS_STR("Hello, World!"), 1, 3))) PANIC("");

    if (!ymds_str_eq(YMDS_STR("Hello, World!"), 
        ymds_str_trim(YMDS_STR("Hello, World!"), 0, 0))) PANIC("");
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

void test_trim_until(){
    if(!ymds_str_eq(
        YMDS_STR("-d abc"),
        ymds_str_trim_until(
            YMDS_STR("123 -d abc"),
            ymds_str_predicate(ymds_str_predicate_is_prefixed, &YMDS_STR("-d"))
        )
    )) PANIC("");
}

void test_whitespace(){
    if(ymds_str_is_whitespace(YMDS_STR(" sdf abc"))) PANIC("");
    if(!ymds_str_is_whitespace(YMDS_STR(""))) PANIC("");
    if(!ymds_str_is_whitespace(YMDS_STR("   \t "))) PANIC("");
    if(!ymds_str_eq(
        YMDS_STR("A BC  "),
        ymds_str_remove_leading_whitespace(YMDS_STR("  A BC  ")))
    ) PANIC("");
    if(!ymds_str_eq(
        YMDS_STR("A BC  "),
        ymds_str_remove_leading_whitespace(YMDS_STR("A BC  ")))
    ) PANIC("");
    if(!ymds_str_eq(
        YMDS_STR("  A BC"),
        ymds_str_remove_trailing_whitespace(YMDS_STR("  A BC  ")))
    ) PANIC("");
    if(!ymds_str_eq(
        YMDS_STR("A BC"),
        ymds_str_remove_trailing_whitespace(YMDS_STR("A BC  ")))
    ) PANIC("");
}

void ymds_str_run_tests(){
    test_eq();
    test_prefix();
    test_suffix();
    test_trim();
    test_split();
    test_trim_until();
    test_whitespace();
}
