#include "dobby/dobby_internal.h"

#include "TrampolineBridge/ClosureTrampolineBridge/ClosureTrampoline.h"

#include "intercept_routing_handler.h"

#include "function-wrapper.h"

void FunctionWrapperRouting::DispatchRouting() {
  Prepare();
  BuildPreCallRouting();
  BuildPostCallRouting();
}

void FunctionWrapperRouting::BuildPreCallRouting() {
  ClosureTrampolineEntry *cte = ClosureTrampoline::CreateClosureTrampoline(entry_, (void *)prologue_routing_dispatch);
  this->prologue_dispatch_bridge = cte->address;

  DEBUG_LOG("Create pre call closure trampoline to 'prologue_routing_dispatch' at %p", cte->address);
}

void FunctionWrapperRouting::BuildPostCallRouting() {
  ClosureTrampolineEntry *closure_trampoline_entry;
  closure_trampoline_entry = ClosureTrampoline::CreateClosureTrampoline(entry_, (void *)epilogue_routing_dispatch);
  DEBUG_LOG("Create post call closure trampoline to 'prologue_routing_dispatch' at %p",
            closure_trampoline_entry->address);

  this->SetTrampolineTarget(closure_trampoline_entry->address);
  this->epilogue_dispatch_bridge = closure_trampoline_entry->address;

  GenerateTrampolineBuffer(entry_->target_address, GetTrampolineTarget());
}