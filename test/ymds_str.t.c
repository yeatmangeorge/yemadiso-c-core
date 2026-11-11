#define YMDS_STR_IMPL
#include "ymds_str.h"
#include "types.h"

Err test_eq() {
    YMDS_Str astr;
    if (ymds_str_from_c_str(&astr, "Hello, my name is George") != OK)
        return ERR;

    YMDS_Str bstr;
    if (ymds_str_from_c_str(&bstr, "Hello, my name is George") != OK)
        return ERR;

    if (!ymds_str_eq(astr, bstr)) return ERR;

    YMDS_Str cstr;
    if (ymds_str_from_c_str(&cstr, "oh no") != OK) return ERR;

    if (ymds_str_eq(astr, cstr)) return ERR;

    YMDS_Str dstr;
    if (ymds_str_from_c_str(&dstr, "Hello, my name is Goerge") != OK)
        return ERR;

    if (ymds_str_eq(bstr, dstr)) return ERR;

    return OK;
}

Err test_prefix() {
    YMDS_Str astr;
    if (ymds_str_from_c_str(&astr, "Hello, World!") != OK) return ERR;
    YMDS_Str bstr;
    if (ymds_str_from_c_str(&bstr, "ello, World!") != OK) return ERR;
    YMDS_Str prefix;
    if (ymds_str_from_c_str(&prefix, "Hel") != OK) return ERR;

    if (!ymds_str_is_prefixed(astr, prefix)) return ERR;
    if (ymds_str_is_prefixed(bstr, prefix)) return ERR;

    return OK;
}

int main() {
    if (test_eq() != OK) return ERR;
    if (test_prefix() != OK) return ERR;
    return OK;
}