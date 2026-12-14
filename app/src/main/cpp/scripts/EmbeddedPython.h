#pragma once
#include <string>

namespace local_python::embedded {
std::string Script();
std::string Builtins();
std::string Setup(int pid, const std::string& logPath);
}
