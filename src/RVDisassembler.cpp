#include "RVDisassembler.h"
#include <format>
#include <iomanip>
#include "Util.h"

int8_t RVDisassembler::get_opcode(const int32_t raw_instruction) const {
    return static_cast<int8_t>(raw_instruction & SEVEN_BIT_MASK);
}

int8_t RVDisassembler::get_funct3(const int32_t raw_instruction) const {
    return static_cast<int8_t>(raw_instruction >> 12 & 0x7);
}

int8_t RVDisassembler::get_funct7(const int32_t raw_instruction) const {
    return static_cast<int8_t>(raw_instruction >> 25 & SEVEN_BIT_MASK);
}

int8_t RVDisassembler::get_rd(const int32_t raw_instruction) const {
    return static_cast<int8_t>(raw_instruction >> 7 & FIVE_BIT_MASK);
}

int8_t RVDisassembler::get_rs1(const int32_t raw_instruction) const {
    return static_cast<int8_t>(raw_instruction >> 15 & FIVE_BIT_MASK);
}

int8_t RVDisassembler::get_rs2(const int32_t raw_instruction) const {
    return static_cast<int8_t>(raw_instruction >> 20 & FIVE_BIT_MASK);
}

int32_t RVDisassembler::get_i_type_imm(const int32_t raw_instruction) const {
    return raw_instruction >> 20;
}

int32_t RVDisassembler::get_s_type_imm(const int32_t raw_instruction) const {
    const int32_t lower = raw_instruction >> 7 & FIVE_BIT_MASK;
    const int32_t upper = raw_instruction >> 25 & SEVEN_BIT_MASK;
    return size_imm(upper << 5 | lower, 12);
}

int32_t RVDisassembler::get_b_type_imm(const int32_t raw_instruction) const {
    const int32_t one_four = raw_instruction >> 8 & 0xF;
    const int32_t five_ten = raw_instruction >> 25 & 0x3F;
    const int32_t eleven = raw_instruction >> 7 & 0x1;
    const int32_t twelve = raw_instruction >> 31 & 0x1;
    return size_imm(one_four | five_ten << 4 | eleven << 10 | twelve << 11, 12) << 1;
}

int32_t RVDisassembler::get_u_type_imm(const int32_t raw_instruction) const {
    return raw_instruction >> 12;
}

int32_t RVDisassembler::get_j_type_imm(const int32_t raw_instruction) const {
    const int32_t one_ten = raw_instruction >> 21 & 0x3FF;
    const int32_t eleven = raw_instruction >> 20 & 0x1;
    const int32_t twelve_nineteen = raw_instruction >> 12 & 0xFF;
    const int32_t twenty = raw_instruction >> 31 & 0x1;
    return size_imm(one_ten | eleven << 10 | twelve_nineteen << 11 | twenty << 19, 20) << 1;
}

int32_t RVDisassembler::size_imm(const int32_t n, const int8_t n_bits) const {
    if (n >> (n_bits - 1) & 0x1){
        return n - (0x1 << n_bits);
    }
    return n;
}

std::string RVDisassembler::disassemble_instruction(const int32_t raw_instruction) {
    int8_t opcode = get_opcode(raw_instruction);
    int8_t funct3 = get_funct3(raw_instruction);
    int8_t funct7 = get_funct7(raw_instruction);
    int32_t i_imm = get_i_type_imm(raw_instruction);

    std::tuple<std::string, RVInstructionType, RVInstructionSet> instr;
    if (opcode_funct3_funct7_map.contains({opcode, funct3, funct7})) {
        instr = opcode_funct3_funct7_map.at({opcode, funct3, funct7});
    }else if (opcode_funct3_map.contains({opcode, funct3})) {
        instr = opcode_funct3_map.at({opcode, funct3});
    }else if (opcode_map.contains(opcode)) {
        instr = opcode_map.at(opcode);
    }else if (opcode_funct3_funct12_map.contains({opcode, funct3, i_imm})) {
        instr = opcode_funct3_funct12_map.at({opcode, funct3, i_imm});
    }else {
        return "UNKNOWN INSTRUCTION";
    }

    return make_instruction(std::get<0>(instr), std::get<1>(instr), std::get<2>(instr), raw_instruction)->emit();
}

std::unique_ptr<RVInstruction> RVDisassembler::make_instruction(const std::string& instruction_name,
                                                                const RVInstructionType instruction_type,
                                                                const RVInstructionSet instruction_set,
                                                                const int32_t raw_instruction) {
    switch (instruction_type) {
        case RVInstructionType::RTYPE:
            return std::make_unique<RType>(
                instruction_name,
                instruction_set,
                register_map[get_rd(raw_instruction)],
                register_map[get_rs1(raw_instruction)],
                register_map[get_rs2(raw_instruction)]
            );
        case RVInstructionType::ITYPE:
            return std::make_unique<IType>(
                instruction_name,
                instruction_set,
                register_map[get_rd(raw_instruction)],
                register_map[get_rs1(raw_instruction)],
                std::to_string(get_i_type_imm(raw_instruction)),
                instruction_name.starts_with('l') || instruction_name.starts_with('j')
            );
        case RVInstructionType::STYPE:
            return std::make_unique<SType>(
                instruction_name,
                instruction_set,
                register_map[get_rs1(raw_instruction)],
                register_map[get_rs2(raw_instruction)],
                std::to_string(get_s_type_imm(raw_instruction))
            );
        case RVInstructionType::BTYPE:
            return std::make_unique<BType>(
                instruction_name,
                instruction_set,
                register_map[get_rs1(raw_instruction)],
                register_map[get_rs2(raw_instruction)],
                std::to_string(get_b_type_imm(raw_instruction))
            );
        case RVInstructionType::UTYPE:
            return std::make_unique<UType>(
                instruction_name,
                instruction_set,
                register_map[get_rd(raw_instruction)],
                std::to_string(get_u_type_imm(raw_instruction))
            );
        case RVInstructionType::JTYPE:
            return std::make_unique<JType>(
                instruction_name,
                instruction_set,
                register_map[get_rd(raw_instruction)],
                std::to_string(get_j_type_imm(raw_instruction))
            );
        case RVInstructionType::SYSTEM:
            return std::make_unique<SystemType>(instruction_name, instruction_set);
        default:
            throw std::runtime_error("Unknown instruction type.");
    }
}

std::string RVDisassembler::disassemble_text(const std::vector<int32_t>& raw_instructions) {
    int32_t start = 0;
    std::string disassembled_text = "Disassembly of text\n";

    if (raw_instructions.empty()) {
        return disassembled_text + "...\n";
    }

    for (const auto& raw_instruction : raw_instructions) {
        if (raw_instruction == 0) {
            start += 4;
            continue;
        }

        disassembled_text += std::format("{:<15}{:<15}{}\n",
            StringUtil::formatted_hex(start),
            StringUtil::formatted_hex(raw_instruction),
            disassemble_instruction(raw_instruction)
        );

        start += 4;
    }
    return disassembled_text;
}

std::string RVDisassembler::disassemble_data(const std::vector<uint8_t> &raw_data, const std::string& section_name) const {
    std::string disassembled_text = "Disassembly of " + section_name + "\n";
    if (raw_data.empty()) {
        return disassembled_text + "...\n";
    }

    for (const auto& data : raw_data) {
        disassembled_text += std::format(".byte {}\n", StringUtil::formatted_hex(data));
    }
    return disassembled_text;
}
