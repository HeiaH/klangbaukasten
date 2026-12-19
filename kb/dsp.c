/* SPDX-License-Identifier: MPL-2.0 */
/* KlangBaukasten OS — Real-Time 44.1 kHz Stereo DSP Engine (-O2, zero double)
 * 4 tracks: Drums (Kick/Snare/Hat/Perc) + FM/VA Bass + 4-Voice Voice-Led Chords/Arp + FM Lead
 * + SVF Lowpass/Highpass Master Filter + Tempo Stereo Delay/Wash + Automated Macro Throws. */
#include <stdint.h>
#include "plat.h"
#include "fastmath.h"
#include "kb_state.h"

kb_song_t kb_song;
kb_rt_t kb_rt;

const kb_genre_t KB_GENRES[KB_N_GENRES] = {
    /* 0: Electro / House (Robot) */
    { 124, 8, 2, 1, 3, 158, 23, 230, 45,
      { { 0x1111u, 0x1010u, 0x4444u, 0x4080u },
        { 0x1911u, 0x9010u, 0xDDDDu, 0x1010u },
        { 0x4149u, 0x1010u, 0xE666u, 0x2404u } },
      { {  0,-1, 0,-1, -1, 0,-1, 0,  0,-1, 7,-1, -1, 0,-1, 5 },
        {  0, 0,-1, 0, -1, 0, 7,-1,  0, 0,-1, 5, -1, 0, 3,-1 },
        { -1,-1, 0,-1, -1,-1, 0,-1, -1,-1, 0, 7, -1,-1, 5,-1 } } },
    /* 1: Lo-Fi / Hip-Hop (Skate) */
    { 88, 24, 0, 0, 1, 112, 30, 175, 35,
      { { 0x0481u, 0x1010u, 0xD555u, 0x8000u },
        { 0x0241u, 0x1010u, 0x4545u, 0x0808u },
        { 0x0501u, 0x1090u, 0x4444u, 0x0200u } },
      { {  0,-1,-1,-1, -1,-1,-1, 0, -1,-1, 5,-1, -1,-1, 3,-1 },
        {  0,-1,-1, 0, -1,-1, 7,-1,  0,-1,-1,-1,  5,-1,-1,-1 },
        { -1,-1,-1,-1, -1, 0,-1,-1,  3,-1,-1,-1,  5,-1, 7,-1 } } },
    /* 2: Techno / Trance (Rocket) */
    { 136, 0, 2, 2, 2, 190, 21, 265, 55,
      { { 0x1111u, 0x0000u, 0x4444u, 0xAAAAu },
        { 0x5111u, 0x1010u, 0xFFFFu, 0x2848u },
        { 0x1111u, 0x9010u, 0xCCCCu, 0x4949u } },
      { { -1, 0, 0, 0, -1, 0, 0, 0, -1, 0, 0, 7, -1, 0, 0, 5 },
        {  0, 0,12, 0,  0, 0,12, 0,  0, 0,12, 0,  0, 7, 5, 0 },
        {  0,-1, 0, 0, -1, 0, 7, 0,  0,-1, 0, 0, -1, 5, 3, 0 } } },
    /* 3: Funk / Pop (Palm) */
    { 112, 16, 3, 1, 1, 145, 18, 245, 30,
      { { 0x0481u, 0x1010u, 0x75D5u, 0x5010u },
        { 0x4149u, 0x1010u, 0x7777u, 0x8484u },
        { 0x1111u, 0x1010u, 0xC444u, 0x2808u } },
      { {  0,-1,12,-1, -1, 0,-1, 7,  0,-1,12, 0, -1, 5, 7,-1 },
        {  0, 0,-1, 7, -1, 5, 0,-1,  0, 0,-1,12, -1,10, 7,-1 },
        {  0,-1,-1, 0, 12,-1, 7,-1,  0,-1, 5,-1,  7,-1,12,-1 } } },
    /* 4: Arcade / 8-Bit (Alien) */
    { 140, 0, 3, 3, 3, 215, 14, 380, 25,
      { { 0x4141u, 0x1010u, 0x5555u, 0xC888u },
        { 0x4505u, 0x9010u, 0xFBBBu, 0x1010u },
        { 0x5111u, 0x4444u, 0xFDBDu, 0xA222u } },
      { {  0,12, 0,12,  0,12, 7,12,  0,12, 0,12,  5,12, 7,12 },
        {  0,-1, 0, 7,  0,-1,12, 7,  0,-1, 0, 5,  3,-1, 7,-1 },
        {  0, 0, 7, 7, 12,12, 7, 7,  0, 0, 5, 5,  7, 7,10,10 } } },
    /* 5: Dream / Ambient (Galaxy) */
    { 78, 12, 0, 0, 0, 92, 35, 145, 70,
      { { 0x0401u, 0x1000u, 0x8404u, 0x0010u },
        { 0x0101u, 0x4040u, 0x1249u, 0x8080u },
        { 0x0000u, 0x0000u, 0x0808u, 0x4040u } },
      { {  0,-1,-1,-1, -1,-1,-1,-1,  7,-1,-1,-1, -1,-1,-1,-1 },
        {  0,-1,-1,-1, -1,-1, 5,-1, -1,-1,-1,-1,  7,-1,-1,-1 },
        {  0,-1,-1,-1,  7,-1,-1,-1, 12,-1,-1,-1,  7,-1,-1,-1 } } }
};

const uint8_t KB_MOODS[KB_N_MOODS][7] = {
    { 0, 2, 4, 5, 7, 9, 11 },  /* Sun: Major */
    { 0, 2, 3, 5, 7, 8, 10 },  /* Moon: Minor */
    { 0, 2, 3, 5, 7, 9, 10 },  /* Compass: Dorian */
    { 0, 2, 4, 7, 9, 12, 14 }  /* Sparkle: Pentatonic */
};

const uint8_t KB_PROGS[KB_N_PROGS][4] = {
    { 0, 4, 5, 3 }, /* Hero: I-V-vi-IV */
    { 5, 3, 0, 4 }, /* Night: vi-IV-I-V */
    { 0, 5, 2, 6 }, /* Dance: i-VI-III-VII */
    { 3, 4, 2, 5 }, /* Dream: IV-V-iii-vi */
    { 0, 0, 5, 4 }  /* Tension: i-i-VI-V */
};

const kb_sec_def_t KB_SECS[KB_N_SECS] = {
    { 72, 100,  72,   0, 0 }, /* 0: Verse */
    { 86,  65, 100,  48, 1 }, /* 1: Build (auto riser!) */
    {100, 100, 100, 100, 0 }, /* 2: Drop */
    { 92,  92, 100,  95, 0 }, /* 3: Chorus */
    { 25,  45, 100,  60, 0 }, /* 4: Interlude */
    { 18,   0,  65,   0, 0 }  /* 5: Break */
};

int32_t kb_scale_midi(int32_t deg, int32_t base_midi)
{
    int32_t oct = 0;
    int32_t idx = deg;
    while (idx < 0) { idx += 7; oct--; }
    while (idx >= 7) { idx -= 7; oct++; }
    return base_midi + (int32_t)kb_song.root + (int32_t)KB_MOODS[kb_song.mood][idx]
         + (oct + (int32_t)kb_song.oct) * 12;
}

void kb_apply_genre(uint8_t genre_idx, uint8_t groove_idx)
{
    uint32_t i;
    const kb_genre_t *g;
    kb_song.genre = genre_idx % KB_N_GENRES;
    kb_song.groove = groove_idx % 3u;
    g = &KB_GENRES[kb_song.genre];
    kb_song.bpm = g->bpm;
    kb_song.lfo_swing = g->swing;
    for (i = 0; i < 4u; i++)
        kb_song.drum_bits[i] = g->drums[kb_song.groove][i];
    for (i = 0; i < 16u; i++)
        kb_song.bass_off[i] = g->bass[kb_song.groove][i];
}

void kb_song_defaults(void)
{
    static const kb_slot_t init_slots[8] = {
        {1, 0, 0, 0}, {1, 1, 0, 0}, {1, 2, 0, 3}, {1, 3, 1, 1},
        {1, 5, 1, 2}, {1, 1, 2, 0}, {1, 2, 2, 3}, {1, 4, 3, 1}
    };
    uint32_t i;
    kb_song.magic = KB_MAGIC;
    kb_song.mood = 0;
    kb_song.root = 0;
    kb_song.oct = 0;
    kb_song.arp_on = 1;
    kb_song.arp_pat = 2; /* mountain */
    kb_song.arp_div = 1; /* 1/8 */
    kb_song.arp_octs = 1;
    kb_song.arp_gate = 65;
    kb_song.chain_play = 1;
    kb_song.prog_idx = 0;
    kb_song.stamp_sec = 2;
    kb_song.stamp_trans = 0;
    kb_song.cur_slot = 0;
    kb_song.track_vol[0] = 88;
    kb_song.track_vol[1] = 82;
    kb_song.track_vol[2] = 75;
    kb_song.track_vol[3] = 78;
    kb_song.fx_filter = 88;
    kb_song.fx_space = 30;
    kb_song.fx_delay = 28;
    kb_song.fx_drive = 15;
    kb_song.env_decay = 56;
    kb_song.env_tone = 62;
    kb_song.env_thick = 50;
    kb_song.env_space = 32;
    kb_song.lfo_wobble = 22;
    kb_song.lfo_weave = 30;
    kb_song.lfo_var = 25;
    for (i = 0; i < KB_N_SLOTS; i++) {
        if (i < 8u)
            kb_song.slots[i] = init_slots[i];
        else {
            kb_song.slots[i].used = 0;
            kb_song.slots[i].sec = 0;
            kb_song.slots[i].prog = 0;
            kb_song.slots[i].trans = 0;
        }
    }
    kb_apply_genre(0, 0);
}

/* ------------------------------------------------------------------- DSP --- */
#define SR 44100.0f
#define N_VOICES 8u
#define DELAY_LEN 16384u /* ~371 ms stereo delay buffer in .pool SRAM (64 KB int16 L+R) */

typedef struct {
    float ph, mph, inc, env, dec, vol, fm, pan;
    uint8_t wave, active, track;
} voice_t;

typedef struct {
    float ph, env, penv, freq, p_start, dec, vol;
    uint8_t kind, active;
} drum_t;

static voice_t voices[N_VOICES];
static drum_t drums[4];
static int16_t delay_l[DELAY_LEN] PLAT_POOL;
static int16_t delay_r[DELAY_LEN] PLAT_POOL;
static uint32_t delay_wr;
static uint32_t lfsr = 0x12345678u;
static float riser_env, riser_hp;
static float svf_lp_l, svf_bp_l, svf_lp_r, svf_bp_r;
static float hp_z_l, hp_z_r, hp_prev_l, hp_prev_r;
static float gain_now;
static uint32_t step_samp_acc;
static uint8_t last_voicing[4];
static uint8_t last_voicing_ok;

static inline float fast_noise(void)
{
    uint32_t x = lfsr;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    lfsr = x;
    return (float)((int32_t)(x >> 16) - 32768) * (1.0f / 32768.0f);
}

static inline float osc_shape(uint8_t wave, float ph, float mod)
{
    float p = ph + mod;
    p -= fm_floorf(p);
    if (wave == 0u) return fm_sin_turns(p);
    if (wave == 1u) return 4.0f * fm_fabsf(p - 0.5f) - 1.0f;
    if (wave == 2u) return 2.0f * p - 1.0f;
    return p < 0.5f ? 0.85f : -0.85f;
}

static void start_drum(uint8_t lane, float vol, float pitch_m)
{
    const kb_genre_t *g = &KB_GENRES[kb_song.genre];
    drum_t *d = &drums[lane & 3u];
    d->kind = lane & 3u;
    d->active = 1;
    d->ph = 0.0f;
    d->env = 1.0f;
    d->penv = 1.0f;
    d->vol = vol * ((float)kb_song.track_vol[0] * 0.01f);
    if (lane == 0u) {
        d->p_start = (float)g->kick_hz * pitch_m;
        d->freq = 44.0f * pitch_m;
        d->dec = 1.0f - 1.0f / (SR * ((float)g->kick_dec_ms * 0.0085f));
    } else if (lane == 1u) {
        d->p_start = (float)g->snare_hz * pitch_m;
        d->freq = 95.0f;
        d->dec = 1.0f - 1.0f / (SR * 0.075f);
    } else if (lane == 2u) {
        d->p_start = 0.0f;
        d->freq = 0.0f;
        d->dec = 1.0f - 1.0f / (SR * ((float)g->hat_dec_ms * 0.0011f));
    } else {
        d->p_start = 660.0f * pitch_m;
        d->freq = 320.0f;
        d->dec = 1.0f - 1.0f / (SR * 0.045f);
    }
}

static void start_voice(int32_t midi, uint8_t trk, float dur_s, float vol, float fm_boost)
{
    const kb_genre_t *g = &KB_GENRES[kb_song.genre];
    uint32_t slot = 0, i;
    float min_e = 9.0f;
    voice_t *v;
    float hz;
    if (midi < 24) midi = 24;
    if (midi > 108) midi = 108;
    if (trk == 1u) {
        slot = 0u; /* monophonic punchy bass */
    } else {
        for (i = 1u; i < N_VOICES; i++) {
            if (!voices[i].active) { slot = i; break; }
            if (voices[i].env < min_e) { min_e = voices[i].env; slot = i; }
        }
    }
    v = &voices[slot];
    hz = 440.0f * fm_exp2f((float)(midi - 69) * (1.0f / 12.0f));
    v->active = 1;
    v->track = trk;
    v->wave = trk == 1u ? g->bass_wave : trk == 2u ? g->chord_wave : g->lead_wave;
    v->ph = 0.0f;
    v->mph = 0.0f;
    v->inc = hz / SR;
    v->env = 1.0f;
    v->dec = 1.0f - 1.0f / (SR * fm_maxf(0.035f, dur_s * (0.55f + (float)kb_song.env_decay * 0.0085f)));
    v->vol = vol * ((float)kb_song.track_vol[trk] * 0.01f) * (trk == 1u ? 0.34f : trk == 2u ? 0.16f : 0.24f);
    v->fm = (0.04f + (float)kb_song.env_tone * 0.0022f + fm_boost * 0.18f
             + (float)kb_rt.pressure_mod * 0.0016f);
    v->pan = trk == 1u ? 0.0f : (slot & 1u) ? -0.24f : 0.24f;
}

static void build_voiced_chord(int32_t deg, int32_t base, int tension, int32_t out[4], uint8_t *cnt)
{
    int32_t i;
    out[0] = kb_scale_midi(deg, base);
    out[1] = kb_scale_midi(deg + (tension ? 3 : 2), base);
    out[2] = kb_scale_midi(deg + 4, base);
    *cnt = 3u;
    if (tension) { out[3] = kb_scale_midi(deg + 6, base); *cnt = 4u; }
    /* Gentle voice-leading octave fold into comfortable range [52..78] */
    if (last_voicing_ok) {
        int32_t center = ((int32_t)last_voicing[0] + (int32_t)last_voicing[1] + (int32_t)last_voicing[2]) / 3;
        for (i = 0; i < (int32_t)*cnt; i++) {
            while (out[i] - center > 7 && out[i] >= 64) out[i] -= 12;
            while (center - out[i] > 7 && out[i] <= 66) out[i] += 12;
        }
    }
    for (i = 0; i < (int32_t)*cnt; i++)
        last_voicing[i] = (uint8_t)out[i];
    last_voicing_ok = 1;
}

static const kb_slot_t *cur_slot_ptr(void)
{
    static const kb_slot_t fallback = {1, 0, 0, 0};
    const kb_slot_t *sl = &kb_song.slots[kb_song.cur_slot & 15u];
    return sl->used ? sl : &fallback;
}

static void seq_step(void)
{
    const kb_slot_t *sl = cur_slot_ptr();
    const kb_sec_def_t *sec = &KB_SECS[sl->sec % KB_N_SECS];
    uint16_t punch = kb_rt.punch_mask;
    uint8_t step = kb_rt.step;
    uint8_t eff_step = (punch & (1u << 0)) ? (step & 1u) : step;
    float step_s = (15.0f / (float)kb_song.bpm) * ((punch & (1u << 3)) ? 2.0f : 1.0f);
    uint8_t in_trans = (kb_rt.bar == 3u) || sec->riser;
    uint8_t ttype = sec->riser ? 0u : (sl->trans & 3u);
    float mprog = in_trans ? ((float)step * (1.0f / 15.0f)) : 0.0f;
    int32_t deg, lift, tension;
    int32_t cnotes[4];
    uint8_t ccnt = 3u;
    uint8_t l;

    kb_rt.macro_active = in_trans ? (uint8_t)(ttype + 1u) : 0u;
    kb_rt.macro_prog = (uint8_t)(mprog * 100.0f);

    if ((in_trans && ttype == 0u) || (punch & (1u << 7)))
        riser_env = fm_maxf(riser_env, 0.12f + mprog * 0.55f);

    /* Tape-stop drop silence at very end of bar */
    if (!(in_trans && ttype == 2u && step >= 14u)) {
        float pitch_m = (in_trans && ttype == 2u && step >= 10u)
            ? fm_maxf(0.55f, 1.0f - (float)(step - 10u) * 0.09f) : 1.0f;
        /* 1. Drums */
        if (sec->drums > 5u) {
            float dv = (float)sec->drums * 0.01f;
            for (l = 0; l < 4u; l++) {
                uint8_t hit;
                if (l == 0u && (punch & (1u << 4))) continue;
                hit = (uint8_t)((kb_song.drum_bits[l] >> eff_step) & 1u);
                if (l == 1u && ((sec->riser && kb_rt.bar >= 2u) || (in_trans && ttype == 3u))) {
                    if (step >= 8u && (step & 1u) == 0u) hit = 1;
                    if (step >= 12u) hit = 1;
                }
                if ((punch & (1u << 1)) && (l == 1u || l == 2u)) hit = 1;
                if ((punch & (1u << 2)) && ((l == 3u && (step & 1u)) || (l == 1u && step >= 10u))) hit = 1;
                if (hit) start_drum(l, dv * (l == 2u && (step & 1u) ? 0.65f : 1.0f), pitch_m);
            }
        }
        /* Harmony degree */
        deg = kb_rt.held_chord >= 0 ? (int32_t)kb_rt.held_chord
            : (int32_t)KB_PROGS[sl->prog % KB_N_PROGS][kb_rt.bar & 3u];
        if (punch & (1u << 10)) deg = (deg + 3) % 7;
        lift = (punch & (1u << 5)) ? 12 : 0;
        tension = (punch & (1u << 6)) ? 1 : 0;

        /* 2. Bass */
        if (sec->bass > 5u) {
            int8_t bo = kb_song.bass_off[eff_step];
            if (bo >= 0) {
                int32_t bm = kb_scale_midi(deg, 36) + (int32_t)bo + lift;
                start_voice(bm, 1u, step_s * 1.45f, (float)sec->bass * 0.01f, mprog * 0.4f);
            }
        }
        /* 3. Chords & Arpeggiator */
        if (sec->chords > 5u) {
            float cv = (float)sec->chords * 0.01f;
            build_voiced_chord(deg, 53 + lift, tension, cnotes, &ccnt);
            if (kb_song.arp_on) {
                static const uint8_t DIVS[3] = {4, 2, 1};
                uint8_t div = (punch & (1u << 9)) ? 1u : DIVS[kb_song.arp_div % 3u];
                if ((step % div) == 0u) {
                    float gate = step_s * (float)div * (0.35f + (float)kb_song.arp_gate * 0.0085f);
                    if (kb_song.arp_pat == 5u) { /* Pulse */
                        for (l = 0; l < ccnt; l++) start_voice(cnotes[l], 2u, gate, cv * 0.8f, mprog * 0.4f);
                    } else {
                        int32_t seq[8];
                        uint8_t slen = ccnt, idx = 0;
                        for (l = 0; l < ccnt; l++) seq[l] = cnotes[l];
                        if (kb_song.arp_octs >= 2u) {
                            for (l = 0; l < ccnt && slen < 8u; l++) seq[slen++] = cnotes[l] + 12;
                        }
                        if (kb_song.arp_pat == 1u) { /* Down */
                            idx = (uint8_t)((slen - 1u) - (kb_rt.arp_step % slen));
                        } else if (kb_song.arp_pat == 2u && slen >= 3u) { /* Mountain */
                            uint8_t cyc = (uint8_t)(slen * 2u - 2u);
                            uint8_t p = kb_rt.arp_step % cyc;
                            idx = p < slen ? p : (uint8_t)(cyc - p);
                        } else if (kb_song.arp_pat == 3u && slen >= 3u) { /* Zigzag */
                            static const uint8_t ZIG[4] = {0, 2, 1, 3};
                            idx = ZIG[kb_rt.arp_step & 3u] % slen;
                        } else if (kb_song.arp_pat == 4u) { /* Random */
                            idx = (uint8_t)((lfsr >> 8) % slen);
                        } else {
                            idx = kb_rt.arp_step % slen;
                        }
                        start_voice(seq[idx], 2u, gate, cv * 0.95f, mprog * 0.45f);
                        kb_rt.arp_step++;
                    }
                }
            } else if (step == 0u || step == 8u) {
                for (l = 0; l < ccnt; l++) start_voice(cnotes[l], 2u, step_s * 6.0f, cv * 0.78f, mprog * 0.25f);
            }
        }
        /* 4. Drop / Chorus Lead Sparkle (Weave variation) */
        if (sec->lead > 45u && (step == 0u || step == 6u || step == 10u || step == 14u)) {
            static const int8_t MOTIF[4] = {4, 2, 4, 6};
            int32_t ld = deg + (int32_t)MOTIF[(step >> 1) & 3u]
                       + (kb_song.lfo_weave > 60u && (kb_rt.bar & 1u) ? 2 : 0);
            start_voice(kb_scale_midi(ld, 65 + lift), 3u, step_s * 2.1f, (float)sec->lead * 0.0052f, 0.1f);
        }
    }

    /* Advance step & bar / song chain */
    kb_rt.step = (uint8_t)((step + 1u) & 15u);
    if (kb_rt.step == 0u) {
        kb_rt.bar = (uint8_t)((kb_rt.bar + 1u) & 3u);
        if (kb_rt.queued_slot >= 0) {
            kb_song.cur_slot = (uint8_t)kb_rt.queued_slot;
            kb_rt.queued_slot = -1;
            kb_rt.bar = 0;
        } else if (kb_rt.bar == 0u && kb_song.chain_play) {
            uint8_t next = (uint8_t)((kb_song.cur_slot + 1u) & 15u);
            uint8_t tries;
            for (tries = 0; tries < KB_N_SLOTS; tries++) {
                if (kb_song.slots[next].used) { kb_song.cur_slot = next; break; }
                next = (uint8_t)((next + 1u) & 15u);
            }
        }
    }
}

void kb_dsp_init(void)
{
    uint32_t i;
    for (i = 0; i < N_VOICES; i++) voices[i].active = 0;
    for (i = 0; i < 4u; i++) drums[i].active = 0;
    for (i = 0; i < DELAY_LEN; i++) { delay_l[i] = 0; delay_r[i] = 0; }
    delay_wr = 0;
    step_samp_acc = 0;
    riser_env = 0.0f;
    svf_lp_l = svf_bp_l = svf_lp_r = svf_bp_r = 0.0f;
    hp_z_l = hp_z_r = hp_prev_l = hp_prev_r = 0.0f;
    gain_now = 0.0f;
    last_voicing_ok = 0;
    kb_rt.queued_slot = -1;
    kb_rt.held_chord = -1;
    kb_rt.live_note_req = -1;
}

void kb_dsp_panic(void)
{
    uint32_t i;
    kb_rt.playing = 0;
    kb_rt.recording = 0;
    for (i = 0; i < N_VOICES; i++) voices[i].active = 0;
    for (i = 0; i < 4u; i++) drums[i].active = 0;
    riser_env = 0.0f;
}

void kb_dsp_midi_note(int32_t note, uint8_t vel)
{
    start_voice(note, 3u, 0.35f, (float)vel * (1.0f / 127.0f), 0.15f);
}

void kb_dsp_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    uint32_t i, v;
    float gain_tgt = (float)master_q12 * (1.0f / 4096.0f) * 7800000.0f;
    float step_len = (SR * 15.0f / (float)kb_song.bpm) * ((kb_rt.punch_mask & (1u << 3)) ? 2.0f : 1.0f);
    uint32_t step_samps;
    float lp_norm = (float)kb_song.fx_filter * 0.01f;
    float lp_f, hp_a, wet, fb;
    uint32_t d_off;

    /* Handle one-shot audition triggers from UI thread */
    if (kb_rt.live_note_req >= 0) {
        int32_t mn = kb_rt.live_note_req;
        kb_rt.live_note_req = -1;
        start_voice(mn, kb_rt.live_note_trk, 0.34f, (float)kb_rt.live_note_vel * (1.0f / 127.0f), 0.18f);
    }
    if (kb_rt.drum_aud_req) {
        uint8_t lane = (uint8_t)(kb_rt.drum_aud_req - 1u);
        kb_rt.drum_aud_req = 0;
        start_drum(lane, 0.95f, 1.0f);
    }
    if (kb_rt.chord_aud_req) {
        int32_t cn[4]; uint8_t cc = 3u, k;
        int32_t dg = (int32_t)(kb_rt.chord_aud_req - 1u);
        kb_rt.chord_aud_req = 0;
        build_voiced_chord(dg, 53, 0, cn, &cc);
        for (k = 0; k < cc; k++) start_voice(cn[k], 2u, 0.42f, 0.85f, 0.1f);
    }
    if (kb_rt.jingle_req) {
        int32_t cn[4]; uint8_t cc = 3u, k;
        kb_rt.jingle_req = 0;
        start_drum(0u, 0.85f, 1.0f);
        build_voiced_chord(0, 53, 0, cn, &cc);
        for (k = 0; k < cc; k++) start_voice(cn[k], 2u, 0.38f, 0.8f, 0.15f);
    }

    /* Swing offset on odd steps */
    {
        float sw = (float)kb_song.lfo_swing * 0.0045f;
        float mult = (kb_rt.step & 1u) ? (1.0f + sw) : (1.0f - sw);
        step_samps = (uint32_t)(step_len * mult);
        if (step_samps < 1600u) step_samps = 1600u;
    }

    /* Master Filter + Macro Automation modulation */
    {
        float mp = (float)kb_rt.macro_prog * 0.01f;
        uint8_t mt = kb_rt.macro_active;
        float cut = 0.04f + lp_norm * lp_norm * 0.72f;
        float hp_cut = 0.004f;
        wet = (float)kb_song.fx_space * 0.0042f + (float)kb_song.fx_delay * 0.0024f;
        fb = 0.22f + (float)kb_song.fx_delay * 0.0048f;
        if (mt == 1u) hp_cut = 0.01f + mp * 0.24f;
        else if (mt == 2u) { cut *= (1.0f - mp * 0.72f); wet = fm_minf(0.82f, wet + mp * 0.48f); fb = fm_minf(0.76f, fb + mp * 0.36f); }
        else if (mt == 3u && kb_rt.step >= 10u) cut *= 0.25f;
        if (kb_rt.punch_mask & (1u << 7)) hp_cut = fm_maxf(hp_cut, 0.16f);
        if (kb_rt.punch_mask & (1u << 8)) { wet = 0.82f; fb = 0.80f; }
        lp_f = fm_clampf(cut, 0.03f, 0.85f);
        hp_a = 1.0f - fm_clampf(hp_cut, 0.002f, 0.40f);
    }

    d_off = (uint32_t)(step_len * 3.0f);
    if (d_off >= DELAY_LEN - 64u) d_off = DELAY_LEN - 64u;
    if (d_off < 512u) d_off = 512u;

    for (i = 0; i < n; i++) {
        float mix_l = 0.0f, mix_r = 0.0f;

        if (kb_rt.playing) {
            if (step_samp_acc == 0u) seq_step();
            step_samp_acc++;
            if (step_samp_acc >= step_samps) step_samp_acc = 0u;
        }

        /* Drums */
        for (v = 0; v < 4u; v++) {
            drum_t *d = &drums[v];
            float ds = 0.0f;
            if (!d->active) continue;
            if (d->kind == 0u) {
                float hz = d->freq + (d->p_start - d->freq) * d->penv;
                d->ph += hz / SR;
                if (d->ph >= 1.0f) d->ph -= 1.0f;
                ds = fm_sin_turns(d->ph) * d->env * d->vol;
                d->penv *= 0.9985f;
            } else if (d->kind == 1u) {
                float hz = d->freq + (d->p_start - d->freq) * d->penv;
                d->ph += hz / SR;
                if (d->ph >= 1.0f) d->ph -= 1.0f;
                ds = (fm_sin_turns(d->ph) * 0.45f + fast_noise() * 0.55f) * d->env * d->vol;
                d->penv *= 0.997f;
            } else if (d->kind == 2u) {
                float nz = fast_noise();
                ds = (nz - riser_hp) * 0.35f * d->env * d->vol;
                riser_hp = nz;
            } else {
                float hz = d->freq + (d->p_start - d->freq) * d->penv;
                d->ph += hz / SR;
                if (d->ph >= 1.0f) d->ph -= 1.0f;
                ds = (4.0f * fm_fabsf(d->ph - 0.5f) - 1.0f) * 0.45f * d->env * d->vol;
                d->penv *= 0.996f;
            }
            mix_l += ds;
            mix_r += ds;
            d->env *= d->dec;
            if (d->env < 0.001f) d->active = 0;
        }

        /* Synth Voices (Bass + Chords + Lead) */
        for (v = 0; v < N_VOICES; v++) {
            voice_t *vc = &voices[v];
            float mod, s, vl, vr;
            if (!vc->active) continue;
            vc->ph += vc->inc;
            if (vc->ph >= 1.0f) vc->ph -= 1.0f;
            vc->mph += vc->inc * (vc->track == 1u ? 1.0f : 2.0f);
            if (vc->mph >= 1.0f) vc->mph -= 1.0f;
            mod = fm_sin_turns(vc->mph) * vc->fm * vc->env;
            s = osc_shape(vc->wave, vc->ph, mod) * vc->env * vc->vol;
            vl = s * (1.0f - vc->pan);
            vr = s * (1.0f + vc->pan);
            mix_l += vl;
            mix_r += vr;
            vc->env *= vc->dec;
            if (vc->env < 0.001f) vc->active = 0;
        }

        /* Noise Riser Macro */
        if (riser_env > 0.002f) {
            float rn = fast_noise() * riser_env * 0.22f;
            mix_l += rn;
            mix_r -= rn;
            riser_env *= 0.9994f;
        }

        /* Master Highpass + 2-Pole SVF Lowpass */
        hp_z_l = hp_a * (hp_z_l + mix_l - hp_prev_l); hp_prev_l = mix_l;
        hp_z_r = hp_a * (hp_z_r + mix_r - hp_prev_r); hp_prev_r = mix_r;

        {
            float hp_l = hp_z_l - svf_lp_l - 0.72f * svf_bp_l;
            svf_bp_l = fm_flush(svf_bp_l + lp_f * hp_l);
            svf_lp_l = fm_flush(svf_lp_l + lp_f * svf_bp_l);

            float hp_r = hp_z_r - svf_lp_r - 0.72f * svf_bp_r;
            svf_bp_r = fm_flush(svf_bp_r + lp_f * hp_r);
            svf_lp_r = fm_flush(svf_lp_r + lp_f * svf_bp_r);
        }

        /* Stereo Ping-Pong-ish Tempo Delay / Space Wash */
        {
            uint32_t rd_l = (delay_wr - d_off) & (DELAY_LEN - 1u);
            uint32_t rd_r = (delay_wr - (d_off * 3u / 4u)) & (DELAY_LEN - 1u);
            float dl = (float)delay_l[rd_l] * (1.0f / 32767.0f);
            float dr = (float)delay_r[rd_r] * (1.0f / 32767.0f);
            float wl = fm_clampf(svf_lp_l + dr * fb, -1.0f, 1.0f);
            float wr = fm_clampf(svf_lp_r + dl * fb, -1.0f, 1.0f);
            delay_l[delay_wr] = (int16_t)(wl * 32000.0f);
            delay_r[delay_wr] = (int16_t)(wr * 32000.0f);
            delay_wr = (delay_wr + 1u) & (DELAY_LEN - 1u);
            mix_l = svf_lp_l + dl * wet;
            mix_r = svf_lp_r + dr * wet;
        }

        /* Soft Drive + Safe Master Limiter */
        {
            float drv = 1.0f + (float)kb_song.fx_drive * 0.015f;
            mix_l = fm_tanhf(mix_l * drv);
            mix_r = fm_tanhf(mix_r * drv);
        }

        gain_now += (gain_tgt - gain_now) * 0.004f;
        lr[2u * i]     = (int32_t)(mix_l * gain_now);
        lr[2u * i + 1u] = (int32_t)(mix_r * gain_now);

        if ((i & 3u) == 0u && (i >> 2) < 64u)
            kb_rt.scope[i >> 2] = (int8_t)(mix_l * 60.0f);
    }
}
