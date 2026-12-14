#ifndef USER_MODE_CLEAR_CACHE_TOOL_H
#define USER_MODE_CLEAR_CACHE_TOOL_H

#include "core/arch/Cpu.h"

#include "PlatformInterface/globals.h"

#if !HOST_OS_IOS
#include <sys/syscall.h>
#endif

void CpuFeatures::FlushICache(void *startp, void *endp) {

#if HOST_OS_IOS
  CpuFeatures::ClearCache(startp, endp);

#else

  register uint32_t beg asm("r0") = reinterpret_cast<uint32_t>(startp);
  register uint32_t end asm("r1") = reinterpret_cast<uint32_t>(endp);
  register uint32_t flg asm("r2") = 0;

#ifdef __clang__
  register uint32_t scno asm("r7") = __ARM_NR_cacheflush;

  asm volatile("svc 0\n" : : "r"(beg), "r"(end), "r"(flg), "r"(scno) : "memory");
#else
  asm volatile(

      "  push {r7}\n"
      "  ldr r7, =%c[scno]\n"
      "  svc 0\n"

      "  pop {r7}\n"
      :
      : "r"(beg), "r"(end), "r"(flg), [scno] "i"(__ARM_NR_cacheflush)
      : "memory");
#endif
#endif
}

#endif