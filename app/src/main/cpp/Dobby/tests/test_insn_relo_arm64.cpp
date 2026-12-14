

#include "InstructionRelocation/InstructionRelocation.h"

#include "UniconEmulator.h"

int main() {
  set_global_arch("arm64");

  check_insn_relo("\x00\xf0\xff\x17", 4, true, -1, nullptr);
  check_insn_relo("\x00\x10\x00\x14", 4, true, -1, nullptr);

  check_insn_relo("\x00\xf0\xff\x97", 4, true, -1, nullptr);
  check_insn_relo("\x00\x10\x00\x94", 4, true, -1, nullptr);

  check_insn_relo("\x00\x00\x80\xd2\x00\x00\xfe\xb4", 8, true, -1, nullptr);
  check_insn_relo("\x00\x00\x80\xd2\x00\x00\x02\xb4", 8, true, -1, nullptr);

  check_insn_relo("\x00\x00\xfe\x58", 4, true, -1, nullptr);
  check_insn_relo("\x00\x00\x02\x58", 4, true, -1, nullptr);

  check_insn_relo("\x00\x00\xfe\x10", 4, false, UC_ARM64_REG_X0, nullptr);
  check_insn_relo("\x00\x00\x02\x10", 4, false, UC_ARM64_REG_X0, nullptr);

  check_insn_relo("\xe0\xff\xff\x90", 4, false, UC_ARM64_REG_X0, nullptr);
  check_insn_relo("\x20\x00\x00\x90", 4, false, UC_ARM64_REG_X0, nullptr);

  check_insn_relo("\x00\x00\x80\xd2\x1f\x00\x00\xf1\x00\x00\xfe\x54", 12, true, -1, nullptr);
  check_insn_relo("\x00\x00\x80\xd2\x1f\x00\x00\xf1\x00\x00\x02\x54", 12, true, -1, nullptr);

  check_insn_relo("\x60\x01\x80\xd2\x00\x00\x16\x36", 8, true, -1, nullptr);

  check_insn_relo("\x60\x01\x80\xd2\x00\x00\x12\x36", 8, true, -1, nullptr);

  return 0;
}
