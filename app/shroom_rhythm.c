// SPDX-License-Identifier: MPL-2.0
/* Print a variation into an unused pattern, then use the normal bar cue.
 * A cell is an eighth. Read only the source, especially at the wrap. */
static int rh_hit(const step_t *s, unsigned drum)
{
    return drum ? (kit_mask(s)&drum)!=0 : !step_empty(s);
}
static int rh_place(const tpat_t *src, int i, unsigned drum, int r)
{
    const int n=tp_len(src);
    if (i&1) return i;
    int j=((i>>1)+(r==RH_PULL32 ? 8 : 0))&15;
    int shift=0;
    if (j==0) shift=4;                         /* first beat on the two side */
    else if (j==8 || j==12) shift=2;           /* one or three on the three side */
    else if ((j==3 || j==10) &&
             !rh_hit(pat_st(&pats,src,(i+1)%n),drum) &&
             !rh_hit(pat_st(&pats,src,(i+2)%n),drum)) shift=2;
    for (int k=1;k<=shift;k++)
        if (rh_hit(pat_st(&pats,src,(i+n-k)%n),drum)) return i;
    return i-shift;
}
/* T1 kit keys 1 and 2. Work in sixteenths so an off-grid kick stays put.
 * Keep the bass line's durations and dynamics independent of the kit. */
static int rh_pair(const tpat_t *kit, int i, int r)
{
    int n=tp_len(kit);
    i%=n;
    unsigned now=kit_mask(pat_st(&pats,kit,i));
    if (r==RH_ANSWER) {
        if (!(i&15) && (now&1)) return 1;
        return !(now&3) && !(kit_mask(pat_st(&pats,kit,(i+n-1)%n))&3) &&
               kit_has(pat_st(&pats,kit,(i+n-2)%n),1);
    }
    if (!(now&1)) return 0;
    if (r==RH_SPACE)
        while (i&7) if (kit_has(pat_st(&pats,kit,--i),1)) return 0;
    return 1;
}
/* Two on-beat anchors, one optional upbeat. Never replace a note or
 * decorate a chord. Snapshot the conductor once for the entire pattern. */
static int rh_figure(const tpat_t *src, int i, int key, int scale)
{
    int n=tp_len(src);
    const step_t *a=pat_st(&pats,src,(i+n-2)%n), *b=pat_st(&pats,src,(i+2)%n);
    int x=a->note[0], y=b->note[0];
    if (!x || !y || a->nudge || b->nudge || a->len>8) return 0;
    for (int k=1;k<SN;k++) if (a->note[k] || b->note[k]) return 0;
    for (int j=i-1;j<=i+1;j++) if (!step_empty(pat_st(&pats,src,j%n))) return 0;
    if (scale_snap(x,key,scale)!=x || scale_snap(y,key,scale)!=y) return 0;
    int dir=y<x ? -1 : 1;
    int mid=scale_step(x,key,scale,dir);
    if (x==y) return mid>x ? mid : 0;
    return (mid-x)*dir>0 && (y-mid)*dir>0 && scale_step(mid,key,scale,dir)==y ? mid : 0;
}
static unsigned rh_lights(int t)
{
    int r=ui.pick_rhythm+1;
    if (r<RH_PULL23 || t>=NTRK) return rh_mask(r);
    if (r==RH_FIGURE) {
        if (is_drum(t) || pat_none(t)) return 0;
        unsigned bits=0;
        const tpat_t *pat=tpat(t);
        for (int i=0;i<32;i+=2)
            if (!step_empty(pat_st(&pats,pat,i%tp_len(pat))) ||
                ((i&2) && rh_figure(pat,i,seq.brain_key,seq.brain_scale))) bits|=1u<<(i/2);
        return bits;
    }
    if (r>=RH_KICK) {
        if (!t || is_drum(t) || !is_drum(0) || pat_none(0)) return 0;
        unsigned bits=0;
        for (int i=0;i<32;i++) if (rh_pair(tpat(0),i,r)) bits|=1u<<(i/2);
        return bits;
    }
    const tpat_t *src=tpat(t);
    int n=tp_len(src);
    unsigned drum=is_drum(t) ? 1u<<(ui.dsound%NDRUM) : 0, m=0;
    for (int i=0;i<32;i+=2)
        if (rh_hit(pat_st(&pats,src,i%n),drum))
            m |= 1u<<(((rh_place(src,i,drum,r)+32)/2)&15);
    return m;
}
/* A blank arrangement slot, with no page, settings, locks or scene reference.
 * In particular an automation-only pattern is not an empty destination. */
static int rh_slot(int t)
{
    tpat_t blank;
    pattern_init(&blank);
    unsigned taken=1u<<cur_pat(t);
    for (int k=0;k<NSCENE;k++) {
        int p=pats.scene[k].pat[t];
        if (pats.scene[k].used && p<NPATT) taken|=1u<<p;
    }
    for (int k=0;k<NLANE;k++) {
        const lane_t *l=&pats.lane[k];
        if (l->used && l->trk==t && l->pat<NPATT) taken|=1u<<l->pat;
    }
    for (int k=0;k<NSEQT;k++)
        if (wv_from(k)==t+1) taken|=1u<<wv_pat(k);
    for (int p=0;p<NPATT;p++)
        if (!(taken>>p&1u) && !memcmp(&blank,&pats.pat[t][p],sizeof blank)) return p;
    return -1;
}
static void rhythm_make(void)
{
    int t=sel_trk(), r=ui.pick_rhythm+1;
    if (t<0 || t>=NTRK || recording() || pat_none(t) || cued_pat(t)!=cur_pat(t) || ui.held) {
        say_no("RHYTHM","check pattern / REC");
        return;
    }
    const tpat_t *src=tpat(t);
    int n=tp_len(src), len=n==16 ? 32 : n, pull=r==RH_PULL23 || r==RH_PULL32;
    if (pats.song.meter!=MET_44 || src->scale!=TS_1 || src->lstart || (src->lend && src->lend<n) || len%32) {
        say_no("4/4 x1","1 or even bars");
        return;
    }
    const tpat_t *kit=0;
    if (r==RH_FIGURE) {
        if (is_drum(t) || proj.trk[t].par[TP_ENGINE]==EG_SLICE) { say_no("FIGURE","use melody"); return; }
    } else if (r>=RH_KICK) {
        if (!t || is_drum(t) || !is_drum(0) || pat_none(0) || cued_pat(0)!=cur_pat(0)) {
            say_no("NEED T1 KIT","select bass"); return;
        }
        kit=tpat(0);
        int kit_len=tp_len(kit);
        if (kit->scale!=TS_1 || kit->lstart || (kit->lend && kit->lend<kit_len) ||
            (kit_len!=16 && kit_len%32) || (len%kit_len && kit_len%len)) {
            say_no("T1 LENGTH","check loop"); return;
        }
        if (kit_len>len) len=kit_len;
    }
    int to=rh_slot(t);
    if (to<0) { say_no("NO FREE PATTERN",0); return; }
    if (pat_pages_free(&pats)<(len+PAGE_STEPS-1)/PAGE_STEPS) { say_no("NO ROOM",0); return; }
    for (int k=0;k<NLANE;k++) {
        const lane_t *l=&pats.lane[k];
        if (l->used && ((l->trk==t && l->pat==cur_pat(t)) || (kit && !l->trk && l->pat==cur_pat(0)))) {
            say_no("RHYTHM","use unlocked pattern");
            return;
        }
    }
    const unsigned drum=is_drum(t) ? 1u<<(ui.dsound%NDRUM) : 0;
    if (kit) {
        int any=0;
        for (int i=0;i<tp_len(kit);i++) {
            const step_t *k=pat_st(&pats,kit,i);
            if (k->comp || k->comp2 || k->cond) { say_no("T1","use plain steps"); return; }
            any |= rh_pair(kit,i,r);
        }
        if (!any) { say_no("NO MATCH","check kick"); return; }
    }
    int has=0, next=0, moved=0;
    for (int i=0;i<n;i++) {
        const step_t *s=pat_st(&pats,src,i);
        if (s->comp || s->comp2 || s->cond) { say_no("RHYTHM","use plain steps"); return; }
        has |= rh_hit(s,drum);
    }
    tpat_t *dst=&pats.pat[t][to];
    *dst=*src;
    memset(dst->pg,0,sizeof dst->pg);
    dst->lend=0;
    tp_len_set(dst,len);
    for (int i=0;i<len;i+=PAGE_STEPS) {
        pat_stw(&pats,dst,i);
        if (!pat_has(dst,i)) { pattern_init(dst); say_no("NO ROOM",0); return; }
    }
    if (drum) for (int i=0;i<len;i++) {
        step_t *d=pat_stw(&pats,dst,i);
        *d=*pat_st(&pats,src,i%n);
        kit_set(d,kit_mask(d)&~drum);
    }
    int key=seq.brain_key, scale=seq.brain_scale;
    for (int i=0;i<len;i++) {
        if (r==RH_FIGURE) {
            step_t *d=pat_stw(&pats,dst,i);
            *d=*pat_st(&pats,src,i%n);
            if ((i&3)==2) {
                int pitch=rh_figure(src,i,key,scale);
                if (pitch) {
                    int vel=pat_st(&pats,src,(i-2)%n)->vel;
                    *d=(step_t){.note={(uint8_t)pitch},.len=6,.vel=(uint8_t)(vel*3/4+1)};
                    moved=1;
                }
            }
            continue;
        }
        int pos=i;
        const step_t *s=0;
        if (pull) {
            s=pat_st(&pats,src,i%n);
            if (!rh_hit(s,drum)) continue;
            pos=(rh_place(src,i,drum,r)+len)%len;
            moved |= pos!=i;
        } else {
            if (kit) {
                if (!rh_pair(kit,i,r)) continue;
            } else if ((i&1) || !(rh_mask(r)>>((i/2)&15)&1u)) continue;
            if (has) {
                do {
                    s=pat_st(&pats,src,next);
                    next=(next+1)%n;
                } while (!rh_hit(s,drum));
            }
        }
        step_t *d=pat_stw(&pats,dst,pos);
        if (drum && kit_mask(d)) kit_set(d,kit_mask(d)|drum); /* shared velocity stays */
        else {
            if (s) *d=*s;                         /* pitch bundle, length, velocity, nudge */
            else d->vel=100;
            if (drum) kit_set(d,drum);
            else if (!s) d->note[0]=(uint8_t)clampi(key_note(WHITE_K[4]),1,127);
        }
    }
    if (r==RH_FIGURE && !moved) { pattern_init(dst); say_no("NO FIGURE","try C E E G"); return; }
    if (pull && !moved) { pattern_init(dst); say_no("NO SPACE","no notes moved"); return; }
    undo_run(U_RHYTHM,t,cur_scene(),cur_pat(t),0);
    pattern_pick(t,to);
    char name[8];
    num_s((uint32_t)to+1,s_cat(name,"P"));
    say(rh_names[r],name);
}
