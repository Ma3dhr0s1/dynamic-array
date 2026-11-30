#pragma once

#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include <stdio.h>

typedef struct header {
    size_t size;
    size_t capacity;
} Header;


// Assume no funny alignment business

#define array_header(array) ((Header*)(array) - 1)
#define array_len(array) ((array) ? array_header(array)->size : 0)
#define array_free(array) do { \
    if (array) { \
        free(array_header(array)); \
    } \
    (array) = NULL; \
} while (0)

#define array_push(array, item) do { \
    if (!array) { \
        Header *h = calloc(sizeof(Header) + 2 * sizeof(*(array)), 1); \
        if (!h) { \
            fprintf(stderr, "failed to allocate in %s on %d.", __FILE__, __LINE__); \
            exit(EXIT_FAILURE); \
        } \
        h->capacity = 2; \
        (array) = (void*)(h + 1); \
    } \
    Header *h = array_header(array); \
    size_t max_capacity = (SIZE_MAX - sizeof(Header)) / sizeof(*(array)); \
    if (h->size >= h->capacity) { \
        if (h->capacity > max_capacity / 2) { \
            fprintf(stderr, "capacity too big for realloc in %s on %d.", __FILE__, __LINE__); \
            exit(EXIT_FAILURE); \
        } \
        size_t new_capacity = h->capacity *= 2; \
        Header *new_h = reallocarray(h, sizeof(Header) + h->capacity * sizeof(*(array)), 1); \
        if (!new_h) { \
            fprintf(stderr, "failed to reallocate in %s on %d.", __FILE__, __LINE__); \
            exit(EXIT_FAILURE); \
        } \
        h = new_h; \
        h->capacity = new_capacity; \
        (array) = (void*)(h + 1); \
    } \
    (array)[h->size++] = (item); \
} while(0)

// Must only be called when there is an item in the array
#define array_pop(array) ((array)[--(array_header(array)->size)])