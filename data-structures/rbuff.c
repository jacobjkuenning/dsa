#include "rbuff.h"

bool rbuff_write(rbuff_t* rbuff, uint8_t n){
    if (rbuff->capacity == rbuff->count){
        return false;
    }
    rbuff->buf[rbuff->write_idx] = n;
    rbuff->write_idx++;
    if (rbuff->write_idx == rbuff->capacity){
        rbuff->write_idx = 0;
    }
    rbuff->count++;
    return true;
}

bool rbuff_read(rbuff_t* rbuff, uint8_t* out){
    if (rbuff->count == 0){
        return false;
    }
    *out = rbuff->buf[rbuff->read_idx];
    rbuff->read_idx++;
    if (rbuff->read_idx == rbuff->capacity){
        rbuff->read_idx = 0;
    }
    rbuff->count--;
    return true;
}
    
size_t rbuff_count(rbuff_t* rbuff){
    return rbuff->count;
}
