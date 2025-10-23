#ifndef MY_ASSERT_H
#define MY_ASSERT_H

#include <stdio.h>
#include <stdlib.h>

#ifdef NDEBUG
  #define my_assert(expr) ((void)0)
#else
  #define my_assert(expr)                                                     \
    ((expr) ? (void)0 :                                                       \
      (fprintf(stderr,                                                       \
        "Assertion failed: (%s), function %s, file %s, line %d\n",           \
        #expr, __func__, __FILE__, __LINE__),                                 \
       abort(),                                                               \
       (void)0))
#endif

#endif
