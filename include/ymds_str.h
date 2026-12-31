#ifndef YMDS_STR_H_
#define YMDS_STR_H_

#include "stdbool.h"
#include "types.h"

typedef struct {
    u32         len;
    const char *data;
} YMDS_Str;

typedef struct {
    bool (*fn)(const YMDS_Str value, const void *ctx);
    void *ctx;
} YMDS_Str_Predicate;

Err   ymds_str_from_c_str(YMDS_Str *self, const char *c_str);
Err   ymds_str_to_c_str(const YMDS_Str self, char *buf, u32 buf_cap);
_Bool ymds_str_eq(const YMDS_Str lhs, const YMDS_Str rhs);
_Bool ymds_str_is_prefixed(const YMDS_Str self, const YMDS_Str prefix);
_Bool ymds_str_is_suffixed(const YMDS_Str self, const YMDS_Str suffix);
_Bool ymds_str_is_whitespace(YMDS_Str self);
YMDS_Str ymds_str_remove_leading_whitespace(const YMDS_Str self);
YMDS_Str ymds_str_remove_trailing_whitespace(const YMDS_Str self);
YMDS_Str ymds_str_trim(const YMDS_Str self, const u32 start, const u32 end);
YMDS_Str ymds_str_trim_until(const YMDS_Str self, const YMDS_Str_Predicate predicate);
YMDS_Str ymds_str_trim_to_len(const YMDS_Str self, const u32 len);
YMDS_Str ymds_str_peek(const YMDS_Str self, const u32 lookahead);
Err   ymds_str_split_by_delim(const YMDS_Str self,
                              const YMDS_Str delim,
                              YMDS_Str      *buf,
                              const u32      max_segments);
void ymds_str_debug_print(const YMDS_Str self);

static YMDS_Str_Predicate ymds_str_predicate(
    bool (*fn)(const YMDS_Str value, const void *ctx), void *ctx){
    //TODO: maybe panic?
    return (YMDS_Str_Predicate){ .fn = fn, .ctx = ctx };
}

static bool ymds_str_predicate_is_prefixed(const YMDS_Str self, const void *ctx){
    if(ctx == NULL) return false;
    return ymds_str_is_prefixed(self, *(YMDS_Str*)ctx);
}

static bool ymds_str_predicate_is_whitespace(const YMDS_Str self, const void *ctx){
    return ymds_str_is_whitespace(self);
}

static  bool ymds_str_predicate_not(const YMDS_Str value, const void *ctx) {
    if(ctx == NULL) return false;
    const YMDS_Str_Predicate *predicate = ctx;
    return !predicate->fn(value, predicate->ctx);
}

static bool ymds_str_predicate_first_is(const YMDS_Str self, const void *ctx){
    if(ctx == NULL) return false;
    const YMDS_Str_Predicate *predicate = ctx;
    return predicate->fn(ymds_str_trim_to_len(self, 1) ,predicate->ctx);
}

static bool ymds_str_predicate_last_is(const YMDS_Str self, const void *ctx){
    if(ctx==NULL || self.len == 0) return false;
    const YMDS_Str_Predicate *predicate = ctx;
    return predicate->fn(ymds_str_trim(self, self.len - 1 ,0), predicate->ctx);
}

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

_Bool ymds_str_is_suffixed(const YMDS_Str self, const YMDS_Str suffix) {
    if (self.len < suffix.len) return false;
    YMDS_Str actual_suffix = ymds_str_trim(self, self.len - suffix.len, 0);
    return ymds_str_eq(suffix, actual_suffix);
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

YMDS_Str ymds_str_trim_until( const YMDS_Str self, const YMDS_Str_Predicate predicate){
        YMDS_Str result = self;

        for(int i = 0; i < result.len; i++){
            if(predicate.fn(result, predicate.ctx)){
                return result;
            }
            result = ymds_str_trim(result, 1, 0);
        }

    return ymds_str_trim(result, 1, 0);
}

YMDS_Str ymds_str_trim_to_len(YMDS_Str self, const u32 len) {
    self.len = len;
    return self;
}

_Bool ymds_str_is_whitespace(YMDS_Str self){
    for(usize i = 0; i<self.len; i++){
        if(!ymds_str_is_prefixed(ymds_str_peek(self, i), YMDS_STR(" ")) && 
            !ymds_str_is_prefixed(ymds_str_peek(self, i), YMDS_STR("\t"))  
        ) return false;
    }
    return true;
}

YMDS_Str ymds_str_remove_leading_whitespace(YMDS_Str self){
    YMDS_Str_Predicate is_whitespace = ymds_str_predicate(ymds_str_predicate_is_whitespace, NULL);
    YMDS_Str_Predicate first_is_whitespace = ymds_str_predicate(ymds_str_predicate_first_is, &is_whitespace); 
    YMDS_Str_Predicate first_is_not_whitespace = ymds_str_predicate(ymds_str_predicate_not, &first_is_whitespace);
    return ymds_str_trim_until(self, first_is_not_whitespace);
}

YMDS_Str ymds_str_remove_trailing_whitespace(YMDS_Str self){
    YMDS_Str_Predicate is_whitespace = ymds_str_predicate(ymds_str_predicate_is_whitespace, NULL);
    YMDS_Str_Predicate last_is_whitespace = ymds_str_predicate(ymds_str_predicate_last_is, &is_whitespace);
    YMDS_Str_Predicate last_is_not_whitespace = ymds_str_predicate(ymds_str_predicate_not, &last_is_whitespace);
    for(int i = self.len; i > 0; i--){
        if (last_is_not_whitespace.fn(self, last_is_not_whitespace.ctx)){
            return self;
        }
        self = ymds_str_trim(self, 0, 1);
    }
    return self;
}

#endif // YMDS_STR_IMPL
#endif // YMDS_STR_H_