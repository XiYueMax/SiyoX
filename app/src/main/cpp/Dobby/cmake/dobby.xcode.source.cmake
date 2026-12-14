set(dobby.SOURCE_FILE_LIST
  source/core/arch/CpuFeature.cc
  source/core/arch/CpuRegister.cc

  source/core/arch/x86/cpu-x86.cc

  source/core/assembler/assembler.cc
  source/core/assembler/assembler-arm.cc
  source/core/assembler/assembler-arm64.cc
  source/core/assembler/assembler-ia32.cc
  source/core/assembler/assembler-x64.cc

  source/core/codegen/codegen-arm.cc
  source/core/codegen/codegen-arm64.cc
  source/core/codegen/codegen-ia32.cc
  source/core/codegen/codegen-x64.cc

  source/MemoryAllocator/CodeBuffer/CodeBufferBase.cc
  source/MemoryAllocator/CodeBuffer/code-buffer-x86.cc

  source/MemoryAllocator/AssemblyCodeBuilder.cc
  source/MemoryAllocator/MemoryArena.cc

  source/InstructionRelocation/arm/InstructionRelocationARM.cc
  source/InstructionRelocation/arm64/InstructionRelocationARM64.cc
  source/InstructionRelocation/x86/X86InstructionRelocation.cc
  source/InstructionRelocation/x64/InstructionRelocationX64.cc

  source/InstructionRelocation/x86/x86_insn_decode/x86_insn_decode.c

  source/InterceptRouting/InterceptRouting.cpp

  source/TrampolineBridge/Trampoline/arm/trampoline-arm.cc
  source/TrampolineBridge/Trampoline/arm64/trampoline-arm64.cc
  source/TrampolineBridge/Trampoline/x86/trampoline-x86.cc
  source/TrampolineBridge/Trampoline/x64/trampoline-x64.cc

  source/InterceptRouting/Routing/FunctionInlineReplace/function-inline-replace.cc
  source/InterceptRouting/Routing/FunctionInlineReplace/FunctionInlineReplaceExport.cc

  source/InterceptRouting/RoutingPlugin/RoutingPlugin.cc


  source/UserMode/PlatformUtil/${platform2}/ProcessRuntime.cc

  source/UserMode/UnifiedInterface/platform-${platform1}.cc

  source/UserMode/ExecMemory/code-patch-tool-${platform1}.cc
  source/UserMode/ExecMemory/clear-cache-tool-all.c

  source/dobby.cpp
  source/Interceptor.cpp
  source/InterceptEntry.cpp
  )

if(FunctionWrapper OR DynamicBinaryInstrument)
  set(dobby.SOURCE_FILE_LIST ${dobby.SOURCE_FILE_LIST}
    source/TrampolineBridge/ClosureTrampolineBridge/common_bridge_handler.cc

    source/TrampolineBridge/ClosureTrampolineBridge/arm/helper-arm.cc
    source/TrampolineBridge/ClosureTrampolineBridge/arm/closure-bridge-arm.cc
    source/TrampolineBridge/ClosureTrampolineBridge/arm/ClosureTrampolineARM.cc

    source/TrampolineBridge/ClosureTrampolineBridge/arm64/helper-arm64.cc
    source/TrampolineBridge/ClosureTrampolineBridge/arm64/closure-bridge-arm64.cc
    source/TrampolineBridge/ClosureTrampolineBridge/arm64/ClosureTrampolineARM64.cc

    source/TrampolineBridge/ClosureTrampolineBridge/x64/helper-x64.cc
    source/TrampolineBridge/ClosureTrampolineBridge/x64/closure-bridge-x64.cc
    source/TrampolineBridge/ClosureTrampolineBridge/x64/ClosureTrampolineX64.cc

    source/UserMode/MultiThreadSupport/ThreadSupport.cpp
    source/UserMode/Thread/PlatformThread.cc
    source/UserMode/Thread/platform-thread-${platform1}.cc
    )
endif()