#pragma once

#include "types.h"

typedef struct YMDS_Allocator {
    void *ctx;
    Err (*alloc)(void       *ctx,
                 void      **out,
                 const usize size,
                 const usize alignment);
    // Note that this can be implemented as a no-op
    Err (*free)(void *ctx, void *ptr);
} YMDS_Allocator;

static inline Err ymds_allocator_alloc(YMDS_Allocator *self,
                                       void          **out,
                                       const usize     size,
                                       const usize     alignment) {
    return self->alloc(self->ctx, out, size);
}

static inline Err ymds_allocator_free(YMDS_Allocator *self, void *ptr) {
    return self->free(self->ctx, ptr);
}