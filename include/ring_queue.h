#pragma once

#include "types.h"

typedef struct {
    u8   *data;
    usize item_size;
    usize max_capacity;
    usize head;
    usize tail;
    usize count;
} RingQueue;

err ring_queue_init(RingQueue *self,
                    void      *data,
                    usize      max_capacity,
                    usize      item_size);
err ring_queue_push(RingQueue *self, const void *item);
err ring_queue_pop(RingQueue *self, void *destination);
