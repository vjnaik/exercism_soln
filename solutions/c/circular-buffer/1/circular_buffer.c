#include "circular_buffer.h"

#include <stdio.h>

// New Buffer
circular_buffer_t *new_circular_buffer(size_t capacity) {
    if (capacity == 0) {
        return NULL;
    }

    circular_buffer_t *new_buf = calloc(1, sizeof *new_buf);
    if (new_buf == NULL) {
        return NULL;
    }

    new_buf->buffer = calloc(capacity, sizeof *new_buf->buffer);
    if (new_buf->buffer == NULL) {
        free(new_buf);
        return NULL;
    }

    new_buf->head = 0;
    new_buf->tail = 0;
    new_buf->count = 0;
    new_buf->capacity = capacity;

    return new_buf;
}

// Read from Buffer
int16_t read(circular_buffer_t *buffer, buffer_value_t *value) {
    if (buffer == NULL || value == NULL) {  // Invalid if buffer and value not assigned
        errno = EINVAL;
        return EXIT_FAILURE;
    }

    if (buffer->count == 0) {  // No Data in Empty buffer
        errno = ENODATA;
        return EXIT_FAILURE;
    }

    *value = buffer->buffer[buffer->head];
    buffer->head = (buffer->head + 1) % buffer->capacity;
    buffer->count -= 1;

    return EXIT_SUCCESS;
}

// Write to Buffer
int16_t write(circular_buffer_t *buffer, buffer_value_t value) {
    // If buffer is not init or if buffer->buffer or capacity is not correct
    if (buffer == NULL || buffer->buffer == NULL || buffer->capacity == 0) {
        errno = EINVAL;
        return EXIT_FAILURE;
    }
    
    if (buffer->count == buffer->capacity){  // Full Buffer can't be written to
        errno = ENOBUFS;
        return EXIT_FAILURE;
    }
    
    buffer->buffer[buffer->tail] = value;
    buffer->tail = (buffer->tail + 1) % buffer->capacity;
    buffer->count += 1;
    
    return EXIT_SUCCESS;
}

// Overwrite buffer
int16_t overwrite(circular_buffer_t *buffer, buffer_value_t value) {
    // If not reached capacity, do write instead
    if (buffer->count < buffer->capacity) { return write(buffer, value);}
    
    buffer->buffer[buffer->head] = value; // Oldest value overwritten
    
    // move both head and tail forward, after overwrite
    buffer->head = (buffer->head + 1) % buffer->capacity;
    buffer->tail = (buffer->tail + 1) % buffer->capacity;
    
    return EXIT_SUCCESS;
}

// Clear Buffer
void clear_buffer(circular_buffer_t *buffer) {
    // reduce count to zero, then buffer can be filled
    buffer->count = 0;
}

// Destroy Buffer
void delete_buffer(circular_buffer_t *buffer) {
    // free both buffer->buffer and buffer pointers
    free(buffer->buffer);
    free(buffer);
}