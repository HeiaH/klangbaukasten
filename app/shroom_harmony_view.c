// SPDX-License-Identifier: MPL-2.0
static void harmony_name(char *text, uint8_t v)
{
    s_cat(s_cat(text,NOTE_NAME[v & 15]),hm_suffix[v >> 4]);
}
static void draw_live(void)
{
    hm_block_t b=live_key();
    unsigned active=seq.hm.live, cue=seq.hm.cue, held=seq.hm.held_chord;
    if (!begin_main(hash_u(hash_tag(0x4c4800u),b.move | b.root<<6 | active<<10 | cue<<14 | held<<18))) return;
    char t[32];
    s_cat(s_cat(s_cat(t,"LIVE   "),NOTE_NAME[b.root]),hm_moves[b.move].minor?"m":"");
    text_fit(4,0,&FONT_B,t,95,cap_ink[0]);
    if (active) {
        harmony_name(s_cat(t,"HOLD   "),held);
        text_r(235,0,&FONT_B,t,cap_ink[2]);
    }
    for (unsigned i=1;i<=8;i++) {
        int x=60*((i-1)%4), y=22+(LARGE?20:27)*((i-1)/4);
        b.degrees=i;
        harmony_name(t,i==active ? held : hm_chord(b,0));
        if (i==8) s_cat(t+s_len(t)," 8va");
        cv_round(x+1,y,58,LARGE?19:25,3,i==active?cap_ink[2]:K_PANEL);
        text_c(x+30,y+(LARGE?0:4),&FONT_B,t,i==active?CAP_BLACK:K_TEXT);
        if (i==cue || (cue==9 && i==active)) cv_rect(x+6,y+(LARGE?16:21),48,2,cap_ink[1]);
    }
    text_c(120,LARGE?63:80,&FONT_XS,cue==9?"RETURN ON 1":cue?"NEXT BAR":"W1 - W8",K_TEXT);
    if (!LARGE && active && !cue) text_c(120,98,&FONT_XS,"Tap held key to return",K_DIM);
    main_blit();
}
static __attribute__((noinline)) void draw_harmony(void)
{
    harmony_init();
    hm_block_t b = harmony.edit;
    hm_state_t *h = &seq.hm;
    const hm_move_t *m = &hm_moves[b.move];
    unsigned playing_slot = h->slot, pos = h->pos, mode = h->active, request = h->request;
    unsigned voice = h->out, chord = h->chord;
    uint32_t hash = hash_u(hash_tag(0x48434d31u),b.move | b.root<<8 | b.time<<12 | b.color<<16);
    hash = hash_u(hash,proj.harmony.count | harmony.selected<<4 | voice<<8 | playing_slot<<12 | pos<<16);
    hash = hash_u(hash,mode | request<<4 | chord<<8 | harmony.audition<<16);
    for (int i=0;i<proj.harmony.count;i++)
        hash = hash_u(hash,proj.harmony.block[i].root | proj.harmony.block[i].move<<8);
    hash=hash_u(hash,b.degrees);
    hash=hash_u(hash,harmony.owner | h->live<<8 | h->held_chord<<12);
    hash=hash_u(hash,harmony.build | harmony.target<<4 | harmony.key<<8 | harmony.degree<<16);
    if (!begin_main(hash)) return;
    char t[40];
    if (harmony.build) {
        char *end=num_s(harmony.owner+1,s_cat(t,"S"));
        end=s_cat(end," BUILD ");
        end=s_cat(end,NOTE_NAME[b.root]);
        end=s_cat(end,m->minor ? "m  " : "  ");
        int d=harmony.key && harmony.key<=8 ? harmony.key :
            harmony.key ? build_at(harmony.key-9) : harmony.degree;
        if (h->live) harmony_name(s_cat(end,"LIVE "),h->held_chord);
        else if (d) {
            hm_block_t temp=b;
            temp.degrees=d;
            end=s_cat(end,ui_label(m->minor ? "i\0ii\0III\0iv\0v\0VI\0VII\0i+" :
                "I\0ii\0iii\0IV\0V\0vi\0vii\0I+",d-1));
            harmony_name(s_cat(end," "),hm_chord(temp,0));
        }
        text_fit(4,0,&FONT_B,t,229,cap_ink[3]);
        for(int i=0;i<8;i++) {
            int x=60*(i%4), y=22+(LARGE?20:27)*(i/4);
            int hot=mode==HM_MOVE && pos==(unsigned)i && h->run.block[0].degrees;
            cv_round(x+1,y,58,LARGE?19:25,3,hot?cap_ink[2]:K_PANEL);
            num_s(9+i,s_cat(t,"W"));
            if (build_at(i)) harmony_name(t,hm_chord(b,i));
            text_fit(x+4,y+(LARGE?0:4),&FONT_XS,t,51,hot?CAP_BLACK:build_at(i)?K_TEXT:K_DIM);
            if(i==harmony.target) cv_rect(x+6,y+(LARGE?16:21),48,2,cap_ink[3]);
        }
        text_c(120,LARGE?63:80,&FONT_XS,"W1-8 + W9-16   SEL Add",K_TEXT);
        if (!LARGE) text_c(120,98,&FONT_XS,"W1 = I    EDIT > Chain",K_DIM);
        main_blit();
        return;
    }
    const char *status = request == HM_CHAIN ? "Cue chain" : request == HM_MOVE ? "Cue move" :
        mode == HM_CHAIN ? "Chain" : mode == HM_MOVE ? "Loop" : mode == HM_PREVIEW ? "Hear" : "EDIT";
    char *end=s_cat(s_cat(s_cat(t,NOTE_NAME[b.root]),m->minor?"m  ":"  "),status);
    if (mode==HM_CHAIN && !request) num_s(playing_slot+1,s_cat(end," "));
    if (mode && !request) {
        char n[16];
        harmony_name(n,(uint8_t)chord);
        s_cat(s_cat(t+s_len(t),"  "),n);
    }
    text_fit(4,0,&FONT_B,t,183,cap_ink[1]);
    s_cat(s_cat(t,"Out "),LINK_NAME[voice]);
    text_c(211,1,&FONT_XS,t,cap_ink[0]);
    /* Preview the editable move even while a different one is playing. */
    int count=b.degrees ? 8 : m->count;
    int base=mode==HM_MOVE && pos<(unsigned)count ? (int)pos/4*4 : 0;
    if (count>4) count=4;
    for (int i=0;i<count;i++) {
        if(b.degrees && !build_at(base+i)) continue;
        uint8_t v = hm_chord(b,base+i);
        int x=240*i/count, width=240/count;
        int on = mode && v==chord && (mode!=HM_MOVE || pos==(unsigned)(base+i));
        cv_round(x+1,21,width-3,21,4,on?cap_ink[2]:K_PANEL);
        harmony_name(t,v);
        text_fit(x+4,LARGE ? 22 : 24,&FONT_XS,t,width-8,on?CAP_BLACK:K_TEXT);
    }
    int y = LARGE ? 44 : 52;
    for (int i=0;i<HM_SLOTS;i++) {
        int x=30*i+1, used=i<proj.harmony.count, hot=mode==HM_CHAIN && playing_slot==(unsigned)i;
        cv_round(x,y,27,19,4,hot?cap_ink[2]:used?cap_well[0]:K_PANEL);
        if (used) {
            hm_block_t a = proj.harmony.block[i];
            s_cat(s_cat(t,NOTE_NAME[a.root]),hm_moves[a.move].minor?"m":"");
        } else num_s((unsigned)i+1,t);
        text_c(x+13,y+2,&FONT_XS,t,hot?CAP_BLACK:used?cap_ink[0]:K_DIM);
        if (used && i==harmony.selected) cv_rect(x+3,y+17,21,2,cap_ink[3]);
    }
    if (!LARGE) {
        text_c(120,76,&FONT_XS,"9 Add   10 Set   11 Del   12 Key",K_DIM);
        text_c(120,96,&FONT_XS,"13 Move  14 Chain  15 Off  16 Hear",K_TEXT);
    } else text_c(120,63,&FONT_XS,"13 Play 14 All 15 Off 16 Hear",K_TEXT);
    main_blit();
}

/* Four octaves from C3. Show the real inversion, even with Out muted. */
static void draw_band(void)
{
    harmony_init();
    int scene=harmony.scene, link=proj.band.link[scene];
    hm_state_t *h=&seq.hm;
    uint32_t flags=plat_lock();
    unsigned active=h->active, chord=h->chord, bass=h->bass_note;
    uint32_t notes=h->prior;
    plat_unlock(flags);
    if (!active) {
        chord=hm_chord(harmony.edit,0);
        notes=hm_voicing((uint8_t)chord,0,proj.band.voice);
    }
    uint32_t hash=hash_u(hash_tag(0x424e4431u),notes);
    hash=hash_u(hash,scene | link<<6 | proj.hm_out<<12 | proj.band.bass<<16 | cur_scene()<<20);
    hash=hash_u(hash,active | chord<<4 | bass<<12 | pats.scene[scene].used<<20);
    if (!begin_main(hash)) return;
    char t[40],n[16];
    harmony_name(n,(uint8_t)chord);
    s_cat(s_cat(t,active?"Now  ":"Try  "),n);
    text_fit(4,0,&FONT_B,t,123,cap_ink[1]);
    s_cat(s_cat(s_cat(t,LINK_NAME[proj.hm_out])," + "),LINK_NAME[proj.band.bass]);
    text_fit(135,1,&FONT_XS,t,100,cap_ink[0]);
    int height=LARGE?28:44;
    for (int i=0;i<28;i++) cv_rect(8+8*i,24,7,height,K_TEXT);
    static const uint8_t offset[12]={0,4,8,12,16,24,28,32,36,40,44,48};
    for (int pass=0;pass<2;pass++) {
        for (int i=0;i<48;i++) {
            int dx=offset[i%12], black=!!(dx&4), on=0;
            if (black!=pass) continue;
            for (uint32_t w=notes;w;w>>=8) if ((w&255u)==(unsigned)(48+i)) on=1;
            if (on || black) cv_rect(8+56*(i/12)+dx,24,black?6:7,black?height*3/5:height,on?cap_ink[1]:CAP_BLACK);
        }
    }
    char *end=num_s(scene+1,s_cat(t,"S"));
    s_cat(s_cat(s_cat(end,pats.scene[scene].used?"  >  ":" new  >  "),band_links[link]),scene==cur_scene()?"  *":"");
    text_fit(5,LARGE?56:75,&FONT_XS,t,160,cap_ink[3]);
    if (bass) {
        s_cat(s_cat(t,NOTE_NAME[bass%12]),"2");
        text_fit(190,LARGE?56:75,&FONT_XS,t,45,cap_ink[0]);
    }
    if (!LARGE) text_c(120,96,&FONT_XS,"1-8 Slot   16 Hear   > Harmony",K_DIM);
    main_blit();
}
