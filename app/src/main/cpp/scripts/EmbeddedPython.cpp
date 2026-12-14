#include "EmbeddedPython.h"
#include "EmbeddedPythonData.h"
#include <cstdint>
#include <stdexcept>

namespace local_python::embedded {
namespace {
template<size_t N>
std::string Decode(const uint8_t (&input)[N], uint32_t state, uint64_t expected) {
    static_assert(N > 0 && N <= 16U * 1024U * 1024U);
    const volatile uint8_t* source = input;
    std::string output(N, '\0');
    uint64_t hash = 14695981039346656037ULL;
    for (size_t i = 0; i < N; ++i) {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        const uint8_t value = source[i] ^ uint8_t(state >> 24);
        output[i] = char(value);
        hash = (hash ^ value) * 1099511628211ULL;
    }
    if (hash != expected || output.front() != 'c') {
        throw std::runtime_error("Embedded Python bytecode is invalid");
    }
    return output;
}

void Append32(std::string& output, uint32_t value) {
    for (unsigned i = 0; i < 4; ++i) output += char(value >> (i * 8));
}

void CheckSpan(const std::string& bytes, size_t offset, size_t length) {
    if (length < 5 || offset > bytes.size() || length > bytes.size() - offset ||
            bytes[offset] != 's') {
        throw std::runtime_error("Embedded Python setup parameter is invalid");
    }
    uint32_t count = 0;
    for (unsigned i = 0; i < 4; ++i) count |= uint32_t(uint8_t(bytes[offset + 1 + i])) << (i * 8);
    if (count != length - 5) throw std::runtime_error("Embedded Python setup length is invalid");
}
}

std::string Script() {
    return Decode(data::Script, data::ScriptSeed, data::ScriptHash);
}

std::string Builtins() {
    return Decode(data::Builtins, data::BuiltinsSeed, data::BuiltinsHash);
}

std::string Setup(int pid, const std::string& logPath) {
    if (pid <= 0 || logPath.size() >= 4096 || logPath.find('\0') != std::string::npos) {
        throw std::runtime_error("Invalid embedded Python startup parameters");
    }
    std::string bytes = Decode(data::Setup, data::SetupSeed, data::SetupHash);
    CheckSpan(bytes, data::SetupPidOffset, data::SetupPidLength);
    CheckSpan(bytes, data::SetupPathOffset, data::SetupPathLength);
    std::string path(1, 's');
    Append32(path, uint32_t(logPath.size()));
    path += logPath;
    std::string process(1, 'i');
    Append32(process, uint32_t(pid));
    bytes.replace(data::SetupPathOffset, data::SetupPathLength, path);
    bytes.replace(data::SetupPidOffset, data::SetupPidLength, process);
    return bytes;
}
}
