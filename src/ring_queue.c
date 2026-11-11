#include "ring_queue.h"
#include <string.h>

err ring_queue_init(RingQueue *self,
                    void      *data,
                    usize      max_capacity,
                    usize      item_size) {
    if (!self) return ERR;

    self->data         = data;
    self->item_size    = item_size;
    self->count        = 0;
    self->max_capacity = max_capacity;

    return OK;
}

err ring_queue_push(RingQueue *self, const void *item) {
    if (!self || !item) return ERR;
    if (self->count >= self->max_capacity) return ERR;

    usize offset = self->tail * self->item_size;

    memcpy(self->data + offset, item, self->item_size);

    self->tail = (self->tail + 1) % self->max_capacity;
    self->count++;

    return OK;
}
err ring_queue_pop(RingQueue *self, void *item) {
    if (!self || !item) return ERR;
    if (self->count == 0) return ERR;

    usize offset = self->head * self->item_size;

    memcpy(item, self->data + offset, self->item_size);

    self->head = (self->head + 1) % self->max_capacity;
    self->count--;

    return OK;
}
