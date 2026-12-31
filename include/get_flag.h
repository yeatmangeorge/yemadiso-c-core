#include <stdio.h>

#ifndef GET_FLAG_H_
#include "ymds_str.h"

YMDS_Str get_flag(const YMDS_Str str, const YMDS_Str flag);

#define GET_FLAG_H_
#ifdef GET_FLAG_IMPL

YMDS_Str get_flag(YMDS_Str str, YMDS_Str flag) {
  YMDS_Str_Predicate prefixed_with_flag =
    ymds_str_predicate(ymds_str_predicate_is_prefixed, &flag);
  return ymds_str_remove_leading_whitespace(
            ymds_str_trim(
                ymds_str_trim_until(str, prefixed_with_flag)
            ,flag.len, 0));
}

#endif // GET_FLAG_IMPL
#endif // GET_FLAG_H_