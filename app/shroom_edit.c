// SPDX-License-Identifier: MPL-2.0
/* HOME edits. A separate snapshot, never a pointer into a playing pattern.
 * Only step data travels. Keep lane automation at its destination. */
enum { QE_STEP=1, QE_ROW, QE_BAR, QE_SCENE };
enum { QE_COPY, QE_PASTE, QE_DUP, QE_CLEAR };
typedef struct {
    uint8_t kind, tr, pt, kit, snd, pos, mod;
    union { step_t step[16]; struct { scene_t scene; hm_block_t local; }; } data;
} quick_clip_t;
static quick_clip_t quick_clip;
static struct {
    quick_clip_t src;
    unsigned before, after;
    uint8_t op, tr, pt, snd, pos, scene;
    char target[32], source[40];
} quick;
static void quick_apply(void);

static int quick_scope(void)
{
    int t=sel_trk();
    if (lst.open || !home_ready() || ui.lockpg || ui.trickpg || (ui.held_multi && ui.held)) return 0;
    if (ui.page==P_ARRANGE) return ui.keys ? 0 : QE_SCENE;
    if (!steps_page(ui.page) || mod_sel() || t>=NTRK || pat_none(t)) return 0;
    if (ui.held) return QE_STEP;
    if (ui.keys) return 0;
    return is_drum(t) ? QE_ROW : QE_BAR;
}
static int quick_can_paste(int scope)
{
    return scope && scope==quick_clip.kind &&
        (scope==QE_SCENE || quick_clip.kit==!!is_drum(sel_trk()));
}
/* Share boundary checks with DUP, also for the last allocated page. */
static const char *quick_limit(int scope,int op,int at,int len)
{
    if (at>=len && op!=QE_PASTE) return "EMPTY";
    if (scope==QE_BAR || scope==QE_ROW) {
        if (at+16>len || (op==QE_DUP && at+16<len && at+32>len))
            return "PARTIAL GRID";
    }
    if (op==QE_DUP && at+2*(scope==QE_STEP ? 1 : 16)>NSTEP) return "NO ROOM";
    return 0;
}
static int quick_next_scene(void)
{
    for(int i=0;i<NSCENE;i++) if (!pats.scene[i].used) return i;
    return NSCENE;
}
static unsigned quick_lights(void)
{
    int scope=quick_scope();
    if (!scope) return 0;
    unsigned mask=0;
    for(int action=0;action<4;action++) {
        if(action==QE_PASTE && !quick_can_paste(scope)) continue;
        if(scope==QE_SCENE) {
            if(action==QE_CLEAR || (action==QE_DUP && quick_next_scene()==NSCENE)) continue;
        } else {
            if(action==QE_CLEAR && (ui.keys & (1u<<WHITE_K[4]))) continue;
            int at=step_shown(scope==QE_STEP ? ui.held_first : 0);
            tpat_t *tp=tpat(sel_trk());
            if(quick_limit(scope,action,at,tp_len(tp))) continue;
            if(scope==QE_ROW && action!=QE_PASTE) {
                int i=0;
                while(i<16 && !kit_has(pat_st(&pats,tp,at+i),ui.dsound%NDRUM+1)) ++i;
                if(i==16) continue;
            }
        }
        mask|=1u<<(action==QE_CLEAR ? WHITE_K[4] : BLACK_K[8+action]);
    }
    return mask;
}
static void quick_draw(void)
{
    uint32_t h=hash_u(hash_tag(0x51454454),quick.before | quick.after<<16);
    if (!begin_main(hash_s(hash_s(h,ui.ask_q),quick.source))) return;
    int notes=quick.src.kind!=QE_SCENE && !quick.src.kit && quick.op!=QE_CLEAR;
    text_fit(8,3,&LFONT_XS,quick.source,notes ? 139 : 222,K_TEXT);
    if(notes) text_c(192,5,&LFONT_XS,"NOTES ONLY",K_TEXT);
    for (int j=0;j<2;j++) {
        unsigned mask=j ? quick.after : quick.before;
        int y=27+j*23;
        text_c(29,y,&FONT_XS,j ? "NEW" : "OLD",j ? K_TEXT : K_DIM);
        int inc=quick.src.kind==QE_SCENE ? 22 : 11;
        for (int i=0;i*inc<176;i++)
            cv_round(57+inc*i,y,inc-2,15,2,(mask>>i)&1 ? (j ? K_TEXT : K_DIM) : K_LINE);
    }
    if(quick.src.kind==QE_SCENE) text_c(120,74,&FONT_XS,"PATTERN LINKS",K_DIM);
    main_blit();
}
