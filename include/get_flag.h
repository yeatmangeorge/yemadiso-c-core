#include <stdio.h>

#ifndef GET_FLAG_H_
#include "ymds_str.h"

YMDS_Str get_flag(const YMDS_Str str, const YMDS_Str flag);

#define GET_FLAG_H_
#ifdef GET_FLAG_IMPL

YMDS_Str get_flag(YMDS_Str str, YMDS_Str flag) {
  YMDS_Str_Predicate prefixed_with_flag =
    ymds_str_predicate(ymds_str_predicate_is_prefixed, &flag);
  str = ymds_str_trim_until(str, prefixed_with_flag);
  str = ymds_str_trim(str, flag.len, 0);
  str = ymds_str_remove_leading_whitespace(str);
  
  YMDS_Str_Predicate is_prefixed_with_another_flag = 
    ymds_str_predicate(ymds_str_predicate_is_prefixed, &YMDS_STR("-"));
  YMDS_Str tail = ymds_str_trim_until(str, is_prefixed_with_another_flag);

  str = ymds_str_trim(str, 0, tail.len);
  return ymds_str_remove_trailing_whitespace(str);
}

#endif // GET_FLAG_IMPL
#endif // GET_FLAG_H_