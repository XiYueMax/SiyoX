
#include "dobby/dobby_internal.h"

#include "logging/logging.h"

#include "intercept_routing_handler.h"

#include "function-wrapper.h"
#include "intercept_routing_handler.h"

#include "MultiThreadSupport/ThreadSupport.h"

#include "TrampolineBridge/ClosureTrampolineBridge/common_bridge_handler.h"

void pre_call_forward_handler(DobbyRegisterContext *ctx, InterceptEntry *entry) {
  FunctionWrapperRouting *routing = (FunctionWrapperRouting *)entry->routing;

  StackFrame *stackframe = new StackFrame();
  ThreadSupport::PushStackFrame(stackframe);

  if (routing->pre_call) {
    PreCallTy pre_call;
    InterceptEntry entry;
    entry.hook_id = entry->id;
    entry.target_address = entry->target_address;
    pre_call = routing->pre_call;
    (*pre_call)(ctx, (const InterceptEntry *)&entry);
  }

  stackframe->orig_ret = get_func_ret_address(ctx);

  set_routing_bridge_next_hop(ctx, entry->relocated_origin_function);

  set_func_ret_address(ctx, entry->epilogue_dispatch_bridge);
}

void post_call_forward_handler(DobbyRegisterContext *ctx, InterceptEntry *entry) {
  FunctionWrapperRouting *routing = (FunctionWrapperRouting *)entry->routing;

  StackFrame *stackframe = ThreadSupport::PopStackFrame();

  if (routing->post_call) {
    PostCallTy post_call;
    InterceptEntry entry;
    entry.hook_id = entry->id;
    entry.target_address = entry->target_address;
    post_call = routing->post_call;

    (*post_call)(ctx, (const InterceptEntry *)&entry);
  }

  set_routing_bridge_next_hop(ctx, stackframe->orig_ret);
}

void prologue_routing_dispatch(DobbyRegisterContext *ctx, ClosureTrampolineEntry *closure_trampoline_entry) {
  DEBUG_LOG("Catch prologue dispatch");
  InterceptEntry *entry = static_cast<InterceptEntry *>(closure_trampoline_entry->carry_data);
  pre_call_forward_handler(ctx, entry);
  return;
}

void epilogue_routing_dispatch(DobbyRegisterContext *ctx, ClosureTrampolineEntry *closure_trampoline_entry) {
  DEBUG_LOG("Catch epilogue dispatch");
  InterceptEntry *entry = static_cast<InterceptEntry *>(closure_trampoline_entry->carry_data);
  post_call_forward_handler(ctx, entry);
  return;
}