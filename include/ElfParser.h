#pragma once
#include <cstdint>
#include <map>
#include <optional>
#include <utility>
#include <vector>
#include "Util.h"

#define EI_CLASS 4
#define ELFCLASS32 1 /* 32-bit objects */

#define EI_NIDENT 16
#define EI_DATA 5
#define ELFDATA2LSB 1 /* 2's complement, little endian */
#define ELFDATA2MSB 2 /* 2's complement, big endian */

#define SHN_UNDEF 0

typedef uint16_t Elf32_Half; // Type for a 16-bit quantity.

/* Types for signed and unsigned 32-bit quantities.*/
typedef uint32_t Elf32_Word;
typedef int32_t  Elf32_Sword;

/* Type of addresses.*/
typedef uint32_t Elf32_Addr;
typedef uint32_t Elf32_Off; // Type of file offsets.

typedef uint16_t Elf32_Section;

typedef struct {
    unsigned char e_ident[EI_NIDENT]; /* Magic number and other info */
    Elf32_Half e_type;      /* Object file type */
    Elf32_Half e_machine;   /* Architecture */
    Elf32_Word e_version;   /* Object file version */
    Elf32_Addr e_entry;     /* Entry point virtual address */
    Elf32_Off e_phoff;      /* Program header table file offset */
    Elf32_Off e_shoff;      /* Section header table file offset */
    Elf32_Word e_flags;     /* Processor-specific flags */
    Elf32_Half e_ehsize;    /* ELF header size in bytes */
    Elf32_Half e_phentsize; /* Program header table entry size */
    Elf32_Half e_phnum;     /* Program header table entry count */
    Elf32_Half e_shentsize; /* Section header table entry size */
    Elf32_Half e_shnum;     /* Section header table entry count */
    Elf32_Half e_shstrndx;  /* Section header string table index */
} Elf32_Ehdr;

typedef struct {
    Elf32_Word sh_name;         /* Section name (string tbl index) */
    Elf32_Word sh_type;         /* Section type */
    Elf32_Word sh_flags;        /* Section flags */
    Elf32_Addr sh_addr;         /* Section virtual addr at execution */
    Elf32_Off sh_offset;        /* Section file offset */
    Elf32_Word sh_size;         /* Section size in bytes */
    Elf32_Word sh_link;         /* Link to another section */
    Elf32_Word sh_info;         /* Additional section information */
    Elf32_Word sh_addralign;    /* Section alignment */
    Elf32_Word sh_entsize;      /* Entry size if section holds table */
} Elf32_Shdr;

typedef struct {
    Elf32_Word st_name;         /* Symbol name (string tbl index) */
    Elf32_Addr st_value;        /* Symbol value */
    Elf32_Word st_size;         /* Symbol size */
    unsigned char st_info;      /* Symbol type and binding */
    unsigned char st_other;     /* Symbol visibility */
    Elf32_Section st_shndx;     /* Section index */
} Elf32_Sym;

class ElfParser {
    FStreamWrapper fstream;
    std::optional<Elf32_Ehdr> elf_header_32_cached;
    std::optional<std::vector<Elf32_Shdr>> section_headers_32_cached;
    std::optional<std::vector<char>> section_header_string_table_32_cached;

    std::map<std::string, std::vector<Elf32_Sym>> symbol_table_entry_section_header_map_32;
    std::optional<std::vector<Elf32_Sym>> symbol_table_entries_32_cached;
    std::optional<std::vector<char>> symbol_table_string_table_32_cached;

    template <typename T>
    T elf_native(const unsigned char encoding, T data) {
        if (encoding == ELFDATA2LSB) {
            return std::endian::native == std::endian::little ? data : std::byteswap(data);
        }

        if (encoding == ELFDATA2MSB) {
            return std::endian::native == std::endian::big ? data : std::byteswap(data);
        }

        throw std::runtime_error("Encoding not supported.");
    }

    template <typename T, typename F>
    const T& get_cached(std::optional<T>& optional, F&& alt) {
        if (!optional) {
            optional = alt();
        }
        return *optional;
    }
public:
    explicit ElfParser(std::string filename)
        : fstream(std::move(filename), std::ios::in | std::ios::binary) {}

    const Elf32_Ehdr& read_elf_header_32();
    const std::vector<Elf32_Shdr>& read_section_headers_32();
    const std::vector<char>& read_section_header_string_table_32();
    const Elf32_Shdr& read_section_header_32(const std::string& section_name);

    template <typename T>
    std::vector<T> read_section_header_data_32(const Elf32_Shdr& section_32) {
        if (section_32.sh_size % sizeof(T) != 0) {
            throw std::runtime_error("Section header data size is not a multiple of size of T.");
        }

        std::vector<T> data(section_32.sh_size / sizeof(T));
        fstream.seekg(section_32.sh_offset, std::ios::beg);
        if (!fstream.read(reinterpret_cast<char*>(data.data()), section_32.sh_size)) {
            throw std::runtime_error("Failed to read section data.");
        }

        return data;
    }

    template <typename T>
    std::vector<T> read_section_header_data_32(const std::string& section_name) {
        return read_section_header_data_32<T>(read_section_header_32(section_name));
    }

    const std::vector<Elf32_Sym>& read_symbol_table_entries_32();
    std::vector<Elf32_Sym>& read_symbol_table_entries_32(const std::string& section_name);
    const std::vector<char>& read_symbol_table_string_table_32();
    const Elf32_Sym& read_symbol_table_entry_32(const std::string& symbol_name);
};
