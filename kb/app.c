/* SPDX-License-Identifier: MPL-2.0 */
/* KlangBaukasten OS — Real FM-1 Application (Panel, 5-State LED Grammar, Touch, Storage, MIDI) */
#include "kb_state.h"
#include "gfx_kb.c"

static const uint8_t WK[16] = PLAT_WHITE_KEYS;
static const uint8_t BK[11] = PLAT_BLACK_KEYS;

static struct {
    uint8_t mode;
    uint8_t active_track;
    uint8_t drum_lane;
    uint8_t dirty;
    uint8_t save_flash;
    uint8_t redraw;
    uint32_t keys;
    uint32_t btn;
    uint32_t home_down_ms;
    uint32_t last_draw_ms;
} ui;

static void song_load(void)
{
    if (plat_store_load(OBJ_SONG, &kb_song, sizeof kb_song) != (int)sizeof kb_song
        || kb_song.magic != KB_MAGIC
        || kb_song.genre >= KB_N_GENRES
        || kb_song.mood >= KB_N_MOODS
        || kb_song.root >= 12u
        || kb_song.bpm < 68u || kb_song.bpm > 160u) {
        kb_song_defaults();
    }
}

void app_init(void)
{
    kb_dsp_init();
    song_load();
}

void app_panic(void)
{
    kb_dsp_panic();
}

void app_say(const char *a, const char *b)
{
    (void)a;
    (void)b;
}

static void midi_in_poll(void)
{
    uint32_t pkt;
    int port;
    while (plat_midi_in(&pkt, &port)) {
        uint32_t st = (pkt >> 8) & 0xFFu;
        uint32_t d1 = (pkt >> 16) & 0x7Fu;
        uint32_t d2 = pkt >> 24;
        if ((st & 0xF0u) == 0x90u && d2)
            kb_dsp_midi_note((int32_t)d1, (uint8_t)d2);
    }
}

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    midi_in_poll();
    kb_dsp_render(lr, n, master_q12);
}

static uint8_t wrap_u8(int32_t v, int32_t mod)
{
    int32_t r = v % mod;
    return (uint8_t)(r < 0 ? r + mod : r);
}

static void adjust_knob(uint8_t k, int32_t d)
{
    int32_t step = d * 6;
    ui.dirty = 1;
    ui.redraw = 1;
    if (ui.mode == M_HOME) {
        if (k == 0u) kb_song.chain_play = d > 0 ? 1u : 0u;
        else if (k == 1u) kb_song.fx_filter = (uint8_t)clamp((int32_t)kb_song.fx_filter + step, 8, 100);
        else if (k == 2u) kb_song.fx_space  = (uint8_t)clamp((int32_t)kb_song.fx_space + step, 0, 100);
        else kb_song.track_vol[ui.active_track] = (uint8_t)clamp((int32_t)kb_song.track_vol[ui.active_track] + step, 0, 100);
    } else if (ui.mode == M_SEQ) {
        if (k == 0u) {
            uint32_t cnt = 0, i;
            uint16_t bits = 0;
            for (i = 0; i < 16u; i++) cnt += (kb_song.drum_bits[ui.drum_lane] >> i) & 1u;
            cnt = (uint32_t)clamp((int32_t)cnt + (d > 0 ? 1 : -1), 1, 16);
            for (i = 0; i < 16u; i++)
                if (((i * cnt) % 16u) < cnt) bits |= (uint16_t)(1u << i);
            kb_song.drum_bits[ui.drum_lane] = bits;
        } else if (k == 1u) kb_song.lfo_swing = (uint8_t)clamp((int32_t)kb_song.lfo_swing + d * 4, 0, 42);
        else if (k == 2u) kb_song.env_tone = (uint8_t)clamp((int32_t)kb_song.env_tone + step, 10, 100);
        else kb_song.track_vol[ui.active_track] = (uint8_t)clamp((int32_t)kb_song.track_vol[ui.active_track] + step, 0, 100);
    } else if (ui.mode == M_ARP) {
        if (k == 0u) kb_song.arp_pat = wrap_u8((int32_t)kb_song.arp_pat + d, KB_N_ARPS);
        else if (k == 1u) kb_song.arp_div = (uint8_t)clamp((int32_t)kb_song.arp_div + (d > 0 ? 1 : -1), 0, 2);
        else if (k == 2u) kb_song.arp_octs = d > 0 ? 2u : 1u;
        else kb_song.arp_gate = (uint8_t)clamp((int32_t)kb_song.arp_gate + step, 20, 100);
    } else if (ui.mode == M_GLO) {
        if (k == 0u) { kb_song.mood = wrap_u8((int32_t)kb_song.mood + d, KB_N_MOODS); kb_rt.chord_aud_req = 1; }
        else if (k == 1u) { kb_song.root = wrap_u8((int32_t)kb_song.root + d, 12); kb_rt.chord_aud_req = 1; }
        else if (k == 2u) { kb_apply_genre(wrap_u8((int32_t)kb_song.genre + d, KB_N_GENRES), kb_song.groove); kb_rt.jingle_req = 1; }
        else kb_song.bpm = (uint8_t)clamp((int32_t)kb_song.bpm + d * 3, 68, 160);
    } else if (ui.mode == M_EDIT) {
        if (k == 0u) kb_song.stamp_sec = wrap_u8((int32_t)kb_song.stamp_sec + d, KB_N_SECS);
        else if (k == 1u) {
            kb_song.prog_idx = wrap_u8((int32_t)kb_song.prog_idx + d, KB_N_PROGS);
            if (kb_song.slots[kb_song.cur_slot].used) kb_song.slots[kb_song.cur_slot].prog = kb_song.prog_idx;
        } else if (k == 2u) {
            kb_song.stamp_trans = wrap_u8((int32_t)kb_song.stamp_trans + d, KB_N_TRANS);
            if (kb_song.slots[kb_song.cur_slot].used) kb_song.slots[kb_song.cur_slot].trans = kb_song.stamp_trans;
        } else kb_song.chain_play = d > 0 ? 1u : 0u;
    } else if (ui.mode == M_FX) {
        if (k == 0u) kb_song.fx_filter = (uint8_t)clamp((int32_t)kb_song.fx_filter + step, 8, 100);
        else if (k == 1u) kb_song.fx_space = (uint8_t)clamp((int32_t)kb_song.fx_space + step, 0, 100);
        else if (k == 2u) kb_song.fx_delay = (uint8_t)clamp((int32_t)kb_song.fx_delay + step, 0, 100);
        else kb_song.fx_drive = (uint8_t)clamp((int32_t)kb_song.fx_drive + step, 0, 100);
    } else if (ui.mode == M_ENV) {
        if (k == 0u) kb_song.env_decay = (uint8_t)clamp((int32_t)kb_song.env_decay + step, 10, 100);
        else if (k == 1u) kb_song.env_tone  = (uint8_t)clamp((int32_t)kb_song.env_tone + step, 10, 100);
        else if (k == 2u) kb_song.env_thick = (uint8_t)clamp((int32_t)kb_song.env_thick + step, 10, 100);
        else kb_song.env_space = (uint8_t)clamp((int32_t)kb_song.env_space + step, 0, 100);
    } else {
        if (k == 0u) kb_song.lfo_swing  = (uint8_t)clamp((int32_t)kb_song.lfo_swing + d * 4, 0, 42);
        else if (k == 1u) kb_song.lfo_wobble = (uint8_t)clamp((int32_t)kb_song.lfo_wobble + step, 0, 100);
        else if (k == 2u) kb_song.lfo_weave  = (uint8_t)clamp((int32_t)kb_song.lfo_weave + step, 0, 100);
        else kb_song.lfo_var = (uint8_t)clamp((int32_t)kb_song.lfo_var + step, 0, 100);
    }
}

static void on_white_down(uint8_t wi, uint8_t vel)
{
    ui.redraw = 1;
    if (ui.mode == M_SEQ) {
        ui.dirty = 1;
        if (ui.active_track == 0u) {
            kb_song.drum_bits[ui.drum_lane] ^= (uint16_t)(1u << wi);
            if ((kb_song.drum_bits[ui.drum_lane] >> wi) & 1u) kb_rt.drum_aud_req = (uint8_t)(ui.drum_lane + 1u);
        } else if (ui.active_track == 1u) {
            static const int8_t BO[4] = {0, 0, 7, 5};
            kb_song.bass_off[wi] = kb_song.bass_off[wi] >= 0 ? -1 : BO[wi & 3u];
            if (kb_song.bass_off[wi] >= 0) {
                kb_rt.live_note_trk = 1u; kb_rt.live_note_vel = vel;
                kb_rt.live_note_req = (int8_t)kb_scale_midi(0, 36) + kb_song.bass_off[wi];
            }
        } else {
            kb_rt.live_note_trk = ui.active_track; kb_rt.live_note_vel = vel;
            kb_rt.live_note_req = (int8_t)kb_scale_midi(wi % 7u, wi >= 8u ? 60 : 48);
        }
    } else if (ui.mode == M_ARP) {
        if (wi < 7u) {
            kb_rt.held_chord = (int8_t)wi;
            kb_rt.latched_chord = wi;
            kb_rt.chord_aud_req = (uint8_t)(wi + 1u);
        } else {
            int32_t mn = kb_scale_midi((int32_t)(wi - 7u), 60);
            kb_rt.live_note_trk = 3u; kb_rt.live_note_vel = vel; kb_rt.live_note_req = (int8_t)mn;
            plat_midi_send(0x09u | (0x90u << 8) | ((uint32_t)mn << 16) | ((uint32_t)vel << 24), TO_USB | TO_BLE);
        }
    } else if (ui.mode == M_EDIT) {
        ui.dirty = 1;
        if (kb_song.slots[wi].used && kb_song.slots[wi].sec == kb_song.stamp_sec) {
            kb_song.cur_slot = wi;
            kb_rt.bar = 0;
        } else {
            kb_song.slots[wi].used = 1;
            kb_song.slots[wi].sec = kb_song.stamp_sec;
            kb_song.slots[wi].prog = kb_song.prog_idx;
            kb_song.slots[wi].trans = kb_song.stamp_trans;
            kb_song.cur_slot = wi;
        }
        kb_rt.chord_aud_req = (uint8_t)((kb_song.stamp_sec % 5u) + 1u);
    } else if (ui.mode == M_GLO) {
        ui.dirty = 1;
        kb_song.root = (uint8_t)(wi % 12u);
        kb_rt.chord_aud_req = 1;
    } else {
        /* HOME / FX / ENV / LFO */
        if (wi < 8u) {
            if (kb_song.slots[wi].used) {
                if (kb_rt.playing) kb_rt.queued_slot = (int8_t)wi;
                else { kb_song.cur_slot = wi; kb_rt.playing = 1; kb_rt.step = 0; }
            } else {
                kb_rt.chord_aud_req = (uint8_t)((wi % 7u) + 1u);
            }
        } else {
            int32_t mn = kb_scale_midi((int32_t)(wi - 8u), 60);
            kb_rt.live_note_trk = 3u; kb_rt.live_note_vel = vel; kb_rt.live_note_req = (int8_t)mn;
            plat_midi_send(0x09u | (0x90u << 8) | ((uint32_t)mn << 16) | ((uint32_t)vel << 24), TO_USB | TO_BLE);
        }
    }
}

static void on_black_down(uint8_t bi, uint8_t vel)
{
    ui.redraw = 1;
    if (ui.mode == M_SEQ) {
        if (bi < 4u) { ui.active_track = 0u; ui.drum_lane = bi; kb_rt.drum_aud_req = (uint8_t)(bi + 1u); }
        else if (bi < 7u) { ui.dirty = 1; kb_apply_genre(kb_song.genre, (uint8_t)(bi - 4u)); kb_rt.drum_aud_req = 1u; }
        else { ui.active_track = (uint8_t)((bi - 7u) & 3u); kb_rt.live_note_trk = ui.active_track; kb_rt.live_note_vel = vel; kb_rt.live_note_req = (int8_t)kb_scale_midi(0, 53); }
    } else if (ui.mode == M_EDIT) {
        if (bi < 6u) { kb_song.stamp_sec = bi; kb_rt.chord_aud_req = (uint8_t)((bi % 5u) + 1u); }
        else if (bi < 10u) {
            ui.dirty = 1;
            kb_song.stamp_trans = (uint8_t)(bi - 6u);
            if (kb_song.slots[kb_song.cur_slot].used) kb_song.slots[kb_song.cur_slot].trans = kb_song.stamp_trans;
            kb_rt.drum_aud_req = 2u;
        } else {
            /* Clear slot only if >1 slots remain */
            uint32_t used = 0, i;
            for (i = 0; i < KB_N_SLOTS; i++) used += kb_song.slots[i].used;
            if (used > 1u) { kb_song.slots[kb_song.cur_slot].used = 0; ui.dirty = 1; }
        }
    } else if (ui.mode == M_GLO) {
        ui.dirty = 1;
        if (bi < 4u) { kb_song.mood = bi; kb_rt.chord_aud_req = 1u; }
        else if (bi < 10u) { kb_apply_genre((uint8_t)(bi - 4u), kb_song.groove); kb_rt.jingle_req = 1u; }
    } else if (ui.mode == M_ARP) {
        if (bi < 6u) { kb_song.arp_pat = bi; kb_song.arp_on = 1; kb_rt.chord_aud_req = 1u; }
        else {
            ui.dirty = 1;
            kb_song.prog_idx = (uint8_t)((bi - 6u) % KB_N_PROGS);
            if (kb_song.slots[kb_song.cur_slot].used) kb_song.slots[kb_song.cur_slot].prog = kb_song.prog_idx;
        }
    } else {
        kb_rt.punch_mask |= (uint16_t)(1u << bi);
        if (!kb_rt.playing) {
            kb_rt.live_note_trk = 3u; kb_rt.live_note_vel = vel;
            kb_rt.live_note_req = (int8_t)kb_scale_midi(bi % 7u, 60);
        }
    }
}

/* 5-State Hardware LED Grammar (OFF / DIM / MID / SOLID / BREATHE-BLINK + Bi-Color PLAY + Red REC) */
static void update_leds(uint32_t now_ms)
{
    uint32_t b_lit = 0, b_mid = 0, b_dim = 0;
    uint32_t k_lit = 0, k_mid = 0, k_dim = 0;
    uint8_t breathe_phase = (uint8_t)((now_ms / 180u) & 3u); /* 0=dim, 1=mid, 2=lit, 3=mid */
    uint8_t fast_blink = (uint8_t)((now_ms / 110u) & 1u);
    uint32_t i;

    /* Mode buttons */
    static const uint8_t MBTN[N_MODES] = { B_HOME, B_SEQ, B_ARP, B_EDIT, B_FX, B_GLO, B_ENV, B_LFO };
    b_lit |= 1u << MBTN[ui.mode];
    if (kb_song.arp_on && ui.mode != M_ARP) b_mid |= 1u << B_ARP;
    b_mid |= 1u << B_SEL;
    if (ui.dirty || ui.save_flash) b_lit |= 1u << B_SAVE;
    if (kb_song.oct < 0) b_lit |= 1u << B_OCTDN;
    if (kb_song.oct > 0) b_lit |= 1u << B_OCTUP;

    /* Bi-Color PLAY/STOP: Green pulsing on beat when playing, Amber/Red steady when stopped */
    if (kb_rt.playing) {
        if ((kb_rt.step & 3u) == 0u) b_lit |= LED_PLAY_GREEN;
        else b_mid |= LED_PLAY_GREEN;
    } else {
        b_lit |= 1u << B_PLAY;
    }
    if (kb_rt.recording && fast_blink) b_lit |= 1u << B_REC;
    b_dim = (~(b_lit | b_mid)) & ((1u << NB) - 1u);

    /* 16 White Keys */
    for (i = 0; i < 16u; i++) {
        uint32_t bit = 1u << WK[i];
        if (ui.mode == M_SEQ) {
            int filled = ui.active_track == 0u ? ((kb_song.drum_bits[ui.drum_lane] >> i) & 1u)
                       : ui.active_track == 1u ? (kb_song.bass_off[i] >= 0) : 0;
            if (kb_rt.playing && kb_rt.step == i) k_lit |= bit;
            else if (filled) k_lit |= bit;
            else if ((i & 3u) == 0u) k_dim |= bit;
        } else if (ui.mode == M_ARP) {
            if (i < 7u) {
                int anc = (i == 0u || i == 3u || i == 4u);
                int hot = (kb_rt.held_chord == (int8_t)i) || (kb_rt.latched_chord == i);
                if (hot) k_lit |= bit;
                else if (anc) {
                    if (breathe_phase == 2u) k_lit |= bit;
                    else if (breathe_phase == 0u) k_dim |= bit;
                    else k_mid |= bit;
                } else k_dim |= bit;
            } else k_dim |= bit;
        } else if (ui.mode == M_EDIT) {
            if (kb_rt.playing && kb_song.cur_slot == i) k_lit |= bit;
            else if (kb_song.slots[i].used) k_mid |= bit;
            else if (breathe_phase == 2u) k_mid |= bit;
            else k_dim |= bit;
        } else if (ui.mode == M_GLO) {
            if (i == kb_song.root) k_lit |= bit;
            else if (i < 12u) k_dim |= bit;
        } else {
            if (i < 8u) {
                if (kb_rt.queued_slot == (int8_t)i) {
                    if (fast_blink) k_lit |= bit; else k_dim |= bit;
                } else if (kb_song.cur_slot == i && kb_song.slots[i].used) {
                    k_lit |= bit;
                } else if (kb_song.slots[i].used) {
                    k_mid |= bit;
                }
            } else k_dim |= bit;
        }
    }

    /* 11 Black Keys */
    for (i = 0; i < 11u; i++) {
        uint32_t bit = 1u << BK[i];
        if (ui.mode == M_SEQ) {
            if (i < 4u) { if (ui.drum_lane == i) k_lit |= bit; else k_dim |= bit; }
            else if (i < 7u) { if (kb_song.groove == i - 4u) k_lit |= bit; else k_dim |= bit; }
            else { if (ui.active_track == i - 7u) k_lit |= bit; else k_dim |= bit; }
        } else if (ui.mode == M_EDIT) {
            if (i < 6u) { if (kb_song.stamp_sec == i) k_lit |= bit; else k_dim |= bit; }
            else if (i < 10u) { if (kb_song.stamp_trans == i - 6u) k_lit |= bit; else k_dim |= bit; }
            else k_dim |= bit;
        } else if (ui.mode == M_GLO) {
            if (i < 4u) { if (kb_song.mood == i) k_lit |= bit; else k_dim |= bit; }
            else if (i < 10u) { if (kb_song.genre == i - 4u) k_lit |= bit; else k_dim |= bit; }
        } else if (ui.mode == M_ARP) {
            if (i < 6u) { if (kb_song.arp_pat == i) k_lit |= bit; else k_dim |= bit; }
            else { if (kb_song.prog_idx == (i - 6u) % KB_N_PROGS) k_lit |= bit; else k_dim |= bit; }
        } else {
            if ((kb_rt.punch_mask >> i) & 1u) k_lit |= bit; else k_dim |= bit;
        }
    }

    plat_lights(b_lit, k_lit, b_dim, k_dim, 1);
    plat_lights_mid(b_mid, k_mid);
}

static void poll_input(void)
{
    uint32_t keys, btn = plat_buttons(), now = plat_ms(), i;
    int32_t e;
    uint8_t max_prs = 0;

    touch_poll();
    keys = touch_keys();

    /* White keys */
    for (i = 0; i < 16u; i++) {
        uint32_t k = WK[i], bit = 1u << k;
        if ((keys & bit) && !(ui.keys & bit)) {
            uint8_t vel = touch_vel(k);
            if (vel < 24u) vel = 96u;
            on_white_down((uint8_t)i, vel);
        } else if (!(keys & bit) && (ui.keys & bit)) {
            if (ui.mode == M_ARP && i < 7u && kb_rt.held_chord == (int8_t)i)
                kb_rt.held_chord = -1;
        }
        if (keys & bit) {
            uint8_t p = touch_pressure(k);
            if (p > max_prs) max_prs = p;
        }
    }

    /* Black keys */
    for (i = 0; i < 11u; i++) {
        uint32_t k = BK[i], bit = 1u << k;
        if ((keys & bit) && !(ui.keys & bit)) {
            uint8_t vel = touch_vel(k);
            if (vel < 24u) vel = 96u;
            on_black_down((uint8_t)i, vel);
        } else if (!(keys & bit) && (ui.keys & bit)) {
            kb_rt.punch_mask &= (uint16_t)~(1u << i);
        }
        if (keys & bit) {
            uint8_t p = touch_pressure(k);
            if (p > max_prs) max_prs = p;
        }
    }
    kb_rt.pressure_mod = max_prs;

    /* 14 Panel Buttons */
    for (i = 0; i < NB; i++) {
        uint32_t bit = 1u << i;
        if (!(btn & bit) || (ui.btn & bit)) continue;
        ui.redraw = 1;
        if (i == B_PLAY) {
            kb_rt.playing = (uint8_t)!kb_rt.playing;
            if (!kb_rt.playing) kb_rt.recording = 0;
            else { kb_rt.step = 0; kb_rt.arp_step = 0; }
        } else if (i == B_REC) {
            kb_rt.recording = (uint8_t)!kb_rt.recording;
            if (kb_rt.recording && !kb_rt.playing) kb_rt.playing = 1;
        } else if (i == B_HOME) {
            ui.mode = M_HOME;
            ui.home_down_ms = now;
        } else if (i == B_SEQ) ui.mode = M_SEQ;
        else if (i == B_ARP) {
            if (ui.mode == M_ARP) kb_song.arp_on = (uint8_t)!kb_song.arp_on;
            else { ui.mode = M_ARP; kb_song.arp_on = 1; }
        } else if (i == B_EDIT) ui.mode = M_EDIT;
        else if (i == B_FX) ui.mode = M_FX;
        else if (i == B_GLO) ui.mode = M_GLO;
        else if (i == B_ENV) ui.mode = M_ENV;
        else if (i == B_LFO) ui.mode = M_LFO;
        else if (i == B_SEL) {
            ui.active_track = (uint8_t)((ui.active_track + 1u) & 3u);
            if (ui.active_track == 0u) kb_rt.drum_aud_req = 1u;
            else { kb_rt.live_note_trk = ui.active_track; kb_rt.live_note_vel = 96u; kb_rt.live_note_req = (int8_t)kb_scale_midi(0, ui.active_track == 1u ? 36 : 53); }
        } else if (i == B_SAVE) {
            if (plat_store_save(OBJ_SONG, &kb_song, sizeof kb_song) == 0) {
                ui.dirty = 0;
                ui.save_flash = 18;
                kb_rt.jingle_req = 1u;
            }
        } else if (i == B_OCTDN) {
            if (ui.mode == M_EDIT) kb_song.cur_slot = wrap_u8((int32_t)kb_song.cur_slot - 1, KB_N_SLOTS);
            else kb_song.oct = (int8_t)clamp((int32_t)kb_song.oct - 1, -2, 2);
        } else if (i == B_OCTUP) {
            if (ui.mode == M_EDIT) kb_song.cur_slot = wrap_u8((int32_t)kb_song.cur_slot + 1, KB_N_SLOTS);
            else kb_song.oct = (int8_t)clamp((int32_t)kb_song.oct + 1, -2, 2);
        }
    }

    /* Hold HOME 1.5s = Panic-Safe All Notes Off */
    if ((btn >> B_HOME) & 1u) {
        if (ui.home_down_ms && now - ui.home_down_ms >= 1500u) {
            ui.home_down_ms = 0;
            kb_dsp_panic();
            ui.redraw = 1;
        }
    } else {
        ui.home_down_ms = 0;
    }

    /* 7 Rotary Encoders */
    if ((e = plat_enc(EN_SELECT)) != 0) {
        ui.redraw = 1;
        if (ui.mode == M_SEQ) ui.drum_lane = wrap_u8((int32_t)ui.drum_lane + e, 4);
        else if (ui.mode == M_EDIT) kb_song.stamp_sec = wrap_u8((int32_t)kb_song.stamp_sec + e, KB_N_SECS);
        else if (ui.mode == M_GLO) kb_song.mood = wrap_u8((int32_t)kb_song.mood + e, KB_N_MOODS);
        else ui.active_track = wrap_u8((int32_t)ui.active_track + e, 4);
    }
    if ((e = plat_enc(EN_PRESET)) != 0) {
        ui.dirty = 1; ui.redraw = 1;
        kb_apply_genre(wrap_u8((int32_t)kb_song.genre + e, KB_N_GENRES), kb_song.groove);
        kb_rt.jingle_req = 1u;
    }
    if ((e = plat_enc(EN_ALGO)) != 0) {
        ui.dirty = 1; ui.redraw = 1;
        if (ui.mode == M_ARP) kb_song.arp_pat = wrap_u8((int32_t)kb_song.arp_pat + e, KB_N_ARPS);
        else if (ui.mode == M_EDIT) {
            kb_song.prog_idx = wrap_u8((int32_t)kb_song.prog_idx + e, KB_N_PROGS);
            if (kb_song.slots[kb_song.cur_slot].used) kb_song.slots[kb_song.cur_slot].prog = kb_song.prog_idx;
        } else {
            kb_apply_genre(kb_song.genre, wrap_u8((int32_t)kb_song.groove + e, 3));
        }
    }
    for (i = 0; i < 4u; i++) {
        if ((e = plat_enc((int)(EN_K1 + i))) != 0) adjust_knob((uint8_t)i, e);
    }

    ui.keys = keys;
    ui.btn = btn;
    update_leds(now);
}

void app_input_only(void) { poll_input(); }

void app_ui_init(void)
{
    touch_on(1);
    lcd_fill(0, 0, 240, 240, KB_BG);
    ui.redraw = 1;
}

void app_frame(void)
{
    uint32_t now = plat_ms();
    poll_input();
    if (ui.save_flash) { ui.save_flash--; ui.redraw = 1; }
    if (kb_rt.playing || now - ui.last_draw_ms >= 50u) ui.redraw = 1;
    if (ui.redraw) {
        ui.redraw = 0;
        ui.last_draw_ms = now;
        kb_draw_screen(ui.mode, ui.active_track, ui.drum_lane, ui.save_flash, now);
    }
}

#ifdef PLAT_HOST
int app_expect(const char *what, int *got)
{
    if (!strcmp(what, "mode")) *got = ui.mode;
    else if (!strcmp(what, "playing")) *got = kb_rt.playing;
    else if (!strcmp(what, "genre")) *got = kb_song.genre;
    else if (!strcmp(what, "mood")) *got = kb_song.mood;
    else if (!strcmp(what, "root")) *got = kb_song.root;
    else if (!strcmp(what, "slot")) *got = kb_song.cur_slot;
    else if (!strcmp(what, "dirty")) *got = ui.dirty;
    else if (!strcmp(what, "bpm")) *got = kb_song.bpm;
    else return 0;
    return 1;
}
#endif
