#include "MultiThreadSupport/ThreadSupport.h"

using namespace zz;

OSThread::LocalStorageKey ThreadSupport::thread_callstack_key_ = 0;

CallStack *ThreadSupport::CurrentThreadCallStack() {

  if (!thread_callstack_key_) {
    thread_callstack_key_ = OSThread::CreateThreadLocalKey();
  }

  if (OSThread::HasThreadLocal(thread_callstack_key_)) {
    return static_cast<CallStack *>(OSThread::GetThreadLocal(thread_callstack_key_));
  } else {
    CallStack *callstack = new CallStack();
    OSThread::SetThreadLocal(thread_callstack_key_, callstack);
    return callstack;
  }
}
