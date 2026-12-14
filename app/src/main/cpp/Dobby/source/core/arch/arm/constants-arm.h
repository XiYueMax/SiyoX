#ifndef CORE_ARCH_CONSTANTS_ARM_H
#define CORE_ARCH_CONSTANTS_ARM_H

enum AddrMode { Offset = 0, PreIndex = 1, PostIndex = 2 };

enum Condition {
  EQ = 0,
  NE = 1,
  CS = 2,
  CC = 3,
  MI = 4,
  PL = 5,
  VS = 6,
  VC = 7,
  HI = 8,
  LS = 9,
  GE = 10,
  LT = 11,
  GT = 12,
  LE = 13,
  AL = 14,

};

enum Shift {
  LSL = 0,
  LSR = 1,
  ASR = 2,
  ROR = 3,
};

enum {
  B0 = 1 << 0,
  B4 = 1 << 4,
  B5 = 1 << 5,
  B6 = 1 << 6,
  B7 = 1 << 7,
  B8 = 1 << 8,
  B9 = 1 << 9,
  B10 = 1 << 10,
  B12 = 1 << 12,
  B14 = 1 << 14,
  B15 = 1 << 15,
  B16 = 1 << 16,
  B17 = 1 << 17,
  B18 = 1 << 18,
  B19 = 1 << 19,
  B20 = 1 << 20,
  B21 = 1 << 21,
  B22 = 1 << 22,
  B23 = 1 << 23,
  B24 = 1 << 24,
  B25 = 1 << 25,
  B26 = 1 << 26,
  B27 = 1 << 27,
  B28 = 1 << 28,
};

enum InstructionFields {
  kRdShift = 12,
  kRtShift = 12,
  kRmShift = 10,
  kRnShift = 16,

  kConditionShift = 28,
};

#endif