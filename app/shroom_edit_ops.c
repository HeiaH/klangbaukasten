// SPDX-License-Identifier: MPL-2.0
/* Capture the page, track and pattern before asking. An external scene
 * change during confirmation must never redirect an edit to another song part. */
static unsigned quick_scene_mask(const scene_t *s)
{
    unsigned m=0;
    for (int i=0;i<NTRK;i++) if (s->used && s->pat[i]!=PAT_NONE && !(s->mute>>i&1)) m|=1u<<i;
    return m;
}
static int quick_size(int kind) { return kind==QE_STEP ? 1 : 16; }

static void quick_apply(void)
{
    quick_clip_t *c=&quick.src;
    int t=quick.tr, dest=quick.pos, op=quick.op;
    if (cur_scene()!=quick.scene || recording() || sel_trk()!=t) goto changed;
    if (c->kind==QE_SCENE) {
        if (ui.page!=P_ARRANGE || (op==QE_DUP && pats.scene[dest].used)) goto changed;
        undo_run(U_QUICK_SCENE,0,dest,0,0);
        undo.u.a.scene[0]=pats.scene[dest];
        undo.rsv=pats.scene_mod[dest];
        undo.u.a.local[0]=proj.local[dest];
        build_write(dest,c->data.local);
        pats.scene[dest]=c->data.scene;
        pats.scene[dest].used=1;
        pats.scene_mod[dest]=c->mod;
        if (op==QE_PASTE) engine_scene(dest,playing()?SCENE_BAR:SCENE_NOW);
    } else {
        if (t>=NTRK || pat_none(t) || cur_pat(t)!=quick.pt || c->kit!=!!is_drum(t) || !steps_page(ui.page)) goto changed;
        int n=quick_size(c->kind);
        tpat_t *tp=tpat(t);
        undo_pat(t,quick.pt,0);
        if (!undo.valid) { say_no("NO UNDO SPACE","edit cancelled"); return; }
        /* An edit never crosses the 64-step page boundary. */
        step_t *out=pat_stw(&pats,tp,dest);
        if (!pat_has(tp,dest)) { undo.valid=0; return; }
        for (int i=0;i<n;i++) {
            if (c->kind!=QE_ROW) out[i]=c->data.step[i];
            else if (kit_has(&out[i],quick.snd+1)!=kit_has(&c->data.step[i],c->snd+1)) {
                kit_toggle(&out[i],quick.snd+1);
                step_fresh_if_empty(&out[i]);
            }
        }
        if (op!=QE_CLEAR && dest+n>tp_len(tp)) tp_len_set(tp,dest+n);
        if (op==QE_DUP) ui.bar=ui.bar_want=(uint8_t)(dest/16);
    }
    mark_dirty();
    say(op==QE_DUP ? "DUPLICATED" : op==QE_CLEAR ? "CLEARED" : "PASTED",quick.target);
    return;
changed:
    say_no("TARGET CHANGED","edit cancelled");
}

static void quick_range(char *p,int step,int single)
{
    p=num_s(step+1,s_cat(p,single ? " STEP " : " "));
    if(!single) num_s(step+16,s_cat(p,"-"));
}
static void quick_edit(int op)
{
    int scope=quick_scope(), t=sel_trk();
    if (ui.held) ui.held_used=1;
    if (!scope) { say_no("EDIT LOCKED","Steps or Arrange"); return; }
    if (op==QE_PASTE && !quick_can_paste(scope)) { say_no("COPY FIRST","same type"); return; }
    int scene=cur_scene(), at=scope==QE_SCENE ? scene : step_shown(scope==QE_STEP ? ui.held_first : 0);
    int n=quick_size(scope), dest=at;
    if (scope==QE_SCENE && op==QE_CLEAR) { say_no("SCENE","SEL > CLEAR SCENE"); return; }
    if(scope!=QE_SCENE) {
        const char *err=quick_limit(scope,op,at,tp_len(tpat(t)));
        if(err) { say_no(err,scope==QE_STEP ? "pattern end" : "edit single steps"); return; }
    }
    if (op==QE_DUP) {
        if (scope==QE_SCENE) {
            dest=quick_next_scene();
            if (dest==NSCENE) { say_no("NO FREE SCENE",0); return; }
        } else {
            dest+=n;
        }
    }
    quick_clip_t *c=&quick.src;
    memset(&quick,0,sizeof quick);
    quick.op=op;
    quick.pos=dest;
    quick.tr=t;
    quick.pt=cur_pat(t);
    quick.snd=ui.dsound%NDRUM;
    quick.scene=scene;
    if (op==QE_PASTE) *c=quick_clip;
    else {
        c->kind=scope;
        c->pos=at;
        c->tr=t;
        c->pt=quick.pt;
        c->snd=quick.snd;
        if (scope==QE_SCENE) {
            c->data.scene=pats.scene[scene];
            c->data.local=proj.local[scene];
            c->mod=pats.scene_mod[scene];
        } else {
            c->kit=!!is_drum(t);
            if (op!=QE_CLEAR)
                for (int i=0;i<n && at+i<tp_len(tpat(t));i++)
                    c->data.step[i]=*pat_st(&pats,tpat(t),at+i);
        }
    }
    char *end=quick.target;
    if (scope==QE_SCENE) {
        end=num_s(dest+1,s_cat(end,"SCENE "));
        quick.before=quick_scene_mask(&pats.scene[dest]);
        quick.after=quick_scene_mask(&c->data.scene);
    } else {
        end=num_s(quick.pt+1,s_cat(s_cat(end,TRACK_NAME[t])," P"));
        if (scope==QE_ROW) end=s_cat(s_cat(end," "),DL_SOUND_NAME[quick.snd]);
        quick_range(end,dest,scope==QE_STEP);
        for (int i=0;i<n;i++) {
            unsigned bit=1u<<(scope==QE_STEP ? dest%16 : i);
            const step_t *a=pat_st(&pats,tpat(t),dest+i), *b=&c->data.step[i];
            if (scope==QE_ROW ? kit_has(a,quick.snd+1) : !step_empty(a)) quick.before|=bit;
            if (scope==QE_ROW ? kit_has(b,c->snd+1) : !step_empty(b)) quick.after|=bit;
        }
    }
    if (scope==QE_ROW && ((op==QE_CLEAR && !quick.before) || (op!=QE_CLEAR && !quick.after))) {
        say_no("EMPTY ROW",quick.target);
        return;
    }
    if (op==QE_COPY) {
        quick_clip=*c;
        say("COPIED",quick.target);
        return;
    }
    char *source=s_cat(quick.source,op==QE_CLEAR ? "REMOVE " : "FROM ");
    if (op==QE_CLEAR) s_cat(source,scope==QE_ROW ? "HITS ONLY" : scope==QE_STEP && c->kit ? "ALL HITS" : "NOTES");
    else if (scope==QE_SCENE) num_s(c->pos+1,s_cat(source,"S"));
    else {
        source=num_s(c->pt+1,s_cat(s_cat(source,TRACK_NAME[c->tr])," P"));
        if (scope==QE_ROW) source=s_cat(s_cat(source," "),DL_SOUND_NAME[c->snd]);
        quick_range(source,c->pos,scope==QE_STEP);
    }
    char q[48];
    s_cat(s_cat(s_cat(q,op==QE_CLEAR ? "CLEAR " : op==QE_DUP ? "DUP TO " : "PASTE TO "),quick.target),"?");
    ask(q,quick_apply);
}
