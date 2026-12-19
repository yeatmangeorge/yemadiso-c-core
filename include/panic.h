#pragma once

/* You can override this to change the exit behaviour. For example, you 
   could exit with a different code, or use a longjmp to goto a cleanup 
   function. */
#ifndef ON_PANIC
#define ON_PANIC abort()
#endif //ON_PANIC

#ifndef ON_PANIC_LOG
#define ON_PANIC_LOG(...)\
    do { fprintf(stderr, __VA_ARGS__); } while (0)
#endif//ON_PANIC_LOG

#include <stdio.h>
#include <stdlib.h>

#define PANIC(...) \
    do { \
        ON_PANIC_LOG("PANIC @ %s:%d", __FILE__, __LINE__); \
        ON_PANIC_LOG("Msg: ", __VA_ARGS__); \
        ON_PANIC; \
    } while (0)