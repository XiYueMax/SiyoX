
#ifndef V8_BASE_PLATFORM_SEMAPHORE_H_
#define V8_BASE_PLATFORM_SEMAPHORE_H_

#include "src/base/base-export.h"
#include "src/base/lazy-instance.h"
#if V8_OS_WIN
#include "src/base/win32-headers.h"
#endif

#if V8_OS_MACOSX
#include <dispatch/dispatch.h>
#elif V8_OS_POSIX
#include <semaphore.h>
#endif

namespace v8 {
namespace base {

class TimeDelta;


class V8_BASE_EXPORT Semaphore final {
public:
  explicit Semaphore(int count);
  ~Semaphore();

  void Signal();

  void Wait();

  bool WaitFor(const TimeDelta &rel_time) V8_WARN_UNUSED_RESULT;

#if V8_OS_MACOSX
  using NativeHandle = dispatch_semaphore_t;
#elif V8_OS_POSIX
  using NativeHandle = sem_t;
#elif V8_OS_WIN
  using NativeHandle = HANDLE;
#endif

  NativeHandle &native_handle() {
    return native_handle_;
  }
  const NativeHandle &native_handle() const {
    return native_handle_;
  }

private:
  NativeHandle native_handle_;

  DISALLOW_COPY_AND_ASSIGN(Semaphore);
};


template <int N> struct CreateSemaphoreTrait {
  static Semaphore *Create() {
    return new Semaphore(N);
  }
};

template <int N> struct LazySemaphore {
  using typename LazyDynamicInstance<Semaphore, CreateSemaphoreTrait<N>, ThreadSafeInitOnceTrait>::type;
};

#define LAZY_SEMAPHORE_INITIALIZER LAZY_DYNAMIC_INSTANCE_INITIALIZER

}
}

#endif
