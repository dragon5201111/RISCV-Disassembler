#include "RVInstruction.h"
#include <format>

std::string RType::emit() {
    return std::format("{} {}, {}, {}", instruction_name, rd, rs1, rs2);
}

RVInstructionType RType::get_type() {
    return RVInstructionType::RTYPE;
}

std::string IType::emit() {
    if (contains_off) {
        return std::format("{} {}, {}({})", instruction_name, rd, imm, rs1);
    }
    return std::format("{} {}, {}, {}", instruction_name, rd, rs1, imm);
}

RVInstructionType IType::get_type() {
    return RVInstructionType::ITYPE;
}

std::string SystemType::emit() {
    return instruction_name;
}

RVInstructionType SystemType::get_type() {
    return RVInstructionType::SYSTEM;
}

std::string SType::emit() {
    return std::format("{} {}, {}({})", instruction_name, rs2, off, rs1);
}

RVInstructionType SType::get_type() {
    return RVInstructionType::STYPE;
}

std::string UType::emit() {
    return std::format("{} {}, {}", instruction_name, rd, imm);
}


std::string BType::emit() {
    return std::format("{} {}, {}, {}", instruction_name, rs1, rs2, imm);
}

RVInstructionType BType::get_type() {
    return RVInstructionType::BTYPE;
}

RVInstructionType UType::get_type() {
    return RVInstructionType::UTYPE;
}


std::string JType::emit() {
    return std::format("{} {}, {}", instruction_name, rd, imm);
}

RVInstructionType JType::get_type() {
    return RVInstructionType::JTYPE;
}
