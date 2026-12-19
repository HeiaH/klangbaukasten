// SPDX-License-Identifier: MPL-2.0
/* Included by pages.c. Only display live gestures, never the sequenced THROW lane. */
/* Key and Only share a physical source. Find the next matching row with wrap. */
static int next_route(int src)
{
    if (src > 28) src -= 24;
    if (src) for (int n = 1; n < 16; ++n) {
        int i = (live.row + n) % 16;
        int other = proj.routes[i][0];
        if (other == src || (src > 4 && other == src + 24)) return i + 1;
    }
    return 0;
}

static void throw_route_view(const int8_t *r, int next)
{
    char t[64], *e;
    char src[16], dest[16];
    route_labels(r, src, dest);
    int only = r[0] > 4 && live_only((r[0]-5)%24);
    num_s(live.row + 1, s_cat(t, "MATRIX  "));
    s_cat(t + s_len(t), " / 16");
    cv_text(7, 2, &LFONT_B, t, K_NOW);
    if (next) num_s(next, s_cat(t, "Also row "));
    text_r(233, 3, &LFONT_S, next ? t : "PRESETS  row", next ? K_TEXT : K_DIM);
    e = s_cat(s_cat(t, src), "  >  ");
    e = s_cat(e, dest);
    num_i(r[2], s_cat(e, r[2] > 0 ? "  +" : "  "));
    text_c(120, LY(28, 21), &LFONT_B, t, K_TEXT);

    if (r[3]) num_s(r[3], s_cat(t, "Hold Key "));
    else s_cat(t, "No gate");
    e = s_cat(t + s_len(t), "   /   ");
    s_cat(e, !r[0] ? "Route off" : only ? "Only: no throw" :
             r[0] > 4 ? "Key + throw" : r[0] == 1 && r[1] == 15 ? "Above 50%" : "Macro");
    text_c(120, LY(53, 42), &LFONT_S, t, K_DIM);
    if (r[1] >= 2 && r[1] < 10) {
        int track = r[1] - 2;
        e = num_s(track + 1, s_cat(t, "T"));
        s_cat(e, !wv_from(track) ? "  WEAVE: set FROM" : "  WEAVE: on 60 / off <50");
    } else if (r[0] > 4) {
        int key = (r[0] - 5) % 24;
        e = num_s(key + 1, s_cat(t, key < 12 ? "Drum " : "Melody "));
        s_cat(s_cat(e, only ? "  skips " : "  "), PUNCH_NAME[punch_of_key(key) & 15]);
    } else s_cat(t, "Tap key to assign");
    text_c(120, LY(77, 61), &LFONT_S, t, K_NOW);
    if (!LARGE) text_c(120, 100, F_CAP, "Tap again: Key / Only", K_DIM);
}

static void throws_view(uint32_t h)
{
    char t[64], *e;
    int left = live.armed ? seq_cue_left(&seq) : -1;
    int beats = left < 0 ? 0 : (left + 4) / 4;
    int map = routing();
    const int8_t *r = proj.routes[live.row];
    h = hash_u(h, live.target + live.row*32 + live.armed*512 + live.back*1024 + map*2048);
    h = hash_u(hash_u(h, live.keys), live.native);
    h = hash_u(h, seq.wv_macro | (beats << 16));
    int next = map ? next_route(r[0]) : 0;
    int targets = 0, shown[2];
    if (!map && !seq.wv_macro) {
        /* Use summed offsets after gate checks and cancellation, once per destination. */
        for (int d = 0; d < LIVE_DESTS; ++d) {
            if (!live.sent[d]) continue;
            if (targets < 2) {
                shown[targets] = d;
                h = hash_u(hash_u(h, d), (uint16_t)live.sent[d]);
            }
            ++targets;
        }
    }
    h = hash_u(h, map ? next : targets);
    if (map) {
        if (r[0] > 4) h = hash_u(h, live_only((r[0]-5)%24));
        for (int i = 0; i < 4; ++i) h = hash_u(h, (uint8_t)r[i]);
        if (r[1] >= 2 && r[1] < 10) h = hash_u(h, wv_from(r[1]-2));
    }
    if (!begin_main(h)) return;
    if (map) {
        throw_route_view(r, next);
        main_blit();
        return;
    }
    num_s(live.target + 1, s_cat(t, live.armed ? "DROP  S" : "TARGET  S"));
    cv_text(6, 1, &LFONT_B, t, K_NOW);
    if (beats) s_cat(num_s(beats, t), beats == 1 ? " beat" : " beats");
    else s_cat(t, live.back ? "BACK" : live.armed ? "next bar" : "PRESETS");
    text_r(234, 2, &LFONT_B, t, live.armed || live.back ? K_NOW : K_DIM);
    for (int row = 0; row < 2; ++row) {
        int y = LY(26, 20) + row * LY(21, 17);
        cv_text(5, y, F_CAP, row ? "MEL" : "DRM", K_DIM);
        for (int i = 0; i < 12; ++i) {
            int x = 30 + 17*i, key = row*12+i;
            int held = (live.keys >> key) & 1u;
            cv_round(x, y, 16, LY(18, 15), 2, held ? K_NOW : K_PANEL2);
            num_s(key + 1, t);
            text_c(x+8, cap_y(y, LY(18, 15), F_CAP), F_CAP, t, held ? K_BG : K_TEXT);
        }
    }
    e = t;
    int count = 0;
    for (int i = 0; i < 24; ++i) {
        if (!(live.keys & (1u << i))) continue;
        if (++count > 2) continue;
        if (count > 1) e = s_cat(e, "   ");
        e = num_s(i+1, e);
        e = s_cat(s_cat(e, " "), (live.native & (1u << i)) ? PUNCH_NAME[punch_of_key(i)&15] : "Only");
    }
    if (count > 2) num_s(count-2, s_cat(e, "  +"));
    if (!count) s_cat(t, "25 Back    26 Cancel    27 Drop");
    text_c(120, LY(70, 55), &LFONT_S, t, count ? K_NOW : K_TEXT);
    if (seq.wv_macro) {
        e = s_cat(t, "WV gate");
        for (int i = 0; i < NTRK; ++i)
            if (seq.wv_macro & (1u << i)) e = num_s(i+1, s_cat(e, " "));
        if (LARGE) cv_text(6, 70, F_CAP, t, K_NOW);
        else text_c(120, 95, &LFONT_S, t, K_NOW);
    } else if (targets) {
        int limit = LARGE ? 1 : 2;
        e = t;
        for (int i = 0; i < targets && i < limit; ++i) {
            int d = shown[i];
            if (i) e = s_cat(e, "    ");
            route_dest(d, e);
            e += s_len(e);
            if (!LARGE) e = num_i(live.sent[d], s_cat(e, live.sent[d] > 0 ? " +" : " "));
        }
        if (targets > limit) num_s(targets-limit, s_cat(e, "  +"));
        if (LARGE) cv_text(6, 70, F_CAP, t, K_NOW);
        else text_c(120, 95, &LFONT_S, t, K_NOW);
    } else if (!LARGE) {
        text_c(120, 95, F_CAP, count ? "25 Back    26 Cancel    27 Drop" : "Hold a key to throw", K_DIM);
    }
    main_blit();
}
