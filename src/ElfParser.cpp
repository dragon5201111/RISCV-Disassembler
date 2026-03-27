#include "ElfParser.h"
#include <cstring>

const Elf32_Ehdr& ElfParser::read_elf_header_32() {
    return get_cached(elf_header_32_cached, [this] {
        fstream.seekg(0, std::ios::beg);

        Elf32_Ehdr elf_header_32{};
        if (!fstream.read(reinterpret_cast<char*>(&elf_header_32), sizeof(Elf32_Ehdr))) {
            throw std::runtime_error("Failed to read ELF header.");
        }

        if (elf_header_32.e_ident[EI_CLASS] != ELFCLASS32) {
            throw std::runtime_error("ELF class not supported, must be 32-bit.");
        }

        // Convert fields to native encoding
        const unsigned char encoding = elf_header_32.e_ident[EI_DATA];
        elf_header_32.e_type = elf_native<Elf32_Half>(encoding, elf_header_32.e_type);
        elf_header_32.e_machine = elf_native<Elf32_Half>(encoding, elf_header_32.e_machine);
        elf_header_32.e_version = elf_native<Elf32_Word>(encoding, elf_header_32.e_version);
        elf_header_32.e_entry = elf_native<Elf32_Addr>(encoding, elf_header_32.e_entry);
        elf_header_32.e_phoff = elf_native<Elf32_Off>(encoding, elf_header_32.e_phoff);
        elf_header_32.e_shoff = elf_native<Elf32_Off>(encoding, elf_header_32.e_shoff);
        elf_header_32.e_flags = elf_native<Elf32_Word>(encoding, elf_header_32.e_flags);
        elf_header_32.e_ehsize = elf_native<Elf32_Half>(encoding, elf_header_32.e_ehsize);
        elf_header_32.e_phentsize = elf_native<Elf32_Half>(encoding, elf_header_32.e_phentsize);
        elf_header_32.e_phnum = elf_native<Elf32_Half>(encoding, elf_header_32.e_phnum);
        elf_header_32.e_shentsize = elf_native<Elf32_Half>(encoding, elf_header_32.e_shentsize);
        elf_header_32.e_shnum = elf_native<Elf32_Half>(encoding, elf_header_32.e_shnum);
        elf_header_32.e_shstrndx = elf_native<Elf32_Half>(encoding, elf_header_32.e_shstrndx);

        return elf_header_32;
    });
}

const std::vector<Elf32_Shdr>& ElfParser::read_section_headers_32() {
    return get_cached(section_headers_32_cached, [this] {
        const Elf32_Ehdr& elf_header_32 = read_elf_header_32();
        const Elf32_Half num_sections = elf_header_32.e_shnum;

        std::vector sections_32(num_sections, Elf32_Shdr{});

        const unsigned char encoding = elf_header_32.e_ident[EI_DATA];
        fstream.seekg(elf_header_32.e_shoff, std::ios::beg);
        for (int i = 0; i < num_sections; ++i) {
            if (!fstream.read(reinterpret_cast<char*>(&sections_32[i]), sizeof(Elf32_Shdr))) {
                  throw std::runtime_error("Failed to read section header " + std::to_string(i) + ".");
            }
            sections_32[i].sh_name = elf_native<Elf32_Word>(encoding, sections_32[i].sh_name);
            sections_32[i].sh_type = elf_native<Elf32_Word>(encoding, sections_32[i].sh_type);
            sections_32[i].sh_flags = elf_native<Elf32_Word>(encoding, sections_32[i].sh_flags);
            sections_32[i].sh_addr = elf_native<Elf32_Addr>(encoding, sections_32[i].sh_addr);
            sections_32[i].sh_offset = elf_native<Elf32_Off>(encoding, sections_32[i].sh_offset);
            sections_32[i].sh_size = elf_native<Elf32_Word>(encoding, sections_32[i].sh_size);
            sections_32[i].sh_link = elf_native<Elf32_Word>(encoding, sections_32[i].sh_link);
            sections_32[i].sh_info = elf_native<Elf32_Word>(encoding, sections_32[i].sh_info);
            sections_32[i].sh_addralign = elf_native<Elf32_Word>(encoding, sections_32[i].sh_addralign);
            sections_32[i].sh_entsize = elf_native<Elf32_Word>(encoding, sections_32[i].sh_entsize);
        }

        return sections_32;
    });
}

const std::vector<char>& ElfParser::read_section_header_string_table_32() {
    return get_cached(section_header_string_table_32_cached, [this] {
        const Elf32_Ehdr& elf_header_32 = read_elf_header_32();
        if (elf_header_32.e_shstrndx == SHN_UNDEF) {
            throw std::runtime_error("Elf 32 doesn't have string table!");
        }

        const Elf32_Shdr& string_table_section_32 = read_section_headers_32()[elf_header_32.e_shstrndx];
        fstream.seekg(string_table_section_32.sh_offset, std::ios::beg);

        std::vector<char> tmp(string_table_section_32.sh_size);
        if (!fstream.read(tmp.data(), string_table_section_32.sh_size)) {
            throw std::runtime_error("Failed to read section header string table.");
        }

        return tmp;
    });
}

const Elf32_Shdr &ElfParser::read_section_header_32(const std::string& section_name) {
    const std::vector<Elf32_Shdr>& sections_32 = read_section_headers_32();
    const std::vector<char>& string_table_32 = read_section_header_string_table_32();

    for (const Elf32_Shdr& section : sections_32) {
        if (std::strcmp(&string_table_32[section.sh_name], section_name.c_str()) == 0) {
            return section;
        }
    }

    throw std::runtime_error("Section \"" + section_name + "\" not found!");
}

const std::vector<Elf32_Sym>& ElfParser::read_symbol_table_entries_32() {
    return get_cached(symbol_table_entries_32_cached, [this] {
        std::vector<Elf32_Sym> symbols = read_section_header_data_32<Elf32_Sym>(".symtab");

        const unsigned char encoding = read_elf_header_32().e_ident[EI_DATA];
        for (Elf32_Sym& symbol : symbols) {
            symbol.st_name = elf_native<Elf32_Word>(encoding, symbol.st_name);
            symbol.st_value = elf_native<Elf32_Addr>(encoding, symbol.st_value);
            symbol.st_size = elf_native<Elf32_Word>(encoding, symbol.st_size);
            symbol.st_shndx = elf_native<Elf32_Section>(encoding, symbol.st_shndx);
        }

        return symbols;
    });
}

std::vector<Elf32_Sym>& ElfParser::read_symbol_table_entries_32(const std::string &section_name) {
    if (symbol_table_entry_section_header_map_32.contains(section_name)) {
        return symbol_table_entry_section_header_map_32[section_name];
    }

    const std::vector<char> string_table_32 = read_section_header_string_table_32();
    const std::vector<Elf32_Sym> symbols = read_symbol_table_entries_32();
    const std::vector<Elf32_Shdr> section_headers = read_section_headers_32();
    std::vector<Elf32_Sym> matched_symbols;

    for (const Elf32_Sym& symbol : symbols) {
        if (symbol.st_shndx == SHN_UNDEF) {
            continue;
        }

        if (std::strcmp(&string_table_32[section_headers[symbol.st_shndx].sh_name], section_name.c_str()) == 0) {
            matched_symbols.push_back(symbol);
        }
    }

    return symbol_table_entry_section_header_map_32[section_name] = matched_symbols;
}

const std::vector<char>& ElfParser::read_symbol_table_string_table_32() {
    return get_cached(symbol_table_string_table_32_cached, [this] {
        const Elf32_Shdr& symbol_table_section_32 = read_section_header_32(".symtab");
        const Elf32_Shdr& string_table_header = read_section_headers_32()[symbol_table_section_32.sh_link];
        std::vector<char> tmp = read_section_header_data_32<char>(string_table_header);
        return tmp;
    });
}

const Elf32_Sym& ElfParser::read_symbol_table_entry_32(const std::string &symbol_name) {
    const std::vector<Elf32_Sym>& symbols_32 = read_symbol_table_entries_32();
    const std::vector<char>& string_table_32 = read_symbol_table_string_table_32();

    for (const Elf32_Sym& symbol : symbols_32) {
        if (std::strcmp(&string_table_32[symbol.st_name], symbol_name.c_str()) == 0) {
            return symbol;
        }
    }

    throw std::runtime_error("Symbol \"" + symbol_name + "\" not found!");
}


