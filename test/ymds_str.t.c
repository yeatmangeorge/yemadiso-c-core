#define YMDS_STR_IMPL
#include "ymds_str.h"
#include "types.h"
#include <stdio.h>

Err test_eq() {
    YMDS_Str astr, bstr, cstr, dstr;
    if (ymds_str_from_c_str(&astr, "Hello, my name is George") != OK)
        return ERR;
    if (ymds_str_from_c_str(&bstr, "Hello, my name is George") != OK)
        return ERR;
    if (ymds_str_from_c_str(&cstr, "oh no") != OK) return ERR;
    if (ymds_str_from_c_str(&dstr, "Hello, my name is Goerge") != OK)
        return ERR;

    if (!ymds_str_eq(astr, bstr)) return ERR;
    if (ymds_str_eq(astr, cstr)) return ERR;
    if (ymds_str_eq(bstr, dstr)) return ERR;

    return OK;
}

Err test_prefix() {
    YMDS_Str astr, bstr, prefix;
    if (ymds_str_from_c_str(&astr, "Hello, World!") != OK) return ERR;
    if (ymds_str_from_c_str(&bstr, "ello, World!") != OK) return ERR;
    if (ymds_str_from_c_str(&prefix, "Hel") != OK) return ERR;

    if (!ymds_str_is_prefixed(astr, prefix)) return ERR;
    if (ymds_str_is_prefixed(bstr, prefix)) return ERR;

    return OK;
}

Err test_trim() {
    YMDS_Str base, exp1, exp2;
    if (ymds_str_from_c_str(&base, "Hello, world!") != OK) return ERR;
    YMDS_Str actual1 = base, actual2 = base;
    if (ymds_str_from_c_str(&exp1, "") != OK) return ERR;
    if (ymds_str_from_c_str(&exp2, "ello, wor") != OK) return ERR;

    ymds_str_trim(&actual1, 100, 22382398);
    if (!ymds_str_eq(exp1, actual1)) return ERR;

    ymds_str_trim(&actual2, 1, 3);
    if (!ymds_str_eq(exp2, actual2)) return ERR;

    return OK;
}

Err test_split() {
    YMDS_Str base, delim;
    YMDS_Str actual[3], exp[3];

    if (ymds_str_from_c_str(&base, ",-,Hello,-,world,, test,-,") != OK)
        return ERR;
    if (ymds_str_from_c_str(&delim, ",-,") != OK) return ERR;

    if (ymds_str_from_c_str(&exp[0], "Hello") != OK) return ERR;
    if (ymds_str_from_c_str(&exp[1], "world,, test") != OK) return ERR;

    if (ymds_str_split_by_delim(base, delim, actual, 3) != OK) return ERR;

    if (!ymds_str_eq(actual[0], exp[0])) return ERR;
    if (!ymds_str_eq(actual[1], exp[1])) return ERR;

    return OK;
}

int main() {
    if (test_eq() != OK) return ERR;
    if (test_prefix() != OK) return ERR;
    if (test_trim() != OK) return ERR;
    if (test_split() != OK) return ERR;
    return OK;
}