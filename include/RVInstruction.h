#pragma once
#include <string>
#include <utility>

enum class RVInstructionSet {
    RV32I,
    RV32M,
    RV64I,
};

enum class RVInstructionType {
    RTYPE,
    ITYPE,
    SYSTEM,
    STYPE,
    BTYPE,
    UTYPE,
    JTYPE
};

class RVInstruction {
public:
    std::string instruction_name;
    RVInstructionSet instruction_set;
    explicit RVInstruction(std::string instruction_name, const RVInstructionSet instruction_set)
        : instruction_name(std::move(instruction_name)), instruction_set(instruction_set) {}
    virtual ~RVInstruction() = default;
    virtual std::string emit() = 0;
    virtual RVInstructionType get_type() = 0;
};

class RType final : public RVInstruction {
public:
    std::string rd, rs1, rs2;
    explicit RType(std::string instruction_name, const RVInstructionSet instruction_set,std::string rd, std::string rs1, std::string rs2)
        : RVInstruction(std::move(instruction_name), instruction_set), rd(std::move(rd)), rs1(std::move(rs1)), rs2(std::move(rs2)) {}
    std::string emit() override;
    RVInstructionType get_type() override;
};

class IType final : public RVInstruction {
public:
    std::string rd, rs1, imm;
    bool contains_off;
    explicit IType(std::string instruction_name, const RVInstructionSet instruction_set, std::string rd, std::string rs1, std::string imm, const bool contains_off)
        : RVInstruction(std::move(instruction_name), instruction_set), rd(std::move(rd)), rs1(std::move(rs1)), imm(std::move(imm)), contains_off(contains_off) {}
    std::string emit() override;
    RVInstructionType get_type() override;
};

class SystemType final : public RVInstruction {
public:
    explicit SystemType(std::string instruction_name, const RVInstructionSet instruction_set)
        : RVInstruction(std::move(instruction_name), instruction_set) {}
    std::string emit() override;
    RVInstructionType get_type() override;
};

class SType final : public RVInstruction {
public:
    std::string rs1, rs2, off;
    explicit SType(std::string instruction_name, const RVInstructionSet instruction_set, std::string rs1, std::string rs2, std::string off)
        : RVInstruction(std::move(instruction_name), instruction_set), rs1(std::move(rs1)), rs2(std::move(rs2)), off(std::move(off)) {}
    std::string emit() override;
    RVInstructionType get_type() override;
};

class BType final : public RVInstruction {
public:
    std::string rs1, rs2, imm;
    explicit BType(std::string instruction_name, const RVInstructionSet instruction_set, std::string rs1, std::string rs2,  std::string imm)
        : RVInstruction(std::move(instruction_name), instruction_set), rs1(std::move(rs1)), rs2(std::move(rs2)), imm(std::move(imm)) {}
    std::string emit() override;
    RVInstructionType get_type() override;
};

class UType final : public RVInstruction {
public:
    std::string rd, imm;
    explicit UType(std::string instruction_name, const RVInstructionSet instruction_set, std::string rd, std::string imm)
        : RVInstruction(std::move(instruction_name), instruction_set), rd(std::move(rd)), imm(std::move(imm)) {}
    std::string emit() override;
    RVInstructionType get_type() override;
};

class JType final : public RVInstruction {
public:
    std::string rd, imm;

    explicit JType(std::string instruction_name, const RVInstructionSet instruction_set, std::string rd, std::string imm)
        : RVInstruction(std::move(instruction_name), instruction_set), rd(std::move(rd)), imm(std::move(imm)) {}

    std::string emit() override;
    RVInstructionType get_type() override;
};




