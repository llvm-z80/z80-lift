// Declarations of the semantics functions in Z80/ and SM83/, which give them
// the C names the lifter looks them up by.

#ifndef Z80CORE_SEMANTICS_DECLARATIONS_H
#define Z80CORE_SEMANTICS_DECLARATIONS_H

#include "z80core/State.h"

extern "C" {
#define INST(Name, Kind)                                                       \
  void z80_##Name(z80core::State *, uint8_t *, unsigned, unsigned, unsigned);
#include "Z80/Insns.def"
#define INST(Name, Kind)                                                       \
  void sm83_##Name(z80core::State *, uint8_t *, unsigned, unsigned, unsigned);
#include "SM83/Insns.def"

unsigned z80core_get_pc(z80core::State *S);
void z80core_set_pc(z80core::State *S, unsigned PC);
unsigned z80core_get_sp(z80core::State *S);
bool z80core_tick(z80core::State *S, unsigned N);
}

#endif // Z80CORE_SEMANTICS_DECLARATIONS_H
