/*
 * mnfl94_runtime.c — title-side runtime shims.
 *
 * genesis_stop_until_interrupt(): the framework code generator emits a call
 * for STOP but no translation unit defines it at this pin. The cartridge has
 * three byte-pairs matching STOP (two are data; one may be code), so keep the
 * shim: park the guest fiber for one VBlank service, matching the contract in
 * genesis_runtime.h, and leave the framework checkout unmodified.
 */
#include "genesis_runtime.h"

#include <stdint.h>

void genesis_stop_until_interrupt(uint16_t sr_imm)
{
    (void)sr_imm;
    glue_yield_for_vblank();
}
