/* Safe ring buffer implementation */

#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t *buf;
    size_t capacity;
    size_t write_idx;
    size_t read_idx;
    size_t count;
} rbuff_t;

// definition macro for creating a ring buffer
#define DEFINE_RBUFF(name, cap)                \
        static uint8_t name##_storage[(cap)];  \
        static rbuff_t name = {                \
            .buf = name##_storage,             \
            .capacity = (cap),                 \
        }                                      \

// write to buffer, returns false if unsuccessful
bool rbuff_write(rbuff_t* rbuff, uint8_t n);

// read from buffer, put value in out, returns false if unsuccessful
bool rbuff_read(rbuff_t* rbuff, uint8_t* out);

// number of elements inside the ring buffer 
size_t rbuff_count(rbuff_t* rbuff);
