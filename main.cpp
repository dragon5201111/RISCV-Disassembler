#include <format>
#include <getopt.h>
#include <iostream>
#include <sstream>
#include <string>
#include "ElfParser.h"
#include "RVDisassembler.h"

void print_symbols(ElfParser& elf_parser, const std::string& section_name) {
    std::cout << "Symbols for " << section_name.substr(1) << std::endl;
    const std::vector<char> string_table = elf_parser.read_symbol_table_string_table_32();

    const std::vector<Elf32_Sym> symbols = elf_parser.read_symbol_table_entries_32(section_name);
    if (symbols.empty()) {
        std::cout << "..." << std::endl;
        return;
    }

    for (const auto& symbol : symbols) {
        std::string symbol_name = &string_table[symbol.st_name];
        if (symbol_name.empty()) {
            symbol_name = "...";
        }

        std::cout << StringUtil::formatted_hex(symbol.st_value) << " " <<symbol_name << std::endl;
    }

    std::cout << std::endl;
}

void print_separator(const std::string& separator_name = "") {
    std::cout << std::format("|{:-^70}|\n\n", separator_name);
}

int main(const int argc, char ** argv) {
    int elf32 = 0;
    const option long_options[] = {
        {"source", 1,  nullptr, 's'},
        {"elf32obj", 0, &elf32, 1},
      {nullptr, 0, nullptr, 0}
    };

    int c;
    std::string filename;
    opterr = 0;
    while ((c = getopt_long(argc, argv, "s:", long_options, nullptr)) != -1) {
        if (c == 's') {
            filename = optarg;
        }
    }

    if (filename.empty()) {
        throw std::runtime_error("No source filename given!");
    }

    RVDisassembler rv_disassembler;
    if (elf32) {
        print_separator("Elf32 Object File Disassembly");
        ElfParser elf_parser(filename);

        print_separator("Start of bss");
        print_symbols(elf_parser, ".bss");
        std::cout << rv_disassembler.disassemble_data(elf_parser.read_section_header_data_32<uint8_t>(".bss"), "bss");
        print_separator("End of bss");

        print_separator("Start of data");
        print_symbols(elf_parser, ".data");
        std::cout << rv_disassembler.disassemble_data(elf_parser.read_section_header_data_32<uint8_t>(".data"), "data") << std::endl;
        print_separator("End of data");

        print_separator("Start of text");
        print_symbols(elf_parser, ".text");
        std::cout << rv_disassembler.disassemble_text(elf_parser.read_section_header_data_32<int32_t>(".text")) << std::endl;
        print_separator("End of text");
        print_separator("End of Elf32 Object Disassembly");
    }else {
        FStreamWrapper fstream(filename, std::ios_base::in);
        std::vector<int32_t> text;
        const std::vector<std::string> lines = fstream.read_lines(true);
        for (const auto& line : lines) {
            text.push_back(static_cast<int32_t>(std::stoll(line, nullptr, 16)));
        }
        std::cout << rv_disassembler.disassemble_text(text) << std::endl;
    }

    return 0;
}
