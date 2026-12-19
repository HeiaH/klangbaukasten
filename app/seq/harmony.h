// SPDX-License-Identifier: MPL-2.0
#pragma once
#include <stdint.h>
#include "pattern.h"

/* HC01 stores the count followed by count four-byte records. IDs are append-only. */
enum { HM_SLOTS = 8, HM_COLORS = 6, HM_TIMES = 4, HM_BRIDGE = 19, HM_MOVES = 35, HM_GROUPS = 11 };
typedef struct {
    uint8_t move, root, color, time;
    /* Low nibble = W9. Nonzero nibbles are degrees 1..8, zero skips a key.
     * With no degrees this remains a stock HC01 move. */
    uint32_t degrees;
} hm_block_t;
_Static_assert(sizeof(hm_block_t)==8, "HC02 layout");
static inline uint32_t hm_upper(uint32_t notes)
{
    return notes + (notes>>24 ? 0x0c0c0c0cu : 0x000c0c0cu);
}
typedef struct { hm_block_t block[HM_SLOTS]; uint8_t count; } hm_chain_t;
typedef struct {
    uint8_t group, minor, count;
    uint8_t at;
} hm_move_t;
extern const hm_move_t hm_moves[];
extern const char hm_titles[];
extern const char *const hm_style[HM_GROUPS];
extern const char *const hm_suffix[];
uint8_t hm_chord(hm_block_t block, unsigned index);
uint32_t hm_voicing(uint8_t chord, uint32_t prev, int voice);
static inline int hm_valid(hm_block_t b)
{
    for (uint32_t d=b.degrees;d;d>>=4) if ((d&15)>8) return 0;
    return b.move < HM_MOVES && b.root < 12 && b.color < HM_COLORS && b.time < HM_TIMES;
}
/* HB01 follows HC01. Fixed IDs for the project file. */
enum { HV_AUTO, HV_CLOSE, HV_OPEN, HV_DROP2, HV_INV1, HV_INV2, HV_COUNT };
enum { HL_KEEP, HL_FIRST, HL_CHAIN=HM_SLOTS+1, HL_STOP };
typedef struct { uint8_t bass, voice, link[NSCENE]; } hm_band_t;
enum { HM_IDLE, HM_MOVE, HM_CHAIN, HM_PREVIEW, HM_OFF, HM_PATCH };
typedef struct {
    /* UI publishes a snapshot under plat_lock. Audio owns the running copy. */
    const hm_block_t *local;   /* project-owned. Copied at a downbeat, never followed mid-chord */
    uint8_t from_scene;
    hm_chain_t queued, run, bank;
    hm_band_t band;
    uint8_t scene_pending, bass_track, bass_note;
    volatile uint8_t tension, resolve;
    volatile uint8_t request, active, slot, pos, chord, out, audition;
    volatile uint32_t word;
    volatile uint32_t ref; /* silent Builder / Live reference, never serialized */
    uint32_t sounding, remaining, prior;
    uint8_t track, left;
    /* Volatile performance layer. Degrees 1..8, cue 9 returns to the score.
     * Snapshot the actual chord too: a scene can change key during a hold. */
    volatile uint8_t live, cue, held_chord, cue_chord;
    uint8_t score;
} hm_state_t;
