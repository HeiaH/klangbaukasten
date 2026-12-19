/* SPDX-License-Identifier: MPL-2.0 */
/* KlangBaukasten OS — 100% Zero-Text 240x240 RGB565 Symbol & Color Renderer
 * Uses fm1-base's cv_begin/cv_pset/cv_rect/cv_line/cv_blit in 3 fast DMA bands. */
#include "fastmath.h"
#include "kb_state.h"

/* SHROOM 4-knob color palette (RGB565) */
#define KB_BG      RGB(8, 21, 26)
#define KB_TOP_BG  RGB(16, 34, 39)
#define KB_CARD_BG RGB(18, 34, 40)
#define KB_TRACK   RGB(43, 62, 69)
#define KB_MINT    RGB(151, 245, 191)
#define KB_CYAN    RGB(158, 219, 255)
#define KB_YELLOW  RGB(255, 207, 54)
#define KB_ORANGE  RGB(255, 113, 43)
#define KB_RED     RGB(255, 89, 94)
#define KB_PURPLE  RGB(208, 123, 255)
#define KB_TEAL    RGB(46, 196, 182)
#define KB_DIM     RGB(45, 68, 72)

static const uint16_t KB_KNOB_COL[4] = { KB_CYAN, KB_MINT, KB_YELLOW, KB_ORANGE };
static const uint16_t KB_TRK_COL[4]  = { KB_RED, KB_CYAN, KB_YELLOW, KB_PURPLE };
static const uint16_t KB_GENRE_COL[6]= { KB_CYAN, KB_ORANGE, KB_RED, KB_YELLOW, KB_MINT, KB_PURPLE };
static const uint16_t KB_MOOD_COL[4] = { KB_YELLOW, RGB(129,140,248), KB_TEAL, RGB(244,114,182) };
static const uint16_t KB_SEC_COL[6]  = { KB_TEAL, KB_ORANGE, KB_RED, KB_YELLOW, KB_PURPLE, RGB(226,236,240) };
static const uint16_t KB_TRANS_COL[4]= { KB_ORANGE, KB_CYAN, KB_RED, KB_YELLOW };
static const uint16_t KB_ROOT_COL[12]= {
    RGB(255,89,94), RGB(255,127,80), RGB(255,159,28), RGB(255,207,54),
    RGB(181,228,140), RGB(82,183,136), RGB(46,196,182), RGB(56,189,248),
    RGB(94,139,255), RGB(129,140,248), RGB(192,132,252), RGB(244,114,182)
};

static uint16_t kb_dim(uint16_t c)
{
    return (uint16_t)(((c >> 1) & 0x7BEFu));
}

static void kb_circle(int32_t cx, int32_t cy, int32_t r, uint16_t col)
{
    int32_t y, x;
    int32_t rr = r * r;
    for (y = -r; y <= r; y++) {
        int32_t yy = y * y;
        for (x = -r; x <= r; x++) {
            if (x * x + yy <= rr)
                cv_pset(cx + x, cy + y, col);
        }
    }
}

static void kb_ring(int32_t cx, int32_t cy, int32_t r, int32_t thick, uint16_t col)
{
    int32_t y, x;
    int32_t r_out = r * r;
    int32_t r_in = (r - thick) * (r - thick);
    if (r_in < 0) r_in = 0;
    for (y = -r; y <= r; y++) {
        int32_t yy = y * y;
        for (x = -r; x <= r; x++) {
            int32_t d = x * x + yy;
            if (d <= r_out && d >= r_in)
                cv_pset(cx + x, cy + y, col);
        }
    }
}

static void kb_tri(int32_t cx, int32_t cy, int32_t r, uint16_t col)
{
    int32_t y;
    for (y = -r; y <= r; y++) {
        int32_t half = ((y + r) * r) / (2 * r + 1);
        cv_rect(cx - half, cy + y, half * 2 + 1, 1, col);
    }
}

static void kb_star(int32_t cx, int32_t cy, int32_t r, uint16_t col)
{
    int32_t h = r / 2;
    if (h < 2) h = 2;
    cv_rect(cx - r, cy - 1, r * 2 + 1, 3, col);
    cv_rect(cx - 1, cy - r, 3, r * 2 + 1, col);
    cv_line(cx - h, cy - h, cx + h, cy + h, col);
    cv_line(cx - h, cy + h, cx + h, cy - h, col);
    kb_circle(cx, cy, h, col);
}

static void kb_shape(uint8_t idx, int32_t cx, int32_t cy, int32_t r, uint16_t col, int fill)
{
    if (idx == 0u) {
        if (fill) kb_circle(cx, cy, r, col); else kb_ring(cx, cy, r, 2, col);
    } else if (idx == 1u) {
        if (fill) cv_rect(cx - r, cy - r, r * 2, r * 2, col);
        else {
            cv_rect(cx - r, cy - r, r * 2, 2, col);
            cv_rect(cx - r, cy + r - 2, r * 2, 2, col);
            cv_rect(cx - r, cy - r, 2, r * 2, col);
            cv_rect(cx + r - 2, cy - r, 2, r * 2, col);
        }
    } else if (idx == 2u) {
        kb_tri(cx, cy, r, col);
    } else {
        kb_star(cx, cy, r, col);
    }
}

static void kb_planet(uint8_t g, int32_t cx, int32_t cy, int32_t r, uint16_t col)
{
    if (g == 0u) { /* Robot */
        cv_rect(cx - r, cy - r + 2, r * 2, r * 2 - 4, col);
        cv_rect(cx - r + 2, cy - r + 4, r * 2 - 4, r * 2 - 8, KB_BG);
        cv_rect(cx - r / 2 - 1, cy - 2, 3, 3, col);
        cv_rect(cx + r / 2 - 2, cy - 2, 3, 3, col);
        cv_line(cx, cy - r + 2, cx, cy - r - 2, col);
    } else if (g == 1u) { /* Skate */
        cv_rect(cx - r, cy - 2, r * 2, 4, col);
        kb_circle(cx - r / 2, cy + 4, 3, col);
        kb_circle(cx + r / 2, cy + 4, 3, col);
    } else if (g == 2u) { /* Rocket */
        kb_tri(cx, cy - 1, r, col);
        kb_circle(cx, cy + 1, r / 3, KB_BG);
    } else if (g == 3u) { /* Palm */
        cv_rect(cx - 1, cy - 2, 3, r + 2, col);
        cv_line(cx, cy - 2, cx - r, cy - 5, col);
        cv_line(cx, cy - 2, cx + r, cy - 5, col);
        cv_line(cx, cy - 2, cx - r + 2, cy - r, col);
        cv_line(cx, cy - 2, cx + r - 2, cy - r, col);
    } else if (g == 4u) { /* Pixel Alien */
        int32_t u = r / 3;
        if (u < 2) u = 2;
        cv_rect(cx - 2 * u, cy - u, 4 * u, 2 * u, col);
        cv_rect(cx - 3 * u, cy, u, 2 * u, col);
        cv_rect(cx + 2 * u, cy, u, 2 * u, col);
        cv_rect(cx - u, cy - u / 2, u / 2 + 1, u / 2 + 1, KB_BG);
        cv_rect(cx + u / 2, cy - u / 2, u / 2 + 1, u / 2 + 1, KB_BG);
    } else { /* Saturn / Galaxy */
        kb_circle(cx, cy, r / 2, col);
        cv_line(cx - r, cy + 3, cx + r, cy - 3, col);
        cv_line(cx - r, cy + 4, cx + r, cy - 2, col);
    }
}

static void kb_mood_icon(uint8_t m, int32_t cx, int32_t cy, int32_t r, uint16_t col)
{
    if (m == 0u) { /* Sun */
        kb_circle(cx, cy, r / 2, col);
        cv_line(cx - r, cy, cx + r, cy, col);
        cv_line(cx, cy - r, cx, cy + r, col);
        cv_line(cx - r * 2 / 3, cy - r * 2 / 3, cx + r * 2 / 3, cy + r * 2 / 3, col);
        cv_line(cx - r * 2 / 3, cy + r * 2 / 3, cx + r * 2 / 3, cy - r * 2 / 3, col);
    } else if (m == 1u) { /* Moon */
        kb_circle(cx, cy, r - 1, col);
        kb_circle(cx + r / 2, cy - 2, r - 2, KB_TOP_BG);
    } else if (m == 2u) { /* Compass */
        kb_ring(cx, cy, r, 2, col);
        kb_tri(cx, cy - 1, r / 2, col);
    } else { /* Sparkle */
        kb_star(cx, cy, r, col);
    }
}

static void kb_sec_icon(uint8_t sec, int32_t x, int32_t y, int32_t w, int32_t h, int hot)
{
    uint16_t col = hot ? KB_SEC_COL[sec % 6u] : kb_dim(KB_SEC_COL[sec % 6u]);
    if (sec == 0u) { /* Verse wave */
        int32_t mid = y + h / 2;
        cv_line(x + 1, mid, x + w / 3, mid - h / 5, col);
        cv_line(x + w / 3, mid - h / 5, x + 2 * w / 3, mid + h / 5, col);
        cv_line(x + 2 * w / 3, mid + h / 5, x + w - 1, mid, col);
    } else if (sec == 1u) { /* Build rising bars */
        int32_t b, bw = w / 4;
        if (bw < 2) bw = 2;
        for (b = 0; b < 4; b++) {
            int32_t bh = h * (25 + b * 24) / 100;
            cv_rect(x + b * bw, y + h - bh, bw - 1, bh, col);
        }
    } else if (sec == 2u) { /* Drop full block */
        cv_rect(x + 1, y + h / 8, w - 2, h - h / 8, col);
    } else if (sec == 3u) { /* Chorus base + star */
        cv_rect(x + 1, y + h / 2, w - 2, h / 2, col);
        kb_star(x + w / 2, y + h / 4, w / 4, col);
    } else if (sec == 4u) { /* Interlude cloud */
        kb_circle(x + w / 3, y + h / 2 + 2, w / 4, col);
        kb_circle(x + 2 * w / 3, y + h / 2, w / 4 + 1, col);
    } else { /* Break gap brackets */
        cv_rect(x + 1, y + h / 4, 3, h * 3 / 4, col);
        cv_rect(x + w - 4, y + h / 4, 3, h * 3 / 4, col);
    }
}

static void kb_arc(int32_t cx, int32_t cy, int32_t r, float frac, uint16_t col)
{
    int32_t steps = 28, i;
    int32_t max_i = (int32_t)(frac * (float)steps);
    for (i = 0; i <= steps; i++) {
        /* 270 deg sweep from bottom-left (0.375 turns) clockwise to bottom-right (1.125 turns) */
        float turns = 0.375f + ((float)i / (float)steps) * 0.75f;
        float ca = fm_sin_turns(turns + 0.25f);
        float sa = fm_sin_turns(turns);
        int32_t px = cx + (int32_t)(ca * (float)r);
        int32_t py = cy + (int32_t)(sa * (float)r);
        uint16_t pc = i <= max_i ? col : KB_TRACK;
        cv_rect(px - 1, py - 1, 3, 3, pc);
    }
}

enum {
    IC_CHAIN, IC_TARGET, IC_FILTER, IC_CLOUD, IC_VOL, IC_DOTS, IC_WAVE,
    IC_STAIRS, IC_SPEED, IC_BOLT, IC_MOOD, IC_WHEEL, IC_PLANET, IC_HEART
};

static void kb_gauge_icon(uint8_t ic, int32_t cx, int32_t cy, uint16_t col)
{
    if (ic == IC_CHAIN) {
        kb_ring(cx - 4, cy, 4, 2, col); kb_ring(cx + 4, cy, 4, 2, col);
    } else if (ic == IC_TARGET) {
        kb_ring(cx, cy, 6, 2, col); kb_circle(cx, cy, 2, col);
    } else if (ic == IC_FILTER) {
        cv_line(cx - 7, cy + 4, cx, cy - 5, col); cv_line(cx, cy - 5, cx + 7, cy + 4, col);
    } else if (ic == IC_CLOUD) {
        kb_circle(cx - 3, cy + 1, 4, col); kb_circle(cx + 3, cy - 1, 5, col);
    } else if (ic == IC_VOL) {
        cv_rect(cx - 7, cy + 1, 3, 5, col); cv_rect(cx - 1, cy - 2, 3, 8, col); cv_rect(cx + 5, cy - 5, 3, 11, col);
    } else if (ic == IC_DOTS) {
        kb_circle(cx - 6, cy, 2, col); kb_circle(cx, cy, 2, col); kb_circle(cx + 6, cy, 2, col);
    } else if (ic == IC_WAVE) {
        cv_line(cx - 7, cy, cx - 3, cy - 5, col); cv_line(cx - 3, cy - 5, cx + 3, cy + 5, col); cv_line(cx + 3, cy + 5, cx + 7, cy, col);
    } else if (ic == IC_STAIRS) {
        cv_rect(cx - 7, cy + 2, 4, 4, col); cv_rect(cx - 2, cy - 1, 4, 7, col); cv_rect(cx + 3, cy - 4, 4, 10, col);
    } else if (ic == IC_SPEED) {
        kb_tri(cx - 3, cy, 4, col); kb_tri(cx + 4, cy, 4, col);
    } else if (ic == IC_BOLT) {
        cv_line(cx + 2, cy - 6, cx - 4, cy + 1, col);
        cv_line(cx - 4, cy + 1, cx + 3, cy + 1, col);
        cv_line(cx + 3, cy + 1, cx - 2, cy + 6, col);
    } else if (ic == IC_MOOD) {
        kb_mood_icon(kb_song.mood, cx, cy, 6, col);
    } else if (ic == IC_WHEEL) {
        kb_circle(cx, cy, 6, KB_ROOT_COL[kb_song.root % 12u]);
    } else if (ic == IC_PLANET) {
        kb_planet(kb_song.genre, cx, cy, 6, col);
    } else { /* Heart (BPM) */
        int32_t hy;
        kb_circle(cx - 3, cy - 2, 3, col);
        kb_circle(cx + 3, cy - 2, 3, col);
        for (hy = 0; hy <= 5; hy++) {
            int32_t hw = 6 - hy;
            cv_rect(cx - hw, cy + hy, hw * 2 + 1, 1, col);
        }
    }
}

static void kb_draw_screen(uint8_t mode, uint8_t active_track, uint8_t drum_lane, uint8_t save_flash, uint32_t now_ms)
{
    uint32_t i;

    /* ---------------- BAND 1: TOP STATUS BAR (240 x 32) ---------------- */
    cv_begin(240, 32, KB_TOP_BG);
    for (i = 0; i < 4u; i++) {
        int on = (i == active_track);
        kb_shape((uint8_t)i, 16 + (int32_t)i * 20, 16, on ? 6 : 4, on ? KB_TRK_COL[i] : kb_dim(KB_TRK_COL[i]), on);
    }
    kb_planet(kb_song.genre, 128, 16, 8, KB_GENRE_COL[kb_song.genre % 6u]);
    kb_mood_icon(kb_song.mood, 162, 16, 7, KB_MOOD_COL[kb_song.mood % 4u]);
    kb_circle(190, 16, 6, KB_ROOT_COL[kb_song.root % 12u]);
    for (i = 0; i < 4u; i++) {
        int lit = kb_rt.playing && ((kb_rt.step >> 2) == i);
        cv_rect(206 + (int32_t)i * 8, 11, 6, 10, lit ? (kb_rt.recording ? KB_RED : KB_MINT) : KB_DIM);
    }
    cv_blit(0, 0);

    /* ---------------- BAND 2: MAIN ZERO-TEXT STAGE (240 x 126) ---------- */
    cv_begin(240, 126, KB_BG);
    if (save_flash) {
        kb_star(120, 63, 30, KB_YELLOW);
    } else if (mode == M_HOME) {
        /* 8 Live Song Sections across upper half */
        for (i = 0; i < 8u; i++) {
            int32_t bx = 8 + (int32_t)i * 28;
            if (kb_song.slots[i].used) {
                int cur = (kb_song.cur_slot == i);
                int q = (kb_rt.queued_slot == (int8_t)i);
                kb_sec_icon(kb_song.slots[i].sec, bx, 6, 24, 34, cur);
                if (cur || (q && ((now_ms / 180u) & 1u))) {
                    uint16_t fc = cur ? C_WHITE : KB_YELLOW;
                    cv_rect(bx - 1, 5, 26, 2, fc);
                    cv_rect(bx - 1, 40, 26, 2, fc);
                    cv_rect(bx - 1, 5, 2, 36, fc);
                    cv_rect(bx + 23, 5, 2, 36, fc);
                }
            } else {
                cv_rect(bx + 2, 34, 20, 4, KB_DIM);
            }
        }
        /* SHROOM Mushroom Trio + Live Audio Oscilloscope */
        {
            int32_t bounce = kb_rt.playing && (kb_rt.step & 3u) == 0u ? -3 : 0;
            /* Center hero mushroom */
            cv_rect(114, 72 + bounce, 12, 20, KB_MINT);
            kb_circle(120, 68 + bounce, 16, KB_MINT);
            cv_rect(100, 74 + bounce, 40, 14, KB_BG);
            cv_rect(114, 74 + bounce, 12, 18, KB_MINT);
            kb_circle(113, 62 + bounce, 3, KB_BG);
            kb_circle(125, 59 + bounce, 2, KB_BG);
            /* Live Oscilloscope trace */
            {
                uint16_t wc = kb_rt.punch_mask ? KB_YELLOW : KB_MINT;
                int32_t px = 8, py = 96;
                for (i = 0; i < 64u; i++) {
                    int32_t nx = 8 + (int32_t)(i * 224u / 63u);
                    int32_t ny = 96 + (kb_rt.playing ? ((int32_t)kb_rt.scope[i] / 2) : 0);
                    if (ny < 50) ny = 50;
                    if (ny > 112) ny = 112;
                    if (i > 0u) cv_line(px, py, nx, ny, wc);
                    px = nx; py = ny;
                }
            }
        }
        /* Macro Automation Sweep OR 4-Bar Chord Crystals */
        if (kb_rt.macro_active) {
            uint16_t mc = KB_TRANS_COL[(kb_rt.macro_active - 1u) & 3u];
            cv_rect(8, 114, 224, 7, KB_DIM);
            cv_rect(8, 114, (int32_t)((uint32_t)kb_rt.macro_prog * 224u / 100u), 7, mc);
        } else {
            uint8_t p = kb_song.slots[kb_song.cur_slot & 15u].used ? kb_song.slots[kb_song.cur_slot & 15u].prog : kb_song.prog_idx;
            for (i = 0; i < 4u; i++) {
                uint8_t d = KB_PROGS[p % KB_N_PROGS][i];
                uint16_t cc = KB_ROOT_COL[(kb_song.root + KB_MOODS[kb_song.mood][d % 7u]) % 12u];
                cv_rect(10 + (int32_t)i * 56, 114, 50, 7, i == kb_rt.bar ? cc : kb_dim(cc));
            }
        }
    } else if (mode == M_SEQ) {
        static const uint16_t LCOL[4] = { KB_RED, KB_ORANGE, KB_YELLOW, KB_CYAN };
        uint32_t l, st;
        for (l = 0; l < 4u; l++) {
            int32_t ly = 16 + (int32_t)l * 23;
            int sel = (active_track == 0u && drum_lane == l);
            kb_shape((uint8_t)l, 13, ly, sel ? 6 : 4, sel ? LCOL[l] : kb_dim(LCOL[l]), 1);
            for (st = 0; st < 16u; st++) {
                int32_t sx = 29 + (int32_t)st * 13;
                int on = (kb_song.drum_bits[l] >> st) & 1u;
                int cur = kb_rt.playing && (kb_rt.step == st);
                kb_circle(sx, ly, cur ? 5 : on ? 4 : 2, cur ? C_WHITE : on ? LCOL[l] : ((st & 3u) == 0u ? KB_TRACK : KB_DIM));
            }
        }
        /* Bass Groove Bars */
        for (st = 0; st < 16u; st++) {
            int8_t bo = kb_song.bass_off[st];
            if (bo >= 0) {
                int32_t bh = 6 + (int32_t)bo;
                if (bh > 20) bh = 20;
                cv_rect(26 + (int32_t)st * 13, 122 - bh, 7, bh, active_track == 1u ? KB_CYAN : kb_dim(KB_CYAN));
            }
        }
    } else if (mode == M_ARP) {
        static const uint8_t PTS[6][5] = {
            {75, 55, 35, 15, 15}, {15, 35, 55, 75, 75}, {75, 45, 15, 45, 75},
            {70, 20, 55, 12, 65}, {45, 18, 72, 28, 60}, {45, 45, 45, 45, 45}
        };
        uint8_t p = kb_song.arp_pat % 6u;
        for (i = 0; i < 4u; i++) {
            cv_line(32 + (int32_t)i * 44, PTS[p][i], 32 + (int32_t)(i + 1u) * 44, PTS[p][i + 1u], KB_YELLOW);
        }
        for (i = 0; i < 5u; i++) {
            int hit = kb_rt.playing && ((kb_rt.arp_step % 5u) == i);
            kb_tri(32 + (int32_t)i * 44, PTS[p][i], hit ? 8 : 5, hit ? C_WHITE : KB_YELLOW);
        }
        for (i = 0; i < 7u; i++) {
            int anc = (i == 0u || i == 3u || i == 4u);
            int hot = (kb_rt.held_chord == (int8_t)i) || (kb_rt.latched_chord == i);
            kb_tri(24 + (int32_t)i * 32, 106, hot ? 9 : anc ? 7 : 5, hot ? C_WHITE : anc ? KB_YELLOW : kb_dim(KB_YELLOW));
        }
    } else if (mode == M_GLO) {
        /* 12-Color Root Ring + Center Floating Genre Planet + Mood Badge */
        for (i = 0; i < 12u; i++) {
            float turns = (float)i / 12.0f - 0.25f;
            int32_t rx = 120 + (int32_t)(fm_sin_turns(turns + 0.25f) * 46.0f);
            int32_t ry = 64 + (int32_t)(fm_sin_turns(turns) * 46.0f);
            int sel = (i == kb_song.root);
            kb_circle(rx, ry, sel ? 9 : 6, sel ? KB_ROOT_COL[i] : kb_dim(KB_ROOT_COL[i]));
        }
        kb_planet(kb_song.genre, 120, 64, 16, KB_GENRE_COL[kb_song.genre % 6u]);
        kb_mood_icon(kb_song.mood, 204, 24, 12, KB_MOOD_COL[kb_song.mood % 4u]);
    } else if (mode == M_EDIT) {
        /* Selected Stamp + Transition Arrow + 4-Block Progression */
        kb_sec_icon(kb_song.stamp_sec, 18, 10, 44, 30, 1);
        {
            uint16_t tc = KB_TRANS_COL[kb_song.stamp_trans & 3u];
            cv_rect(74, 24, 28, 3, tc);
            cv_line(94, 18, 102, 25, tc);
            cv_line(94, 32, 102, 25, tc);
        }
        for (i = 0; i < 4u; i++) {
            uint8_t d = KB_PROGS[kb_song.prog_idx % KB_N_PROGS][i];
            int32_t bh = 12 + (int32_t)d * 4;
            uint16_t cc = KB_ROOT_COL[(kb_song.root + KB_MOODS[kb_song.mood][d % 7u]) % 12u];
            cv_rect(120 + (int32_t)i * 26, 44 - bh, 20, bh, cc);
        }
        /* 16-Slot Song Mountainscape */
        for (i = 0; i < 16u; i++) {
            int32_t sx = 8 + (int32_t)i * 14;
            if (kb_song.slots[i].used)
                kb_sec_icon(kb_song.slots[i].sec, sx, 64, 12, 52, i == kb_song.cur_slot);
            else
                cv_rect(sx, 104, 12, 12, KB_DIM);
            if (i == kb_song.cur_slot) {
                cv_rect(sx - 1, 62, 14, 2, C_WHITE);
                cv_rect(sx - 1, 116, 14, 2, C_WHITE);
            }
        }
    } else {
        /* FX / ENV / LFO Animated Energy Rings */
        uint16_t ec = mode == M_FX ? KB_ORANGE : mode == M_ENV ? KB_CYAN : KB_PURPLE;
        int32_t pulse = (int32_t)((now_ms / 60u) % 10u);
        if (pulse > 5) pulse = 10 - pulse;
        kb_ring(120, 63, 46 + pulse, 2, kb_dim(ec));
        kb_ring(120, 63, 30 + pulse, 3, ec);
        kb_shape(mode == M_FX ? 3u : mode == M_ENV ? 2u : 0u, 120, 63, 14 + pulse / 2, ec, 1);
    }
    cv_blit(0, 32);

    /* ---------------- BAND 3: 4 COLORED ARC-GAUGE CARDS (240 x 82) ------ */
    cv_begin(240, 82, KB_BG);
    {
        uint8_t icons[4];
        float vals[4];
        if (mode == M_HOME) {
            icons[0] = kb_song.chain_play ? IC_CHAIN : IC_TARGET; vals[0] = kb_song.chain_play ? 1.0f : 0.25f;
            icons[1] = IC_FILTER; vals[1] = (float)kb_song.fx_filter * 0.01f;
            icons[2] = IC_CLOUD;  vals[2] = (float)kb_song.fx_space * 0.01f;
            icons[3] = IC_VOL;    vals[3] = (float)kb_song.track_vol[active_track] * 0.01f;
        } else if (mode == M_SEQ) {
            uint32_t cnt = 0, b;
            for (b = 0; b < 16u; b++) cnt += (kb_song.drum_bits[drum_lane] >> b) & 1u;
            icons[0] = IC_DOTS; vals[0] = (float)cnt * (1.0f / 16.0f);
            icons[1] = IC_WAVE; vals[1] = (float)kb_song.lfo_swing * (1.0f / 42.0f);
            icons[2] = IC_BOLT; vals[2] = (float)kb_song.env_tone * 0.01f;
            icons[3] = IC_VOL;  vals[3] = (float)kb_song.track_vol[active_track] * 0.01f;
        } else if (mode == M_ARP) {
            icons[0] = IC_STAIRS; vals[0] = (float)(kb_song.arp_pat + 1u) * (1.0f / 6.0f);
            icons[1] = IC_SPEED;  vals[1] = (float)(kb_song.arp_div + 1u) * (1.0f / 3.0f);
            icons[2] = IC_BOLT;   vals[2] = (float)kb_song.arp_octs * 0.5f;
            icons[3] = IC_CLOUD;  vals[3] = (float)kb_song.arp_gate * 0.01f;
        } else if (mode == M_GLO) {
            icons[0] = IC_MOOD;   vals[0] = (float)(kb_song.mood + 1u) * 0.25f;
            icons[1] = IC_WHEEL;  vals[1] = (float)(kb_song.root + 1u) * (1.0f / 12.0f);
            icons[2] = IC_PLANET; vals[2] = (float)(kb_song.genre + 1u) * (1.0f / 6.0f);
            icons[3] = IC_HEART;  vals[3] = (float)(kb_song.bpm - 68u) * (1.0f / 92.0f);
        } else if (mode == M_EDIT) {
            icons[0] = IC_STAIRS; vals[0] = (float)(kb_song.stamp_sec + 1u) * (1.0f / 6.0f);
            icons[1] = IC_DOTS;   vals[1] = (float)(kb_song.prog_idx + 1u) * 0.2f;
            icons[2] = IC_BOLT;   vals[2] = (float)(kb_song.stamp_trans + 1u) * 0.25f;
            icons[3] = kb_song.chain_play ? IC_CHAIN : IC_TARGET; vals[3] = kb_song.chain_play ? 1.0f : 0.25f;
        } else if (mode == M_FX) {
            icons[0] = IC_FILTER; vals[0] = (float)kb_song.fx_filter * 0.01f;
            icons[1] = IC_CLOUD;  vals[1] = (float)kb_song.fx_space * 0.01f;
            icons[2] = IC_WAVE;   vals[2] = (float)kb_song.fx_delay * 0.01f;
            icons[3] = IC_BOLT;   vals[3] = (float)kb_song.fx_drive * 0.01f;
        } else if (mode == M_ENV) {
            icons[0] = IC_CLOUD; vals[0] = (float)kb_song.env_decay * 0.01f;
            icons[1] = IC_MOOD;  vals[1] = (float)kb_song.env_tone * 0.01f;
            icons[2] = IC_VOL;   vals[2] = (float)kb_song.env_thick * 0.01f;
            icons[3] = IC_WAVE;  vals[3] = (float)kb_song.env_space * 0.01f;
        } else {
            icons[0] = IC_WAVE;   vals[0] = (float)kb_song.lfo_swing * (1.0f / 42.0f);
            icons[1] = IC_BOLT;   vals[1] = (float)kb_song.lfo_wobble * 0.01f;
            icons[2] = IC_STAIRS; vals[2] = (float)kb_song.lfo_weave * 0.01f;
            icons[3] = IC_DOTS;   vals[3] = (float)kb_song.lfo_var * 0.01f;
        }

        for (i = 0; i < 4u; i++) {
            int32_t cx = 31 + (int32_t)i * 59;
            uint16_t col = KB_KNOB_COL[i];
            int32_t barw = (int32_t)(fm_clampf(vals[i], 0.0f, 1.0f) * 38.0f);
            if (barw < 4) barw = 4;
            cv_rect(cx - 27, 4, 54, 74, KB_CARD_BG);
            kb_arc(cx, 36, 17, fm_clampf(vals[i], 0.0f, 1.0f), col);
            kb_gauge_icon(icons[i], cx, 36, col);
            cv_rect(cx - 19, 64, 38, 6, KB_TRACK);
            cv_rect(cx - 19, 64, barw, 6, col);
        }
    }
    cv_blit(0, 158);
}
