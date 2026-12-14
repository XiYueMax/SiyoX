
#ifndef TINYSTL_NEW_H
#define TINYSTL_NEW_H

#include <TINYSTL/stddef.h>

namespace tinystl {

struct placeholder {};
}

inline void *operator new(size_t, tinystl::placeholder, void *ptr) {
  return ptr;
}

inline void operator delete(void *, tinystl::placeholder, void *) throw() {
}

#endif
