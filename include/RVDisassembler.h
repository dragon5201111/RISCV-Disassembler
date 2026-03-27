#pragma once
#include <map>
#include <memory>
#include <vector>

#include "RVInstruction.h"

class RVDisassembler {
    std::map<int8_t, std::string> register_map;

    const std::map<std::tuple<int8_t, int8_t, int8_t>, std::tuple<std::string, RVInstructionType, RVInstructionSet>> opcode_funct3_funct7_map = {
        {{0x33, 0x0, 0x0}, {"add", RVInstructionType::RTYPE, RVInstructionSet::RV32I}},
        {{0x33, 0x0, 0x20}, {"sub", RVInstructionType::RTYPE, RVInstructionSet::RV32I}},
        {{0x33, 0x1, 0x0}, {"sll", RVInstructionType::RTYPE, RVInstructionSet::RV32I}},
        {{0x33, 0x2, 0x0}, {"slt", RVInstructionType::RTYPE, RVInstructionSet::RV32I}},
        {{0x33, 0x3, 0x0}, {"sltu", RVInstructionType::RTYPE, RVInstructionSet::RV32I}},
        {{0x33, 0x4, 0x0}, {"xor", RVInstructionType::RTYPE, RVInstructionSet::RV32I}},
        {{0x33, 0x5, 0x0}, {"srl", RVInstructionType::RTYPE, RVInstructionSet::RV32I}},
        {{0x33, 0x5, 0x20}, {"sra", RVInstructionType::RTYPE, RVInstructionSet::RV32I}},
        {{0x33, 0x6, 0x0}, {"or", RVInstructionType::RTYPE, RVInstructionSet::RV32I}},
        {{0x33, 0x7, 0x0}, {"and", RVInstructionType::RTYPE, RVInstructionSet::RV32I}},
        {{0x13, 0x1, 0x0}, {"slli", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x13, 0x5, 0x0}, {"srli", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x13, 0x5, 0x20}, {"srai", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x3B, 0x0, 0x0},{"addw", RVInstructionType::RTYPE, RVInstructionSet::RV64I}},
        {{0x3B, 0x0, 0x20},{"subw", RVInstructionType::RTYPE, RVInstructionSet::RV64I}},
        {{0x3B, 0x1, 0x0},{"sllw", RVInstructionType::RTYPE, RVInstructionSet::RV64I}},
        {{0x3B, 0x5, 0x0},{"srlw", RVInstructionType::RTYPE, RVInstructionSet::RV64I}},
        {{0x3B, 0x5, 0x20},{"sraw", RVInstructionType::RTYPE, RVInstructionSet::RV64I}},
        {{0x1B, 0x1, 0x0},{"slliw", RVInstructionType::ITYPE, RVInstructionSet::RV64I}},
        {{0x1B, 0x5, 0x0},{"srliw", RVInstructionType::ITYPE, RVInstructionSet::RV64I}},
        {{0x1B, 0x5, 0x20},{"sraiw", RVInstructionType::ITYPE, RVInstructionSet::RV64I}},
        {{0x33, 0x0, 0x1}, {"mul", RVInstructionType::RTYPE, RVInstructionSet::RV32M}},
        {{0x33, 0x1, 0x1}, {"mulh", RVInstructionType::RTYPE, RVInstructionSet::RV32M}},
        {{0x33, 0x2, 0x1}, {"mulhsu", RVInstructionType::RTYPE, RVInstructionSet::RV32M}},
        {{0x33, 0x3, 0x1}, {"mulhu", RVInstructionType::RTYPE, RVInstructionSet::RV32M}},
        {{0x33, 0x4, 0x1}, {"div", RVInstructionType::RTYPE, RVInstructionSet::RV32M}},
        {{0x33, 0x5, 0x1}, {"divu", RVInstructionType::RTYPE, RVInstructionSet::RV32M}},
        {{0x33, 0x6, 0x1}, {"rem", RVInstructionType::RTYPE, RVInstructionSet::RV32M}},
        {{0x33, 0x7, 0x1}, {"remu", RVInstructionType::RTYPE, RVInstructionSet::RV32M}},
    };

    const std::map<std::tuple<int8_t, int8_t>, std::tuple<std::string, RVInstructionType, RVInstructionSet>> opcode_funct3_map = {
        {{0x3, 0x3}, {"ld", RVInstructionType::ITYPE, RVInstructionSet::RV64I}},
        {{0x3, 0x0}, {"lb", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x3, 0x1}, {"lh", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x3, 0x2}, {"lw", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x3, 0x4}, {"lbu", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x3, 0x5}, {"lhu", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x13, 0x0}, {"addi", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x13, 0x2}, {"slti", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x13, 0x3}, {"sltiu", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x13, 0x4}, {"xori", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x13, 0x6}, {"ori", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x13, 0x7}, {"andi", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x67, 0x0}, {"jalr", RVInstructionType::ITYPE, RVInstructionSet::RV32I}},
        {{0x23, 0x0}, {"sb", RVInstructionType::STYPE, RVInstructionSet::RV32I}},
        {{0x23, 0x1}, {"sh", RVInstructionType::STYPE, RVInstructionSet::RV32I}},
        {{0x23, 0x2},{"sw", RVInstructionType::STYPE, RVInstructionSet::RV32I}},
        {{0x63, 0x0},{"beq", RVInstructionType::BTYPE, RVInstructionSet::RV32I}},
        {{0x63, 0x1},{"bne", RVInstructionType::BTYPE, RVInstructionSet::RV32I}},
        {{0x63, 0x4},{"blt", RVInstructionType::BTYPE, RVInstructionSet::RV32I}},
        {{0x63, 0x5},{"bge", RVInstructionType::BTYPE, RVInstructionSet::RV32I}},
        {{0x63, 0x6},{"bltu", RVInstructionType::BTYPE, RVInstructionSet::RV32I}},
        {{0x63, 0x7},{"bgeu", RVInstructionType::BTYPE, RVInstructionSet::RV32I}},
        {{0x23, 0x3}, {"sd", RVInstructionType::STYPE, RVInstructionSet::RV64I}},
        {{0x3, 0x6}, {"lwu", RVInstructionType::ITYPE, RVInstructionSet::RV64I}},
        {{0x1B, 0x0}, {"addiw", RVInstructionType::ITYPE, RVInstructionSet::RV64I}},
        };

    const std::map<int8_t, std::tuple<std::string, RVInstructionType, RVInstructionSet>> opcode_map = {
        {0x17, {"auipc", RVInstructionType::UTYPE, RVInstructionSet::RV32I}},
        {0x37, {"lui", RVInstructionType::UTYPE, RVInstructionSet::RV32I}},
        {0x6F, {"jal", RVInstructionType::JTYPE, RVInstructionSet::RV32I}}
    };

    const std::map<std::tuple<int8_t, int8_t, int8_t>, std::tuple<std::string, RVInstructionType, RVInstructionSet>> opcode_funct3_funct12_map = {
        {{0x73, 0x0, 0x0}, {"ecall", RVInstructionType::SYSTEM, RVInstructionSet::RV32I}},
        {{0x73, 0x0, 0x1}, {"ebreak", RVInstructionType::SYSTEM, RVInstructionSet::RV32I}}
    };

    const int8_t FIVE_BIT_MASK = 0x1F;
    const int8_t SEVEN_BIT_MASK = 0x7F;

    [[nodiscard]] int8_t get_opcode(int32_t raw_instruction) const;
    [[nodiscard]] int8_t get_funct3(int32_t raw_instruction) const;
    [[nodiscard]] int8_t get_funct7(int32_t raw_instruction) const;

    [[nodiscard]] int8_t get_rd(int32_t raw_instruction) const;
    [[nodiscard]] int8_t get_rs1(int32_t raw_instruction) const;
    [[nodiscard]] int8_t get_rs2(int32_t raw_instruction) const;

    [[nodiscard]] int32_t get_i_type_imm(int32_t raw_instruction) const;
    [[nodiscard]] int32_t get_s_type_imm(int32_t raw_instruction) const;
    [[nodiscard]] int32_t get_b_type_imm(int32_t raw_instruction) const;
    [[nodiscard]] int32_t get_u_type_imm(int32_t raw_instruction) const;
    [[nodiscard]] int32_t get_j_type_imm(int32_t raw_instruction) const;
    [[nodiscard]] int32_t size_imm(int32_t n, int8_t n_bits) const;

    [[nodiscard]] std::string disassemble_instruction(int32_t raw_instruction);
    [[nodiscard]] std::unique_ptr<RVInstruction> make_instruction(const std::string &instruction_name, RVInstructionType instruction_type, RVInstructionSet instruction_set, int32_t
                                                                  raw_instruction);

public:
    explicit RVDisassembler() {
        for (int8_t i = 0; i <= 31; i++) { register_map[i] = "x" + std::to_string(i); }
    }
    std::string disassemble_text(const std::vector<int32_t>& raw_instructions);
    [[nodiscard]] std::string disassemble_data(const std::vector<uint8_t> &raw_data, const std::string &section_name) const;
};
