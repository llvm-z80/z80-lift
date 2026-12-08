// The numbers Z80 instructions name registers and operations by, shared by
// the decoder and the semantics. Each matches the field of the opcode byte it
// is read from, so the decoder can pass the field through.

#ifndef Z80CORE_Z80_SELECTORS_H
#define Z80CORE_Z80_SELECTORS_H

namespace z80core::z80 {

/// An 8-bit operand: a register, (HL), or (IX+d) and (IY+d).
enum R8 { B, C, D, E, H, L, MHL, A, IXH, IXL, IYH, IYL, MIX, MIY };
/// A 16-bit register.
enum R16 { BC, DE, HL, SP, AF, IX, IY };
/// The operation of an 8-bit ALU instruction.
enum Alu { ADD, ADC, SUB, SBC, AND, XOR, OR, CP };
/// The operation of a CB-prefixed rotate or shift.
enum Rot { RLC, RRC, RL, RR, SLA, SRA, SLL, SRL };

} // namespace z80core::z80

#endif // Z80CORE_Z80_SELECTORS_H
