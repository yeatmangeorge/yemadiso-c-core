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

int main() {
    if (test_eq() != OK) return ERR;
    return OK;
}