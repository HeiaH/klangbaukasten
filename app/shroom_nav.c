// SPDX-License-Identifier: MPL-2.0
/* A visit changes the controls on screen. track_select is the more
 * destructive operation for deliberately picking a different instrument. */
static void home_save(int to)
{
    if (home.depth == 4) {
        home.trail[1]=home.trail[2];
        home.trail[2]=home.trail[3];
        --home.depth;
    }
    home_pos_t *p=&home.trail[home.depth++];
    *p=(home_pos_t){.dest=to, .trk=proj.trk_sel, .inst=ui.last_inst, .page=ui.page,
        .live=seq_live, .write=step_write, .sound=ui.dsound, .oct=ui.oct,
        .bar=ui.bar, .want=ui.bar_want, .cut=ui.bar_cut, .hold=ui.bar_hold, .from=ui.mod_from};
    if (lst.open && !ui.held && lst.sel<lst.n) {
        p->list=1;
        p->sub=lst.sub;
        p->row=lst.sel;
        p->top=lst.top;
        p->kind=lst.row[lst.sel].kind;
        p->id=lst.row[lst.sel].id;
    }
}
static void home_leave(void)
{
    if (!is_aux(sel_trk()) && !mod_sel()) {
        int g=page_group(ui.page);
        if (g>0 && g<G_GLO) track_pages[sel_trk()][g-1]=ui.page;
    }
    /* A still-held Step must never toggle or stretch on the new page. */
    for (int k=0; k<NKEYS; k++)
        if (ui.kmode[k]==KM_STEP) ui.kmode[k]=KM_IDLE;
    smv.keys=0;
    smv.on &= smv.rot;
    ui.held=ui.len_key=ui.trickpg=ui.lockpg=0;
    ui.wv_step=0xff;
    ui.sl_keys=0;
    ui.mod_learn=0;
    ui.touched=-1;
    lst.open=lst.bt=0;
    seq_live=step_write=seq_tap_pending=0;
    latch_end();
}
static void home_return(void)
{
    const home_pos_t *p=&home.trail[--home.depth];
    proj.trk_sel=p->trk;
    ui.last_inst=p->inst;
    ui.mod_from=p->from;
    ui.page=p->page;
    ui.oct=p->oct;
    ui.dsound=p->sound;
    ui.bar=p->bar;
    ui.bar_cut=p->cut;
    ui.bar_want=p->want;
    ui.bar_hold=p->hold;
    int t=sel_trk();
    if (is_seqt(t) && ui.bar*16>=tp_len(tpat(t)))
        ui.bar=ui.bar_cut=(uint8_t)((tp_len(tpat(t))-1)/16);
    if (ui.page!=P_MOD && grp_index(ui.page)<0) {
        ui.page=(uint8_t)grp_page(page_group(ui.page),0);
        say_no("BACK","page changed");
        return;
    }
    seq_live=p->live;
    step_write=p->write;
    if (p->list && (p->sub<SM_PAGE || grp_index(p->sub-SM_PAGE)>=0)) {
        list_open();
        if (lst.open) {
            lst.sub=p->sub;
            lst.sel=p->row;
            lst.top=p->top;
            list_build();
            if (!lst.n) lst.open=0;
            else {
                if (lst.row[lst.sel].kind!=p->kind || lst.row[lst.sel].id!=p->id) {
                    list_first();
                    for (int r=0; r<lst.n; ++r)
                        if (lst.row[r].kind==p->kind && lst.row[r].id==p->id) { lst.sel=r; break; }
                }
                list_scroll(0);
            }
        }
    }
    say("BACK",ui_page_name());
    ui.msg_kind=AL_DONE;
}
static void home_jump(int b)
{
    int t=home_instrument();
    if (!home_ready()) {
        say_no("HOME LOCKED",recording() ? "stop REC first" : live.armed ? "B11 CANCEL" :
               ui.chordmode ? "SEQ exits chord" : "close editor");
        return;
    }
    if (b==B_SAVE && (lst.open || ui.keys)) {
        say_no("SPORE","release keys");
        return;
    }
    if (home_blocked(b,t)) {
        if (b==HOME_BACK) say_no("BACK","at start");
        else if (b==HOME_BASS) say_no("ROLE","no sounds here");
        else if (b==B_ARP) say_no("CHORD","use tonal track");
        else say_no("MIDI","use synth track");
        return;
    }
    if (b==HOME_BASS) { bass_open(t); return; }
    if (b==HOME_HARMONY) {
        harmony_init();
        harmony.build=1;
        build_scene();
    }
    if (b==B_SAVE) {
        track_select(t);
        latch_end();
        ask("SPORE: NEW SOUND?",act_scramble);
        return;
    }
    int brain=b==B_SEL || b==B_GLO || b==HOME_HARMONY || b==HOME_BAND;
    int target=brain ? AUX_BRAIN : t;
    int page=b==B_SEL ? P_ENGINE : b==B_GLO ? P_PLAY : b==HOME_HARMONY ? P_PLAY2 :
             b==HOME_BAND ? P_OSC2 : b==B_FX ? P_THROWS : b==B_ENV ? P_PLAY : b==B_SEQ ? P_BAR :
             b==B_EDIT ? P_ENGINE : b==B_LFO ? P_LFO : -1;
    int same=proj.trk_sel==target && page==ui.page && !lst.open;
    if (b==HOME_BACK || (same && home.depth && home.trail[home.depth-1].dest==b)) {
        home_leave();
        home_return();
        return;
    }
    if (same) { say(home_name[b],0); return; }
    home_save(b);
    home_leave();
    proj.trk_sel=(uint8_t)target;
    ui.last_inst=(uint8_t)t;
    if (page>=0) ui.page=(uint8_t)page;
    else if (b==B_ARP) {
        page_button(B_SEQ);
        learn.track=t+1;
        learn.mode=seq.player[t].grip_kind==2 ? 2 : 1;
        learn.n=learn.shape=0;
    }
    say(home_name[b], "HOME + W1  BACK");
    ui.msg_kind=AL_DONE;
}

/* HOME + the black key matching the track number. Preserve a return via W1,
 * including when the current page is a list or a WRITE grid. */
static void home_track(int t)
{
    if(!home_ready() || ui.rec_armed || ui.keys) { say_no("HOME LOCKED","finish edit"); return; }
    if(sel_trk()!=t || ui.page!=P_STEPS || lst.open || seq_live || step_write) {
        home_save(HOME_BASS+1+t);
        home_leave();
        track_select(t);
        ui.page=P_STEPS;
    }
    say(TRACK_NAME[t],home.depth ? "HOME + W1  BACK" : 0);
    ui.msg_kind=AL_DONE;
}
/* As in the sound browser, bypass step entry, recording, latch and MIDI
 * shortcut dispatch. Two snapped notes (or two kit keys) can share one voice. */
static void start_play(uint32_t keys)
{
    if(keys==preview.keys) return;
    uint32_t notes[4]={0};
    int key=seq.brain_key%12, scale=seq.brain_scale%NBS;
    preview.keys=keys;
    while(keys) {
        int k=__builtin_ctz(keys);
        keys &= keys-1;
        if(home.start==START_HARMONY) {
            int w=ordinal(WHITE_K,16,k);
            if(w<0) continue;
            for(int j=0;j<=4;j+=2) {
                int n=scale_step(48+key,key,scale,w+j);
                notes[n>>5] |= 1u<<(n&31);
            }
        } else {
            int n=is_drum(preview.track) ? key_sound(k) : scale_snap(key_note(k),key,scale);
            notes[n>>5] |= 1u<<(n&31);
        }
    }
    for(int i=0;i<4;i++) {
        unsigned changed=preview.notes[i]^notes[i];
        while(changed) {
            int b=__builtin_ctz(changed);
            engine_key(preview.track,32*i+b,notes[i]>>b&1u,127);
            changed &= changed-1;
        }
        preview.notes[i]=notes[i];
    }
}

/* Consume releases across HOME, role changes and back, even when HOME
 * comes up before the target. An unarmed press only auditions. */
static int start_input(uint32_t btn,uint32_t keys)
{
    if(playing() || recording() || ui.ask || lst.open) {
        start_play(0);
        home.start=0;
        ui_redraw();
        return 0;
    }
    uint32_t down=btn & ~home.buttons, fresh=keys & ~home.keys;
    home.buttons=btn;
    home.keys=keys;
    if(down || fresh) ui.act_t=sp_in_t=plat_ms();
    int pick=-1;
    for(int i=0;i<NE;i++) {
        int d=plat_enc(i);
        if(d && i>=EN_K1) pick=i-EN_K1;
    }
    if(btn || pick>=0) start_play(0);
    if(pick>=0) {
        static const uint8_t fallback[]={0,1,4,2};
        int t=fallback[pick];
        if(pick==3) {
            if(proj.hm_out) t=proj.hm_out-1;
        } else {
            unsigned mask=role_keys(pick);
            if(mask && !(mask>>BLACK_K[t]&1u)) t=ordinal(BLACK_K,NTRK,__builtin_ctz(mask));
        }
        preview.track=(uint8_t)t;
        home.start=START_BEAT+pick;
        home.armed=0;
        ui.act_t=sp_in_t=plat_ms();
        return 1;
    }
    if(down==(1u<<B_SEQ)) {
        home.start=home.start==START_CHOOSE ? 0 : START_CHOOSE;
        home.armed=0;
    } else if(down==(1u<<B_PLAY) && btn==down && !keys) {
        home.buttons=home.start=home.armed=0;
        ui_redraw();
        return 0;
    } else if(home.start>=START_BEAT) {
        if(down==HOME_BIT) home.armed=1;
        int i=home.start-START_BEAT;
        if(!home.armed && !btn) {
            uint32_t held=preview.keys & keys;
            if(i==3) {
                for(int w=0;w<16;w++) if(fresh>>WHITE_K[w]&1u) held=1u<<WHITE_K[w];
            } else held |= fresh;
            start_play(held);
        } else if(home.armed && !(btn & ~HOME_BIT) && fresh==(1u<<start_key(i))) {
            home.start=home.armed=0;
            if(i==3) home_jump(HOME_HARMONY);
            else home_track(preview.track);
        }
    } else if(!btn && fresh) {
        /* Direct start uses keyboard_down's ordinary KM_PLAY release path. */
        home.start=0;
        home.keys &= ~fresh;
        ui.keys=fresh;
        for(int k=0;k<NKEYS;k++) if(fresh>>k&1u) keyboard_down(k);
    } else if(down && !keys && !(down & (HOME_BIT | (1u<<B_REC) | (1u<<B_SAVE))) && btn==down && !(down & (down-1u))) {
        home.buttons=home.start=home.armed=0;
        ui_redraw();
        return 0;
    }
    if(!home.start) ui_redraw();
    return 1;
}

/* Remove navigation presses before local handlers see them. Their releases
 * are consumed too, including when HOME is released first. Keys already
 * sounding keep their original release path. */
static int home_input(uint32_t *buttons, uint32_t *notes)
{
    home.buttons &= *buttons;
    home.keys &= *notes;
    uint32_t btn=*buttons &= ~home.buttons;
    uint32_t keys=*notes &= ~home.keys;
    uint32_t down=btn & ~ui.btn, fresh=keys & ~ui.keys;
    /* SEL confirms on release. HOME cancels. Ignore unrelated gestures while
     * the preview owns the display, especially REC, SAVE and octave turns. */
    if (ui.ask && ui.ask_yes==quick_apply) {
        uint32_t allow=HOME_BIT;
        if (!(btn & HOME_BIT)) allow|=(1u<<B_SEL)|(1u<<B_PLAY);
        home.buttons|=down & ~allow;
        home.keys|=fresh;
        btn=*buttons &= ~home.buttons;
        keys=*notes &= ~home.keys;
        down&=btn;
        fresh=0;
    }
    int start=(down & HOME_BIT)!=0;
    /* A pending slot key saves on release. HOME cancels this gesture even
     * when SAVE itself was already released. Never re-evaluate a slot after
     * changing page. A scene's long-press action is similarly page-local. */
    if (start) {
        harmony.erase=0;
        int saving=(ui.btn & (1u<<B_SAVE)) && !(ui.btn_used & (1u<<B_SAVE));
        for (int k=0;k<NKEYS;k++) {
            if (ui.kmode[k]==KM_SAVE) saving=1;
            if (ui.kmode[k]==KM_SAVE || ui.kmode[k]==KM_SCENE) ui.kmode[k]=KM_IDLE;
        }
        if (saving) {
            home.buttons |= HOME_BIT | (1u<<B_SAVE);
            ui.btn_used |= 1u<<B_SAVE;
            say_no("SAVE","cancelled");
        } else if (ui.ask || learn.track) {
            /* Cancel is a complete gesture. No further effect until HOME up.
             * An unfinished Learn draft stays until its own K1/K4 decision. */
            if (ui.ask) ask_end(0);
            else say_no("CHORD","K1 set K4 exit");
            home.buttons |= HOME_BIT;
        } else if (ui.btn && !(ui.btn & (ui.btn-1u)) && (ui.btn & ui.btn_used) &&
                   plat_ms()-ui.btn_t[__builtin_ctz(ui.btn)]>=BUTTON_LONG_MS) {
            /* Ignore a consumed long press when HOME starts. */
            home.buttons |= ui.btn & btn;
            btn=*buttons &= ~ui.btn;
        }
    }
    if (home.buttons & HOME_BIT) {
        home.buttons |= down;
        home.keys |= fresh;
        *buttons &= ~home.buttons;
        *notes &= ~home.keys;
        return 1;
    }
    if (home.pinned && !home_ready()) home.pinned=0;
    if (!home.pinned && start) home.used=0;
    if (!home.pinned && home_held() && !(btn & HOME_BIT) && !home.used && home_ready()) {
        uint32_t ms=plat_ms()-ui.btn_t[B_HOME];
        if (ms>=HOME_OPEN_MS) ui.btn_used|=HOME_BIT;
        if (ms>=HOME_PIN_MS) {
            home.choose=0;
            home.pinned=1;
            home.focus=0;
            ui.msg_until=0;
            sp_msg("HOME",home_name[home_order[0]],ANN_NOW);
        }
    }
    int pinned=home.pinned;
    if (!pinned && !(btn & HOME_BIT)) return 0;
    uint32_t other=pinned ? down : down & ~HOME_BIT;
    if (!(other || fresh)) {
        if (start && (ui.ask || (ui.btn & ~HOME_BIT))) home.used=1;
        return 0;
    }
    if (!pinned && !start && !fresh && other && !(other & (other-1u)) &&
        (other & ~((1u<<B_PLAY)-1u))) return 0;
    if (!pinned && (btn & ~other & ~HOME_BIT)) {
        home.keys |= fresh;
        *notes &= ~fresh;
        return 0;
    }
    home.pinned=0;
    home.used=1;
    seq_tap_pending=0;
    sp_in_t=plat_ms();
    if (pinned && other==(1u<<B_PLAY) && !fresh) return 0; /* transport */
    if (!pinned) {
        ui.btn_used |= HOME_BIT;
        if (start) other |= HOME_BIT;
    }
    home.buttons |= other;
    home.keys |= fresh;
    *buttons &= ~other;
    *notes &= ~fresh;
    if (!pinned && start) other &= ~HOME_BIT;
    if (pinned && other==HOME_BIT && !fresh) return 1;
    int b=-1;
    if (other && !(other & (other-1u)) && !fresh) b=__builtin_ctz(other);
    if (!other)
        for (int i=0;i<4;i++)
            if (fresh==(1u<<WHITE_K[i])) b=HOME_BACK+i;
    if (!other && fresh) {
        if (fresh==(1u<<WHITE_K[4]) && harmony_page() && harmony.build) {
            if (!recording()) build_put(harmony.target,0);
            return 1;
        }
        for (int i=0;i<4;i++)
            if (fresh==(1u<<(i==3 ? WHITE_K[4] : BLACK_K[8+i]))) { quick_edit(i); return 1; }
    }
    if (!other && fresh)
        for (int t=0;t<NTRK;t++)
            if (fresh==(1u<<BLACK_K[t])) { home_track(t); return 1; }
    if (b<0 || (other && b>B_SEQ) ||
        (b==B_SAVE && (pinned || start)) || ui.ask)
        say_no("HOME","choose one target");
    else home_jump(b);
    return 1;
}
static void home_turn(int d)
{
    int n=(int)sizeof home_order, targets=0;
    int dir=d>0 ? 1 : -1;
    for (int j=0; j<n; ++j) targets+=!home_blocked(home_order[j],home_instrument());
    d%=targets;
    /* The cursor never invites a tap on a locked destination. */
    while (d) {
        do home.focus=(uint8_t)((home.focus+n+dir)%n);
        while (home_blocked(home_order[home.focus],home_instrument()));
        d-=dir;
    }
    sp_msg(home_name[home_order[home.focus]],home_label[home_order[home.focus]],ANN_NOW);
}
