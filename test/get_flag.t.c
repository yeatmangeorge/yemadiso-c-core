#include "get_flag.h"
#include "ymds_str.h"
#include "panic.h"

void get_flag_run_tests(){
    if(!ymds_str_eq(
        YMDS_STR("hello"),
        get_flag(YMDS_STR("ABC -D      hello   "), YMDS_STR("-D"))
    )) PANIC("");
    if(!ymds_str_eq(
        YMDS_STR("hello bub"),
        get_flag(YMDS_STR("ABC -D    hello bub   -I abc"), YMDS_STR("-D"))
    )) PANIC("");
}