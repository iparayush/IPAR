#pragma once

#include "ipar/codegen/arm64/ARM64Encoder.h"
#include <string>
#include <vector>
#include <cstdint>

namespace ipar {

struct MachOSymbol {
    std::string name;
    uint8_t type{0};
    uint8_t sect{0};
    uint16_t desc{0};
    uint64_t value{0};
};

struct MachORelocation {
    int32_t address{0}; // offset in section
    uint32_t symbolIndex{0};
    bool pcrel{false};
    uint8_t length{2}; // 2 means 4 bytes
    bool isExtern{false};
    uint8_t type{0};
};

class MachOEmitter {
public:
    static bool writeObjectFile(
        const std::string& outputPath,
        const std::vector<EncodedFunction>& functions,
        const std::vector<std::pair<std::string, std::string>>& stringConstants,
        std::string& errorMsg);
};

} // namespace ipar
