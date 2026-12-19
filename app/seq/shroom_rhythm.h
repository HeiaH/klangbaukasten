// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
/* Bit 0 is the first attack. Two bars of eighths, or sixteen ARP clock
 * pulses. A stop ends a run of attacks and has no bearing on note-off.
 * See docs/SHROOM-RHYTHM.md for the analysis and the listening examples. */
enum { RH_OFF, RH_23, RH_32, RH_TRES, RH_BOSSA, RH_STOPS, RH_HOOK, RH_REPLY,
       RH_SKIP, RH_BACK, RH_OFFBEAT, RH_BEAT, RH_RUN, RH_PULL23, RH_PULL32,
       RH_KICK, RH_SPACE, RH_ANSWER, RH_FIGURE, RH_COUNT };
static inline unsigned rh_mask(unsigned r)
{
    static const uint16_t cells[] = {
        0xffff, 0x4914, 0x1449, 0x4949, 0x2449, 0x4894, 0x4c96, 0x4230,
        0x5945, 0x4444, 0xaaaa, 0x5555, 0xeccd
    };
    return r < RH_PULL23 ? cells[r] : 0xffffu;
}
static inline unsigned rh_stops(unsigned m) { return m & ~((m >> 1) | (m << 15)) & 0xffffu; }
