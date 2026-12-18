#pragma once

#include <stdio.h>
#include <stdlib.h>

#define PANIC(...) \
    do { \
        fprintf(stderr, "PANIC @ %s:%d\nMsg: ", __FILE__, __LINE__); \
        fprintf(stderr, __VA_ARGS__); \
        fprintf(stderr, "\n\n"); \
        abort(); \
    } while (0)