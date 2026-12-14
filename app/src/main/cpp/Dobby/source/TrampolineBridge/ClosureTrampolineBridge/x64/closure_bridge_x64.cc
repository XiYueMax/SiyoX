#include "platform_detect_macro.h"
#if defined(TARGET_ARCH_X64)

#include "dobby/dobby_internal.h"

#include "core/assembler/assembler-x64.h"

#include "TrampolineBridge/ClosureTrampolineBridge/common_bridge_handler.h"

using namespace zz;
using namespace zz::x64;

extern "C" void closure_bridge_asm();

void closure_bridge_init() {
  __FUNC_CALL_TRACE__();

#if !defined(BUILD_WITH_TRAMPOLINE_ASSEMBLER) || defined(BUILD_WITH_TRAMPOLINE_ASM)
  closure_bridge_addr = (asm_func_t)closure_bridge_asm;
#else
  uint8_t *pushfq = (uint8_t *)"\x9c";
  uint8_t *popfq = (uint8_t *)"\x9d";

  TurboAssembler turbo_assembler_;
#define _ turbo_assembler_.
#define __ turbo_assembler_.code_buffer()->

  __ EmitBuffer(pushfq, 1);

  _ sub(rsp, Immediate(8, 32));

  _ sub(rsp, Immediate(16 * 8, 32));
  _ mov(Address(rsp, 8 * 0), rax);
  _ mov(Address(rsp, 8 * 1), rbx);
  _ mov(Address(rsp, 8 * 2), rcx);
  _ mov(Address(rsp, 8 * 3), rdx);
  _ mov(Address(rsp, 8 * 4), rbp);
  _ mov(Address(rsp, 8 * 5), rsp);
  _ mov(Address(rsp, 8 * 6), rdi);
  _ mov(Address(rsp, 8 * 7), rsi);
  _ mov(Address(rsp, 8 * 8), r8);
  _ mov(Address(rsp, 8 * 9), r9);
  _ mov(Address(rsp, 8 * 10), r10);
  _ mov(Address(rsp, 8 * 11), r11);
  _ mov(Address(rsp, 8 * 12), r12);
  _ mov(Address(rsp, 8 * 13), r13);
  _ mov(Address(rsp, 8 * 14), r14);
  _ mov(Address(rsp, 8 * 15), r15);

  _ mov(rax, rsp);
  _ add(rax, Immediate(8 + 8 + 8 + 16 * 8, 32));
  _ sub(rsp, Immediate(2 * 8, 32));
  _ mov(Address(rsp, 8), rax);


  _ mov(rdi, rsp);
  _ mov(rsi, Address(rsp, 8 + 8 + 16 * 8 + 2 * 8));

  {
    __ EmitBuffer((uint8_t *)"\x48\x89\xE0", 3);
    __ EmitBuffer((uint8_t *)"\x48\x83\xE0\x0F", 4);
    __ EmitBuffer((uint8_t *)"\x48\x83\xF8\x00", 4);
    __ EmitBuffer((uint8_t *)"\x75\x15", 2);
  }

  _ CallFunction(ExternalReference((void *)common_closure_bridge_handler));

  __ EmitBuffer((uint8_t *)"\xE9\x12\x00\x00\x00", 5);

  __ EmitBuffer((uint8_t *)"\x50", 1);
  _ CallFunction(ExternalReference((void *)common_closure_bridge_handler));
  __ EmitBuffer((uint8_t *)"\x58", 1);


  _ add(rsp, Immediate(2 * 8, 32));

  _ pop(rax);
  _ pop(rbx);
  _ pop(rcx);
  _ pop(rdx);
  _ pop(rbp);
  _ add(rsp, Immediate(8, 32));
  _ pop(rdi);
  _ pop(rsi);
  _ pop(r8);
  _ pop(r9);
  _ pop(r10);
  _ pop(r11);
  _ pop(r12);
  _ pop(r13);
  _ pop(r14);
  _ pop(r15);

  _ add(rsp, Immediate(8, 32));
  __ EmitBuffer(popfq, 1);

  _ ret();

  auto closure_bridge = AssemblerCodeBuilder::FinalizeFromTurboAssembler(&turbo_assembler_);
  closure_bridge_addr = (void *)closure_bridge.addr();
  DEBUG_LOG("[closure bridge] closure bridge at %p", closure_bridge_addr);
#endif
}

#endif
