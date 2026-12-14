#pragma once
#include <cstdint>
#include <string>
namespace local_python {
bool SubmitPath(const std::string& utf8Path);
bool SubmitSource(const std::string& source,const std::string& name);
bool SubmitStartup();
void SetLogPath(const std::string& utf8Path);
void WriteLog(int priority,const std::string& message) noexcept;
std::string StatusJson();
void OnLocalPlayerTick(void* actor,uintptr_t dimension) noexcept;
void OnSessionBoundary() noexcept;
std::string QuoteStatus(const std::string&);
void Shutdown() noexcept;
}
