// SPDX-License-Identifier: MPL-2.0
#define main seq_existing_tests
#include "seq_test.c"
#undef main
#include "shroom_rhythm.h"
int main(void)
{
    cur="rhythm clocks";
    CHECK(rh_stops(0x8001u)==1 && rh_stops(0xffffu)==0);
    CHECK(rh_mask(RH_23)==0x4914u && rh_mask(RH_32)==0x1449u);
    CHECK(rh_mask(RH_STOPS)==0x4894u && rh_mask(255)==0xffffu);
    for (int r=0;r<RH_PULL23;r++) {
        reset();
        par[0][TP_PLAYER]=PL_ARP;
        par[0][TP_AP1]=32;
        par[0][TP_P1]=4;
        par[0][TP_P3]=1;
        S.player[0].arp_rhythm=r;
        int chord[]={60,64,67};
        for (int i=0;i<3;i++) seq_key(&S,0,chord[i],1,100);
        run_blocks(64*L16-L16/2);
        int played=0;
        for (int i=0;i<32;i++) if (rh_mask(r)>>(i%16)&1u) {
            ev_t *e=on_n(played);
            CHECK(e && near(e->t,11025u*i,2) && e->a==chord[played%3]);
            played++;
        }
        CHECK(count(E_ON,0)==played);
        for (int i=0;i<3;i++) seq_key(&S,0,chord[i],0,0);
        run(L16);
        CHECK(count(E_OFF,0)==played && count(E_ON,0)==played);
    }
    puts("ok rhythm clocks, pitch order, wrap and releases");
    return 0;
}
