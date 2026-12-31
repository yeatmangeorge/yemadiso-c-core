#ifndef YMDS_STR_H_
#define YMDS_STR_H_

#include "stdbool.h"
#include "types.h"

typedef struct {
    u32         len;
    const char *data;
} YMDS_Str;

typedef enum { YMDS_STR_DELIM_OPT_EXCLUDE, YMDS_STR_DELIM_OPT_INCLUDE} YMDS_Str_DelimOpt;

Err   ymds_str_from_c_str(YMDS_Str *self, const char *c_str);
Err   ymds_str_to_c_str(const YMDS_Str self, char *buf, u32 buf_cap);
_Bool ymds_str_eq(const YMDS_Str lhs, const YMDS_Str rhs);
_Bool ymds_str_is_prefixed(const YMDS_Str self, const YMDS_Str prefix);
YMDS_Str ymds_str_trim(const YMDS_Str self, const u32 start, const u32 end);
YMDS_Str ymds_str_trim_until(const YMDS_Str self, const YMDS_Str delim, const YMDS_Str_DelimOpt delim_opt);
YMDS_Str ymds_str_peek(const YMDS_Str self, const u32 lookahead);
Err   ymds_str_split_by_delim(const YMDS_Str self,
                              const YMDS_Str delim,
                              YMDS_Str      *buf,
                              const u32      max_segments);
void ymds_str_debug_print(const YMDS_Str self);

#define YMDS_STR(str) \
    ((YMDS_Str){.len = sizeof(str)-1, .data = str })


#ifdef YMDS_STR_IMPL

Err ymds_str_from_c_str(YMDS_Str *self, const char *c_str) {
    if (self == NULL || c_str == NULL) return ERR;

    u32 len = 0;
    while (c_str[len] != '\0') len++;
    *self = (YMDS_Str){.len = len, .data = c_str};

    return OK;
}

Err ymds_str_to_c_str(const YMDS_Str self, char *buf, u32 buf_cap) {
    if (buf == NULL || self.data == NULL) return ERR;
    if (buf_cap < self.len + 1) return ERR;

    for (u32 i = 0; i < self.len; i++) { buf[i] = self.data[i]; }
    buf[self.len] = '\0';

    return OK;
}

_Bool ymds_str_eq(const YMDS_Str lhs, const YMDS_Str rhs) {
    if (lhs.len != rhs.len) return false;

    for (u32 i = 0; i < lhs.len; i++)
        if (lhs.data[i] != rhs.data[i]) return false;

    return true;
}

_Bool ymds_str_is_prefixed(const YMDS_Str self, const YMDS_Str prefix) {
    if (self.len < prefix.len) return false;
    YMDS_Str actual_prefix = {.data = self.data, .len = prefix.len};
    return ymds_str_eq(prefix, actual_prefix);
}

YMDS_Str ymds_str_trim(const YMDS_Str self, const u32 start, const u32 end) {
    YMDS_Str result = YMDS_STR("");
    if (start + end >= self.len) return result;

    result.data = self.data + start;
    result.len = self.len - (start + end);
    return result;
}

Err ymds_str_split_by_delim(const YMDS_Str self,
                            const YMDS_Str delim,
                            YMDS_Str      *buf,
                            const u32      max_segments) {
    if (buf == NULL) return ERR;

    u32      buf_offset = 0, current_offset = 0, head_offset = 0;
    YMDS_Str head = self;

    while (head.len > 0)
        if (!ymds_str_is_prefixed(head, delim)) {
            head_offset++;
            head = ymds_str_trim(head, 1, 0);
        } else {
            if (head_offset > current_offset) {
                if (buf_offset >= max_segments) return ERR;

                buf[buf_offset++] =
                    (YMDS_Str){.len  = head_offset - current_offset,
                               .data = &self.data[current_offset]};
            }

            head_offset += delim.len;
            current_offset = head_offset;
            head = ymds_str_trim(head, delim.len, 0);
        }

    if (head_offset > current_offset) {
        if (buf_offset >= max_segments) return ERR;

        buf[buf_offset++] = (YMDS_Str){.len  = head_offset - current_offset,
                                       .data = &self.data[current_offset]};
    }

    return OK;
}

YMDS_Str ymds_str_peek(YMDS_Str self, const u32 lookahead){
    if(lookahead>=self.len){
        self.len = 0;
    }else{
        self.len -= lookahead;
        self.data += lookahead;
    }
    return self;
}


#ifndef YMDS_STR_DISABLE_DEBUG_PRINT
#include <stdio.h>
void ymds_str_debug_print(const YMDS_Str self) {
    if (self.data == NULL) return;
    printf("Len %4d - %.*s\n", (int)self.len,(int)self.len, self.data);
}
#else
void ymds_str_debug_print(const YMDS_Str self){}
#endif//YMDS_STR_DISABLE_DEBUG_PRINT

YMDS_Str ymds_str_trim_until(
    const YMDS_Str self, 
    const YMDS_Str delim, 
    const YMDS_Str_DelimOpt delim_opt){
        YMDS_Str result = self;

        for(int i = 0; i < result.len; i++){
            if(ymds_str_is_prefixed(result, delim)){
                switch(delim_opt){
                    case YMDS_STR_DELIM_OPT_INCLUDE: break;
                    case YMDS_STR_DELIM_OPT_EXCLUDE:{
                        result = ymds_str_trim(result, delim.len, 0);
                        break;
                    }                
                }
                return result;
            }
            result = ymds_str_trim(result, 1, 0);
        }

        return result; 
}

#endif // YMDS_STR_IMPL
#endif // YMDS_STR_H_