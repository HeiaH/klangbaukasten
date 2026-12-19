/* SPDX-License-Identifier: MPL-2.0 */
/* KlangBaukasten OS — Shared musical state, tables & DSP interface */
#pragma once
#include <stdint.h>

#define KB_MAGIC 0x4B423031u /* "KB01" */

enum {
    M_HOME = 0, M_SEQ, M_ARP, M_EDIT, M_FX, M_GLO, M_ENV, M_LFO, N_MODES
};

enum {
    KB_N_GENRES = 6,
    KB_N_MOODS  = 4,
    KB_N_PROGS  = 5,
    KB_N_SECS   = 6,
    KB_N_TRANS  = 4,
    KB_N_ARPS   = 6,
    KB_N_SLOTS  = 16
};

typedef struct {
    uint8_t used;   /* 0 = empty, 1 = active */
    uint8_t sec;    /* 0..5: Verse, Build, Drop, Chorus, Interlude, Break */
    uint8_t prog;   /* 0..4: Chord progression template */
    uint8_t trans;  /* 0..3: Riser, Space-Wash, Tape-Stop, Drum-Roll */
} kb_slot_t;

typedef struct {
    uint32_t magic;
    uint8_t genre;          /* 0..5 */
    uint8_t mood;           /* 0..3 */
    uint8_t root;           /* 0..11 (C..B) */
    int8_t  oct;            /* -2..+2 */
    uint8_t bpm;            /* 68..160 */
    uint8_t groove;         /* 0..2 */
    uint8_t arp_on;         /* 0..1 */
    uint8_t arp_pat;        /* 0..5 */
    uint8_t arp_div;        /* 0=1/4, 1=1/8, 2=1/16 */
    uint8_t arp_octs;       /* 1..2 */
    uint8_t arp_gate;       /* 20..100 */
    uint8_t chain_play;     /* 1=Song chain, 0=Live trigger loop */
    uint8_t prog_idx;       /* 0..4 */
    uint8_t stamp_sec;      /* 0..5 */
    uint8_t stamp_trans;    /* 0..3 */
    uint8_t cur_slot;       /* 0..15 */
    uint8_t track_vol[4];   /* 0..100 */
    uint8_t fx_filter;      /* 8..100 */
    uint8_t fx_space;       /* 0..100 */
    uint8_t fx_delay;       /* 0..100 */
    uint8_t fx_drive;       /* 0..100 */
    uint8_t env_decay;      /* 10..100 */
    uint8_t env_tone;       /* 10..100 */
    uint8_t env_thick;      /* 10..100 */
    uint8_t env_space;      /* 0..100 */
    uint8_t lfo_swing;      /* 0..42 */
    uint8_t lfo_wobble;     /* 0..100 */
    uint8_t lfo_weave;      /* 0..100 */
    uint8_t lfo_var;        /* 0..100 */
    uint16_t drum_bits[4];  /* 4 lanes x 16 steps */
    int8_t  bass_off[16];   /* -1 = rest, >=0 semitone offset above chord root */
    kb_slot_t slots[KB_N_SLOTS];
} kb_song_t;

/* Live runtime state shared safely between main loop and audio render */
typedef struct {
    volatile uint8_t playing;
    volatile uint8_t recording;
    volatile uint8_t step;          /* 0..15 */
    volatile uint8_t bar;           /* 0..3 */
    volatile uint8_t arp_step;
    volatile int8_t  queued_slot;   /* -1 = none, 0..15 */
    volatile int8_t  held_chord;    /* -1 = auto progression, 0..6 = live 1-finger chord */
    volatile uint8_t latched_chord; /* 0..6 */
    volatile uint16_t punch_mask;   /* bits 0..10: momentary black keys on HOME/FX */
    volatile uint8_t macro_active;  /* 0 = none, 1..4 = trans+1 */
    volatile uint8_t macro_prog;    /* 0..100 */
    volatile uint8_t pressure_mod;  /* 0..127 live poly-aftertouch brightness */
    volatile int8_t  live_note_req; /* >=0 triggers live lead note */
    volatile uint8_t live_note_vel;
    volatile uint8_t live_note_trk; /* 0..3 */
    volatile uint8_t jingle_req;    /* 1 = play short genre/confirm chord */
    volatile uint8_t drum_aud_req;  /* 0 = none, 1..4 = lane+1 */
    volatile uint8_t chord_aud_req; /* 0 = none, 1..7 = degree+1 */
    int8_t scope[64];               /* live audio waveform for 240x240 TFT */
} kb_rt_t;

typedef struct {
    uint8_t bpm;
    uint8_t swing;
    uint8_t bass_wave;   /* 0 sine, 1 tri, 2 saw, 3 square */
    uint8_t chord_wave;
    uint8_t lead_wave;
    uint16_t kick_hz;
    uint8_t kick_dec_ms;
    uint16_t snare_hz;
    uint8_t hat_dec_ms;
    uint16_t drums[3][4];
    int8_t bass[3][16];
} kb_genre_t;

typedef struct {
    uint8_t drums;   /* 0..100 */
    uint8_t bass;
    uint8_t chords;
    uint8_t lead;
    uint8_t riser;   /* 1 for BUILD */
} kb_sec_def_t;

extern kb_song_t kb_song;
extern kb_rt_t kb_rt;
extern const kb_genre_t KB_GENRES[KB_N_GENRES];
extern const uint8_t KB_MOODS[KB_N_MOODS][7];
extern const uint8_t KB_PROGS[KB_N_PROGS][4];
extern const kb_sec_def_t KB_SECS[KB_N_SECS];

void kb_song_defaults(void);
void kb_apply_genre(uint8_t genre_idx, uint8_t groove_idx);
int32_t kb_scale_midi(int32_t deg, int32_t base_midi);
void kb_dsp_init(void);
void kb_dsp_panic(void);
void kb_dsp_render(int32_t *lr, uint32_t n, uint32_t master_q12);
void kb_dsp_midi_note(int32_t note, uint8_t vel);
