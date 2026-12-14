#include "platform_detect_macro.h"
#if defined(TARGET_ARCH_IA32)

#include "dobby/dobby_internal.h"

#include "core/assembler/assembler-ia32.h"

#include "TrampolineBridge/ClosureTrampolineBridge/common_bridge_handler.h"

using namespace zz;
using namespace zz::x86;

static asm_func_t closure_bridge = NULL;

asm_func_t get_closure_bridge_addr() {
  if (closure_bridge)
    return closure_bridge;

#if ENABLE_CLOSURE_BRIDGE_TEMPLATE

  extern void closure_bridge_tempate();
  closure_bridge = closure_bridge_template;

#else

#define _ turbo_assembler_.
#define __ turbo_assembler_.code_buffer()->

  auto pushfd = (uint8_t *)"\x9c";
  auto popfd = (uint8_t *)"\x9d";

  TurboAssembler turbo_assembler_(0);

  _ sub(esp, Immediate(8 * 4, 32));
  _ mov(Address(esp, 4 * 0), eax);
  _ mov(Address(esp, 4 * 1), ebx);
  _ mov(Address(esp, 4 * 2), ecx);
  _ mov(Address(esp, 4 * 3), edx);
  _ mov(Address(esp, 4 * 4), ebp);
  _ mov(Address(esp, 4 * 5), esp);
  _ mov(Address(esp, 4 * 6), edi);
  _ mov(Address(esp, 4 * 7), esi);

  __ EmitBuffer(pushfd, 1);
  _ pop(eax);
  {
    _ sub(esp, Immediate(2 * 4, 32));
    _ mov(Address(esp, 4), eax);
  }

  _ mov(eax, esp);
  _ add(eax, Immediate(8 * 4 + 2 * 4 + 4, 32));
  {
    _ sub(esp, Immediate(2 * 4, 32));
    _ mov(Address(esp, 4), eax);
  }


  _ sub(esp, Immediate(2 * 4, 32));
  _ mov(eax, Address(esp, 8 * 4 + 2 * 4 + 2 * 4 + 2 * 4));
  _ mov(Address(esp, 4), eax);
  _ mov(eax, esp);
  _ add(eax, Immediate(2 * 4, 32));
  _ mov(Address(esp, 0), eax);

  _ CallFunction(ExternalReference((void *)common_closure_bridge_handler));


  _ add(esp, Immediate(2 * 4, 32));

  _ add(esp, Immediate(2 * 4, 32));

  _ add(esp, Immediate(4, 32));
  __ EmitBuffer(popfd, 1);

  _ pop(eax);
  _ pop(ebx);
  _ pop(ecx);
  _ pop(edx);
  _ pop(ebp);
  _ add(esp, Immediate(4, 32));
  _ pop(edi);
  _ pop(esi);

  _ ret();

  _ relocDataLabels();

  auto code = AssemblyCodeBuilder::FinalizeFromTurboAssembler(&turbo_assembler_);
  closure_bridge = (asm_func_t)code->addr;

  DEBUG_LOG("[closure bridge]  closure bridge at %p", closure_bridge);
#endif
  return closure_bridge;
}

#endif