// The numbers SM83 instructions name registers and operations by, shared by
// the decoder and the semantics. Each matches the field of the opcode byte it
// is read from, so the decoder can pass the field through.

#ifndef Z80CORE_SM83_SELECTORS_H
#define Z80CORE_SM83_SELECTORS_H

namespace z80core::sm83 {

/// An 8-bit operand: a register or (HL).
enum R8 { B, C, D, E, H, L, MHL, A };
/// A 16-bit register.
enum R16 { BC, DE, HL, SP, AF };
/// The operation of an 8-bit ALU instruction.
enum Alu { ADD, ADC, SUB, SBC, AND, XOR, OR, CP };
/// The operation of a CB-prefixed rotate or shift.
enum Rot { RLC, RRC, RL, RR, SLA, SRA, SWAP, SRL };

} // namespace z80core::sm83

#endif // Z80CORE_SM83_SELECTORS_H
