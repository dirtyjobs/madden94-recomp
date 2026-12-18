/*
 * mnfl94_spec.c — GameSpec for Madden NFL '94 (Electronic Arts, 1993),
 * USA/Europe NTSC, 2 MB. One TU per title defines `const GameSpec g_game_spec`.
 *
 * ROM layout: flat 2 MB at $000000-$1FFFFF, identity-mapped, no bank switching.
 *   EntryPoint       = $000200  (reset PC from vector 1)
 *   VInt (VBlank ISR)= $024A80  (vector 30, level 6), a trampoline:
 *                      addq.l #1,$FFE8E2 ; move.l $FFE8DE.w,-(a7) ; rts
 *                      It bumps the frame counter and jumps to the handler
 *                      pointer kept at $FFE8DE (always $022392 in this cart).
 *   HInt (HBlank ISR)= $02240C  (vector 28): plain RTE, H-int disabled.
 *
 * call_vblank performs the trampoline's work in C (counter + dispatch to the
 * address the cartridge holds in RAM) so the generated `rts` inside a
 * move-to-stack trampoline is never asked to be a C return.
 */
#include "game_spec.h"
#include "genesis_runtime.h"

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

static void mnfl94_call_entry_point(void) { recomp_call_addr(0x000200u); }

static void mnfl94_call_vblank(void)
{
    { static unsigned long long _vb_n = 0; ++_vb_n;
      extern uint32_t g_rdb_current_func; extern uint64_t g_native_insn_count;
      
      static unsigned long long _vb_last = 0;
      if (getenv("MNFL_TRACE_VB") && _vb_n <= 420) {
          extern unsigned crash_report_recent_blocks(uint32_t *, unsigned, uint32_t *);
          uint32_t blk[48], tot = 0;
          unsigned nb = crash_report_recent_blocks(blk, 48, &tot);
          fprintf(stderr, "[VB] n=%llu PC=%06X A7=%06X D0=%08X D4=%08X D6=%04X SR=%04X ins=%llu trail=",
                  _vb_n, (unsigned)(g_cpu.PC & 0xFFFFFFu),
                  (unsigned)(g_cpu.A[7] & 0xFFFFFFu), (unsigned)g_cpu.D[0], (unsigned)g_cpu.D[4],
                  (unsigned)(g_cpu.D[6] & 0xFFFFu), (unsigned)(g_cpu.SR & 0xFFFF),
                  g_native_insn_count - _vb_last);
          for (unsigned _i = 0; _i < nb; _i++) fprintf(stderr, "%s%06X", _i ? " " : "", blk[_i]);
          fprintf(stderr, "\n");
      }
      _vb_last = g_native_insn_count; }
    m68k_write32(0x00FFE8E2u, m68k_read32(0x00FFE8E2u) + 1u);
    uint32_t h = m68k_read32(0x00FFE8DEu) & 0x00FFFFFFu;
    if (h >= 0x000200u && h < 0x00200000u)
        recomp_call_addr(h);
}

static void mnfl94_call_hblank(void) { recomp_call_addr(0x02240Cu); }

const GameSpec g_game_spec = {
    .video                   = NULL,
    .video_default           = NULL,
    .logical_players         = 2,
    .load_settings           = NULL,
    .mods                    = NULL,
    .netplay_allowed         = NULL,
    .state_unavailable_reason = NULL,
    .state_build_id          = NULL,
    .state_size              = NULL,
    .state_save              = NULL,
    .state_load              = NULL,
    .state_at_boundary       = NULL,
    .state_boundary_at_frame_end = 0,

    .display_name            = "Madden NFL 94",
    .short_name              = "MNFL94",
    .boxart                  = NULL,

    /* no-intro (USA, Europe) good dump: CRC32 D14B811B, 2 MB. */
    .expected_rom_crc32      = 0xD14B811Bu,
    .expected_rom_size       = 0x200000u,
    .rom_aliases             = NULL,
    .num_rom_aliases         = 0,

    .z80_step                = NULL,   /* counted interpreter fallback */

    .sram_start              = 0,
    .sram_end                = 0,
    .sram_legacy_size        = 0,
    .sram_filename           = NULL,
    .sram_loaded             = NULL,
    .sram_flushed            = NULL,
    .feedback_context        = NULL,

    .call_entry_point        = mnfl94_call_entry_point,
    .call_vblank             = mnfl94_call_vblank,
    .call_hblank             = mnfl94_call_hblank,

    .call_periodic           = NULL,
    .on_post_reset           = NULL,
    .on_state_loaded         = NULL,
    .on_frame_pre            = NULL,
    .on_frame_post           = NULL,
    .on_hblank               = NULL,

    .handle_arg              = NULL,
    .arg_usage               = NULL,
    .dispatch_override       = NULL,
    .instruction_hook        = NULL,

    .fill_frame_record       = NULL,
    .frame_record_version    = 0u,

    .commands                = NULL,
    .command_count           = 0,
};
