// SPDX-License-Identifier: MPL-2.0
#define main sequencer_tests
#include "seq_test.c"
#undef main
int main(void)
{
    cur="live-harmony-ext";
    reset();
    S.clock=SEQ_CLK_RECEIVE;
    S.hm.band.bass=2;
    S.hm.out=4;
    S.hm.queued.count=1;
    S.hm.queued.block[0]=(hm_block_t){0,0,0,2,0x5461};
    S.hm.request=HM_CHAIN;
    seq_ext_clock(&S);
    start();
    CHECK(S.hm.chord==0 && S.hm.active==HM_CHAIN);
    for(int tick=1;tick<=384;tick++) {
        if(tick==50 || tick==225) {
            S.hm.cue=5;
            S.hm.cue_chord=7;
        }
        if(tick==144 || tick==333) S.hm.cue=9;
        run(tick<192 ? 1102 : 919);
        seq_ext_clock(&S);
        seq_advance(&S,0,&sink);
        int chord=tick<96?0:tick<192?7:tick<288?5:tick<384?7:0;
        CHECK(S.ext);
        CHECK(S.hm.chord==chord);
        CHECK(S.hm.bass_note==36+chord);
        CHECK(S.hm.pos==tick/96%4);
        CHECK(S.hm.live==((tick/96)%2 ? 5 : 0));
        CHECK(count(E_ON,1)==1+tick/96);
        CHECK(count(E_ON,3)==3*(1+tick/96));
    }
    stop();
    CHECK(count(E_ON,1)==count(E_OFF,1) && count(E_ON,3)==count(E_OFF,3));
    puts("ok 384 MIDI clocks, 100 -> 120, C G F G C, no early event or hanging note");
    return 0;
}
