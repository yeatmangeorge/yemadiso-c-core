#ifndef YMDS_ARENA_H_
#define YMDS_ARENA_H_

#include "mem/ymds_allocator.h"
#include "types.h"

typedef struct {
    void          *buffer;
    usize          capacity;
    usize          offset;
    YMDS_Allocator allocator;
} YMDS_Arena;

Err ymds_arena_init(YMDS_Arena          *self,
                    const usize          capacity,
                    const YMDS_Allocator allocator);

Err ymds_arena_alloc(YMDS_Arena *self,
                     const usize size,
                     const usize alignment,
                     void      **out);

Err ymds_arena_reset(YMDS_Arena *self);
Err ymds_arena_free(YMDS_Arena *self);

#endif

#ifdef YMDS_ARENA_IMPL

Err ymds_arena_init(YMDS_Arena          *self,
                    const usize          capacity,
                    const YMDS_Allocator allocator) {
    if (self == NULL || capacity == 0 || allocator.alloc == NULL ||
        allocator.free == NULL)
        return ERR;

    self->buffer    = NULL;
    self->offset    = 0;
    self->capacity  = capacity;
    self->allocator = allocator;

    if (ymds_allocator_alloc(self->allocator, &self->buffer, capacity) != OK) {
        self->capacity = 0;
        return ERR;
    }

    return OK;
}

static usize ymds_padding_to_alignment(const void *ptr, usize alignment) {
    uiptr address = (uiptr)ptr;
    return (alignment - (address % alignment)) % alignment;
}

Err ymds_arena_alloc(YMDS_Arena *self,
                     const usize size,
                     const usize alignment,
                     void      **out) {
    if (self == NULL || out == NULL || self->buffer == NULL || alignment == 0 ||
        self->offset > self->capacity)
        return ERR;

    u8   *current = (u8 *)self->buffer + self->offset;
    usize padding = ymds_padding_to_alignment(current, alignment);

    if (padding > self->capacity - self->offset) return ERR;

    usize new_offset = self->offset + padding;

    if (size > self->capacity - new_offset) return ERR;

    *out         = (u8 *)self->buffer + new_offset;
    self->offset = new_offset + size;

    return OK;
}

Err ymds_arena_reset(YMDS_Arena *self) {
    if (self == NULL || self->buffer == NULL) return ERR;

    self->offset = 0;
    return OK;
}

Err ymds_arena_free(YMDS_Arena *self) {
    if (self == NULL || self->buffer == NULL) return ERR;

    if (ymds_allocator_free(self->allocator, self->buffer) != OK) return ERR;

    self->offset   = 0;
    self->capacity = 0;
    self->buffer   = NULL;

    return OK;
}

#endif