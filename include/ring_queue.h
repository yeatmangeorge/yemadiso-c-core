#pragma once

#include "types.h"

typedef struct {
    u8 *data;
    usize item_size;
    usize max_capacity;
    usize head;
    usize tail;
    usize count;
} RingQueue;

err ring_queue_init(Queue *self, void *data, usize max_capacity, usize item_size);
err ring_queue_push(Queue *self, const void *item);
err ring_queue_pop(Queue *self, void *destination);
