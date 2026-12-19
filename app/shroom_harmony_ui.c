// SPDX-License-Identifier: MPL-2.0
static void build_commit(int knob)
{
    int n=harmony.owner;
    if (n!=cur_scene() || recording()) { build_scene(); return; }
    if (!memcmp(&proj.local[n],&harmony.edit,sizeof harmony.edit)) return;
    if (!undo_run(U_BUILD,0,n,knob,knob ? UNDO_RUN_MS : 0)) undo.u.a.local[0]=proj.local[n];
    build_write(n,harmony.edit);
    mark_dirty();
}
static void harmony_turn(int k,int d)
{
    harmony_init();
    hm_block_t *b = &harmony.edit;
    if (harmony.build && !k) k=4;
    if (harmony.build && k==1) {
        b->move=d>0 ? 2 : 0;
    } else {
        if (k<2 && b->degrees) {
            harmony.previous=*b;
            harmony.undo=1;
            b->degrees=0;
            say("DRAFT REPLACED","HOME+REC UNDO");
        }
        int group=hm_moves[b->move].group;
        switch (k) {
        case 0: b->move=(uint8_t)harmony_first(clampi(group+d,0,HM_GROUPS-1)); break;
        case 1: b->move=(uint8_t)clampi(b->move+d,harmony_first(group),harmony_first(group+1)-1); break;
        case 2: b->color=(uint8_t)clampi(b->color+d,0,HM_COLORS-1); break;
        case 3: b->time=(uint8_t)clampi(b->time+d,0,HM_TIMES-1); break;
        default: b->root=(uint8_t)((b->root+12+d)%12); break;
        }
    }
    if (harmony.build && b->degrees) build_commit(k);
    harmony.audition=harmony.erase=0;
}
static void harmony_launch(int chain)
{
    if (chain && !proj.harmony.count) {say_no("EMPTY","W9 adds a move");return;}
    uint32_t flags=plat_lock();
    if (chain) seq.hm.queued=proj.harmony;
    else {
        seq.hm.queued.count=1;
        seq.hm.queued.block[0]=harmony.edit;
    }
    seq.hm.request=chain?HM_CHAIN:HM_MOVE;
    plat_unlock(flags);
    if (!playing()) {
        seq.song_on=0;
        engine_transport(3);
    }
}
/* The preview has its own key ownership. Drop it on key-up, even after
 * changing page. A different held degree cannot release the newest one. */
static void build_off(void)
{
    for(uint32_t n=harmony.heard;n;n>>=8) seq_preview(&seq,harmony.out,n&255,0);
    harmony.heard=harmony.key=harmony.live_preview=0;
}
static void hear_degree(int w,unsigned d,uint8_t chord,int live)
{
    build_off();
    if (!d) return;
    harmony.key=w+1;
    harmony.out=seq.hm.out ? seq.hm.out-1 : 2;
    harmony.live_preview=live;
    uint32_t notes=hm_voicing(chord,0,HV_CLOSE);
    if (d==8) notes=hm_upper(notes);
    if (!playing() && (live || !seq.hm.live)) seq.hm.ref=notes;
    harmony.heard=notes;
    for(;notes;notes>>=8) seq_preview(&seq,harmony.out,notes&255,1);
}
static void build_hear(int w,unsigned d)
{
    hm_block_t b=harmony.edit;
    b.degrees=d;
    hear_degree(w,d,hm_chord(b,0),0);
}
static void live_degree(int w)
{
    hm_state_t *h=&seq.hm;
    hm_block_t b=live_key();
    b.degrees=w+1;
    uint8_t chord=hm_chord(b,0);
    uint32_t flags=plat_lock();
    int d=h->live==w+1 ? 0 : w+1;
    int stopped=!seq.playing;
    if (stopped) {
        h->cue=0;
        h->live=d;
        h->held_chord=chord;
        h->ref=0;
    } else {
        h->cue_chord=chord;
        h->cue=d ? d : 9;
    }
    plat_unlock(flags);
    if (stopped) hear_degree(w,d,chord,1);
}
static void build_remember(void)
{
    harmony.previous=harmony.edit;
    harmony.undo=1;
}
static void build_put(int i,unsigned degree)
{
    if (!degree && (i>=8 || !build_at(i))) return;
    if (i>=8) {say_no("FULL","W9-16"); return;}
    hm_block_t *b=&harmony.edit;
    harmony.audition=0;
    b->degrees=(b->degrees & ~(15u<<(4*i))) | degree<<(4*i);
    harmony.target=i;
    build_commit(0);
}
static void build_key(int w)
{
    int i=w-8;
    if (w<8) {
        harmony.degree=w+1;
        build_hear(w,w+1);
    } else if (!harmony.live_preview && harmony.key && harmony.key<=8 && (ui.keys>>WHITE_K[harmony.key-1]&1u))
        build_put(i,harmony.key);
    else {
        harmony.target=i;
        build_hear(w,build_at(i));
    }
}
static void harmony_load(int i)
{
    hm_block_t b=proj.harmony.block[i];
    if (harmony.edit.degrees && memcmp(&harmony.edit,&b,sizeof b)) {
        build_remember();
        say("DRAFT REPLACED","HOME+REC UNDO");
    }
    harmony.selected=i;
    harmony.audition=0;
    harmony.edit=b;
}
static void harmony_key(int w,int black)
{
    harmony_init();
    hm_chain_t *c=&proj.harmony;
    hm_block_t *b=&harmony.edit;
    int i=harmony.selected;
    if (w!=10) harmony.erase=0;
    if (w!=15) harmony.audition=0;
    if (black>=0) {
        if (harmony.build && black>=NTRK) return;
        if (black<NTRK) {
            if (is_drum(black) || is_midi(black) || proj.trk[black].par[TP_ENGINE]==EG_SLICE) {
                say_no("OUTPUT","choose synth");return;
            }
            if (black+1==proj.band.bass) {say_no("SMART BASS","choose other");return;}
            proj.hm_out=(uint8_t)(proj.hm_out==black+1?0:black+1);
            harmony_publish();
            mark_dirty();
            say("CHORD OUT",LINK_NAME[seq.hm.out]);
        } else {
            /* B9/B10/B11 select V, ii V or substitute. Repeat for major/minor. */
            int first=HM_BRIDGE+2*(black-7);
            b->move=(uint8_t)(first+(b->move==first));
            b->degrees=b->color=0;
        }
        return;
    }
    if (w<0) return;
    if (harmony.build && ui.page==P_PLAY2) { build_key(w); return; }
    if (w<HM_SLOTS) {
        if (w>=c->count) {say_no("EMPTY","W9 adds a move");return;}
        if (playing()) {
            harmony.cue=w+1;
            uint32_t f=plat_lock();
            seq.hm.queued.count=1;
            seq.hm.queued.block[0]=c->block[w];
            seq.hm.request=HM_MOVE;
            plat_unlock(f);
        } else harmony_load(w);
        return;
    }
    if ((w==9 || w==10) && i>=c->count) {say_no("EMPTY","W9 adds a move");return;}
    switch (w) {
    case 8:
        if (c->count>=HM_SLOTS) {say_no("CHAIN FULL","W10 replaces");return;}
        harmony.selected=c->count;
        c->block[c->count++]=*b;
        mark_dirty();say("ADDED",ui_label(hm_titles, b->move));break;
    case 9:
        c->block[i]=*b;mark_dirty();say("REPLACED",ui_label(hm_titles, b->move));break;
    case 10:
        if (!harmony.erase || plat_ms()-harmony.erase_at>1800) {
            harmony.erase=1;harmony.erase_at=plat_ms();say_no("REMOVE?","tap W11 again");return;
        }
        harmony.erase=0;
        for (int j=i;j+1<c->count;j++) c->block[j]=c->block[j+1];
        c->count--;
        for (int j=0;j<NSCENE;j++) {
            uint8_t l=proj.band.link[j];
            if (l==i+1 || (!c->count && l==HL_CHAIN)) proj.band.link[j]=HL_STOP;
            else if (l>i+1 && l<=HM_SLOTS) proj.band.link[j]--;
        }
        if (c->count) {
            if (i>=c->count) harmony.selected--;
            *b=c->block[harmony.selected];
        } else harmony.selected=0;
        mark_dirty();say("REMOVED","W14 reloads");break;
    case 11:
        set_tp(AUX_BRAIN,TP_E2,b->root);
        set_tp(AUX_BRAIN,TP_E3,hm_moves[b->move].minor?BS_MINOR:BS_MAJOR);
        say("NEW KEY",NOTE_NAME[b->root]);break;
    case 12: case 13: harmony_launch(w==13);break;
    case 14: seq.hm.request=HM_OFF;break;
    case 15:
        if (playing()) {say_no("HEAR","stop first");return;}
        if (!seq.hm.out && !proj.band.bass) {say_no("OUT OFF","black key: track");return;}
        if (b->degrees) {
            while(!build_at(harmony.audition)) harmony.audition=(harmony.audition+1)%8;
        }
        seq.hm.audition=hm_chord(*b,harmony.audition);
        harmony.audition=(uint8_t)((harmony.audition+1)%(b->degrees ? 8 : hm_moves[b->move].count));
        seq.hm.request=HM_PREVIEW;
        break;
    }
    if (w>=8 && w<=10) harmony_publish();
}

/* Only the yellow knob selects a destination. Turning it never recalls a scene. */
static void band_turn(int k,int d)
{
    harmony_init();
    hm_band_t *b=&proj.band;
    if (k==2) {
        harmony.scene=(uint8_t)clampi(harmony.scene+d,0,NSCENE-1);
        return;
    }
    if (!k) {
        int n=b->bass;
        do {
            n+=d;
            if (n<0 || n>NTRK) return;
        } while (n && (n==proj.hm_out || is_drum(n-1) || is_midi(n-1) || proj.trk[n-1].par[TP_ENGINE]==EG_SLICE));
        b->bass=(uint8_t)n;
    } else if (k==1) {
        b->voice=(uint8_t)clampi(b->voice+d,0,HV_COUNT-1);
    } else {
        int l=b->link[harmony.scene];
        do {
            l+=d;
            if (l<0 || l>HL_STOP) return;
        } while ((l>proj.harmony.count && l<HL_CHAIN) || (l==HL_CHAIN && !proj.harmony.count));
        b->link[harmony.scene]=(uint8_t)l;
    }
    harmony_publish();
    mark_dirty();
}
