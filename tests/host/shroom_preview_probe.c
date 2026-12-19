// SPDX-License-Identifier: MPL-2.0
/* C4 from Harmony and from a preview on T4 must release independently.
 * Cover preview held across START as well as a preview played over a chord. */
#define main sequencer_tests
#include "seq_test.c"
#undef main

static int overlap(int preview_first_on, int preview_first_off)
{
    const int note = 60;
    cur = preview_first_off ? "preview-off-first" : "harmony-off-first";
    reset();
    S.send_notes = 1;
    par[3][TP_CHAN] = 1;
    if (preview_first_on) {
        seq_preview(&S, 3, note, 1);
        seq_keys_live(&S, 0, &sink);
    }
    S.hm.out = 4;
    S.hm.queued.count = 1;
    S.hm.queued.block[0] = (hm_block_t){19, 0, 0, 2,0};
    S.hm.request = HM_MOVE;
    start();
    run(L16);
    CHECK(S.hm.sounding && count(E_ON, 3) == 4 + preview_first_on);
    ev_t *chord = NULL;
    for (int i = preview_first_on; i < 4 + preview_first_on; i++)
        if (nth(E_ON, 3, i)->a == note)
            chord = nth(E_ON, 3, i);
    CHECK(chord);
    if (!preview_first_on) {
        seq_preview(&S, 3, note, 1);
        seq_keys_live(&S, 0, &sink);
    }
    ev_t *preview = nth(E_ON, 3, preview_first_on ? 0 : 4);
    CHECK(preview && preview->a == note && !count(E_OFF, 3));

    for (int i = 0; i < 2; i++) {
        int end_preview = (i == 0) == preview_first_off;
        if (end_preview) {
            seq_preview(&S, 3, note, 0);
            seq_keys_live(&S, 0, &sink);
        } else {
            S.hm.request = HM_OFF;
            run(256);
        }
        if (i == 0) {
            CHECK(count(E_OFF, 3) == (end_preview ? 1 : 4));
            for (int j = 0; j < count(E_OFF, 3); j++)
                if (nth(E_OFF, 3, j)->tag == (end_preview ? chord : preview)->tag) {
                    printf("FAIL %s: T4 C4 Harmony=0x%x preview=0x%x, first release also matches other source\n",
                           cur, chord->tag, preview->tag);
                    return 1;
                }
        }
    }
    CHECK(count(E_OFF, 3) == 5);
    int preview_off = 0, chord_off = 0;
    for (int j = 0; j < 5; j++) {
        preview_off += nth(E_OFF, 3, j)->tag == preview->tag;
        chord_off += nth(E_OFF, 3, j)->tag == chord->tag;
    }
    CHECK(preview_off == 1 && chord_off == 1);
    /* MIDI has no source tag. The existing re-trigger must leave no note hanging. */
    CHECK(midi_n(0x93) == 5 && midi_n(0x83) == 5);
    CHECK(!S.player[3].sent[note >> 5]);
    stop();
    printf("ok %s, %s\n", preview_first_on ? "preview-on-first" : "harmony-on-first", cur);
    return 0;
}

int main(void)
{
    int failed = 0;
    for (int first = 0; first <= 1; first++)
        for (int release = 0; release <= 1; release++)
            failed |= overlap(first, release);
    return failed;
}
