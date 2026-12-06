#include "ipar/object/MachOEmitter.h"
#include <mach-o/loader.h>
#include <mach-o/nlist.h>
#include <mach-o/reloc.h>
#include <mach-o/arm64/reloc.h>
#include <fstream>
#include <cstring>
#include <unordered_map>
#include <iostream>

namespace ipar {

bool MachOEmitter::writeObjectFile(
    const std::string& outputPath,
    const std::vector<EncodedFunction>& functions,
    const std::vector<std::pair<std::string, std::string>>& stringConstants,
    std::string& errorMsg) {

    // 1. Build __text section data
    std::vector<uint8_t> textData;
    std::unordered_map<std::string, uint64_t> functionOffsets;

    for (const auto& fn : functions) {
        // 4-byte align function start
        while (textData.size() % 4 != 0) {
            textData.push_back(0);
        }
        functionOffsets[fn.name] = textData.size();
        textData.insert(textData.end(), fn.code.begin(), fn.code.end());
    }

    // 2. Build __cstring section data
    std::vector<uint8_t> cstringData;
    std::unordered_map<std::string, uint64_t> stringOffsets;

    for (const auto& sc : stringConstants) {
        stringOffsets[sc.first] = cstringData.size();
        for (char c : sc.second) {
            cstringData.push_back(static_cast<uint8_t>(c));
        }
        cstringData.push_back(0); // Null terminator
    }

    // 3. Build string table & symbol table
    std::vector<char> strTab;
    strTab.push_back(0); // First byte of string table is empty string

    auto addString = [&](const std::string& s) -> uint32_t {
        uint32_t offset = static_cast<uint32_t>(strTab.size());
        for (char c : s) {
            strTab.push_back(c);
        }
        strTab.push_back(0);
        return offset;
    };

    std::vector<struct nlist_64> symList;
    std::unordered_map<std::string, uint32_t> symbolIndices;

    // Defined external symbols (functions)
    uint32_t extDefIndex = 0;
    for (const auto& fn : functions) {
        std::string symName = "_" + fn.name;
        uint32_t strOff = addString(symName);

        struct nlist_64 sym;
        std::memset(&sym, 0, sizeof(sym));
        sym.n_un.n_strx = strOff;
        sym.n_type = N_SECT | N_EXT;
        sym.n_sect = 1; // 1-based index for __text section
        sym.n_desc = 0;
        sym.n_value = functionOffsets[fn.name];

        symbolIndices[symName] = static_cast<uint32_t>(symList.size());
        symList.push_back(sym);
    }
    uint32_t numExtDef = static_cast<uint32_t>(symList.size()) - extDefIndex;

    // Undefined external symbols referenced in relocations
    uint32_t undefIndex = static_cast<uint32_t>(symList.size());
    for (const auto& fn : functions) {
        for (const auto& r : fn.relocations) {
            if (symbolIndices.find(r.symbol) == symbolIndices.end()) {
                uint32_t strOff = addString(r.symbol);

                struct nlist_64 sym;
                std::memset(&sym, 0, sizeof(sym));
                sym.n_un.n_strx = strOff;
                sym.n_type = N_UNDF | N_EXT;
                sym.n_sect = NO_SECT;
                sym.n_desc = 0;
                sym.n_value = 0;

                symbolIndices[r.symbol] = static_cast<uint32_t>(symList.size());
                symList.push_back(sym);
            }
        }
    }
    uint32_t numUndef = static_cast<uint32_t>(symList.size()) - undefIndex;

    // 4. Build relocations for __text section
    std::vector<struct relocation_info> textRelocs;
    for (const auto& fn : functions) {
        uint64_t fnBase = functionOffsets[fn.name];
        for (const auto& r : fn.relocations) {
            struct relocation_info ri;
            std::memset(&ri, 0, sizeof(ri));
            ri.r_address = static_cast<int32_t>(fnBase + r.codeOffset);
            ri.r_symbolnum = symbolIndices[r.symbol];
            ri.r_pcrel = 1;
            ri.r_length = 2; // 4 bytes
            ri.r_extern = 1;

            if (r.isBranch26) {
                ri.r_type = ARM64_RELOC_BRANCH26;
            } else if (r.isPage21) {
                ri.r_type = ARM64_RELOC_PAGE21;
            } else if (r.isPageoff12) {
                ri.r_type = ARM64_RELOC_PAGEOFF12;
            } else {
                ri.r_type = ARM64_RELOC_UNSIGNED;
            }

            textRelocs.push_back(ri);
        }
    }

    // 5. Calculate layout
    uint32_t headerSize = sizeof(struct mach_header_64);
    uint32_t numSections = cstringData.empty() ? 1 : 2;
    uint32_t segmentCmdSize = sizeof(struct segment_command_64) + numSections * sizeof(struct section_64);
    uint32_t buildVerCmdSize = sizeof(struct build_version_command);
    uint32_t symtabCmdSize = sizeof(struct symtab_command);
    uint32_t dysymtabCmdSize = sizeof(struct dysymtab_command);

    uint32_t totalCmdsSize = segmentCmdSize + buildVerCmdSize + symtabCmdSize + dysymtabCmdSize;
    uint32_t textOffset = headerSize + totalCmdsSize;

    // Align textOffset to 4 bytes
    while (textOffset % 4 != 0) textOffset++;

    uint32_t cstringOffset = textOffset + static_cast<uint32_t>(textData.size());
    uint32_t relocsOffset = cstringOffset + static_cast<uint32_t>(cstringData.size());
    while (relocsOffset % 4 != 0) relocsOffset++;

    uint32_t symtabOffset = relocsOffset + static_cast<uint32_t>(textRelocs.size() * sizeof(struct relocation_info));
    while (symtabOffset % 8 != 0) symtabOffset++;

    uint32_t strtabOffset = symtabOffset + static_cast<uint32_t>(symList.size() * sizeof(struct nlist_64));

    // 6. Write Mach-O file
    std::ofstream out(outputPath, std::ios::binary);
    if (!out.is_open()) {
        errorMsg = "Failed to open output file: " + outputPath;
        return false;
    }

    // Header
    struct mach_header_64 header;
    std::memset(&header, 0, sizeof(header));
    header.magic = MH_MAGIC_64;
    header.cputype = CPU_TYPE_ARM64;
    header.cpusubtype = CPU_SUBTYPE_ARM64_ALL;
    header.filetype = MH_OBJECT;
    header.ncmds = 4;
    header.sizeofcmds = totalCmdsSize;
    header.flags = MH_SUBSECTIONS_VIA_SYMBOLS;
    out.write(reinterpret_cast<const char*>(&header), sizeof(header));

    // LC_SEGMENT_64
    struct segment_command_64 seg;
    std::memset(&seg, 0, sizeof(seg));
    seg.cmd = LC_SEGMENT_64;
    seg.cmdsize = segmentCmdSize;
    seg.vmaddr = 0;
    seg.vmsize = textData.size() + cstringData.size();
    seg.fileoff = textOffset;
    seg.filesize = textData.size() + cstringData.size();
    seg.maxprot = 7;
    seg.initprot = 7;
    seg.nsects = numSections;
    seg.flags = 0;
    out.write(reinterpret_cast<const char*>(&seg), sizeof(seg));

    // Section 1: __text
    struct section_64 textSect;
    std::memset(&textSect, 0, sizeof(textSect));
    std::strncpy(textSect.sectname, "__text", 16);
    std::strncpy(textSect.segname, "__TEXT", 16);
    textSect.addr = 0;
    textSect.size = textData.size();
    textSect.offset = textOffset;
    textSect.align = 2; // 2^2 = 4
    textSect.reloff = textRelocs.empty() ? 0 : relocsOffset;
    textSect.nreloc = static_cast<uint32_t>(textRelocs.size());
    textSect.flags = S_REGULAR | S_ATTR_SOME_INSTRUCTIONS | S_ATTR_PURE_INSTRUCTIONS;
    out.write(reinterpret_cast<const char*>(&textSect), sizeof(textSect));

    // Section 2: __cstring (if any strings)
    if (!cstringData.empty()) {
        struct section_64 cstringSect;
        std::memset(&cstringSect, 0, sizeof(cstringSect));
        std::strncpy(cstringSect.sectname, "__cstring", 16);
        std::strncpy(cstringSect.segname, "__TEXT", 16);
        cstringSect.addr = textData.size();
        cstringSect.size = cstringData.size();
        cstringSect.offset = cstringOffset;
        cstringSect.align = 0;
        cstringSect.reloff = 0;
        cstringSect.nreloc = 0;
        cstringSect.flags = S_CSTRING_LITERALS;
        out.write(reinterpret_cast<const char*>(&cstringSect), sizeof(cstringSect));
    }

    // LC_BUILD_VERSION
    struct build_version_command bvc;
    std::memset(&bvc, 0, sizeof(bvc));
    bvc.cmd = LC_BUILD_VERSION;
    bvc.cmdsize = buildVerCmdSize;
    bvc.platform = 1; // PLATFORM_MACOS
    bvc.minos = (11 << 16) | (0 << 8);
    bvc.sdk = (11 << 16) | (0 << 8);
    bvc.ntools = 0;
    out.write(reinterpret_cast<const char*>(&bvc), sizeof(bvc));

    // LC_SYMTAB
    struct symtab_command symtab;
    std::memset(&symtab, 0, sizeof(symtab));
    symtab.cmd = LC_SYMTAB;
    symtab.cmdsize = symtabCmdSize;
    symtab.symoff = symtabOffset;
    symtab.nsyms = static_cast<uint32_t>(symList.size());
    symtab.stroff = strtabOffset;
    symtab.strsize = static_cast<uint32_t>(strTab.size());
    out.write(reinterpret_cast<const char*>(&symtab), sizeof(symtab));

    // LC_DYSYMTAB
    struct dysymtab_command dysymtab;
    std::memset(&dysymtab, 0, sizeof(dysymtab));
    dysymtab.cmd = LC_DYSYMTAB;
    dysymtab.cmdsize = dysymtabCmdSize;
    dysymtab.ilocalsym = 0;
    dysymtab.nlocalsym = 0;
    dysymtab.iextdefsym = extDefIndex;
    dysymtab.nextdefsym = numExtDef;
    dysymtab.iundefsym = undefIndex;
    dysymtab.nundefsym = numUndef;
    out.write(reinterpret_cast<const char*>(&dysymtab), sizeof(dysymtab));

    // Pad to textOffset
    while (static_cast<uint32_t>(out.tellp()) < textOffset) {
        out.put(0);
    }

    // Write text data
    out.write(reinterpret_cast<const char*>(textData.data()), textData.size());

    // Write cstring data
    if (!cstringData.empty()) {
        while (static_cast<uint32_t>(out.tellp()) < cstringOffset) {
            out.put(0);
        }
        out.write(reinterpret_cast<const char*>(cstringData.data()), cstringData.size());
    }

    // Write relocations
    if (!textRelocs.empty()) {
        while (static_cast<uint32_t>(out.tellp()) < relocsOffset) {
            out.put(0);
        }
        out.write(reinterpret_cast<const char*>(textRelocs.data()), textRelocs.size() * sizeof(struct relocation_info));
    }

    // Write symbol table
    if (!symList.empty()) {
        while (static_cast<uint32_t>(out.tellp()) < symtabOffset) {
            out.put(0);
        }
        out.write(reinterpret_cast<const char*>(symList.data()), symList.size() * sizeof(struct nlist_64));
    }

    // Write string table
    while (static_cast<uint32_t>(out.tellp()) < strtabOffset) {
        out.put(0);
    }
    out.write(strTab.data(), strTab.size());

    out.close();
    return true;
}

} // namespace ipar
