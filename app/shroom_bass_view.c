// SPDX-License-Identifier: MPL-2.0
/* An overlay: the selected page, pattern and PLAY/WRITE mode stay put. */
static struct {
    uint32_t keys;
    uint8_t on, trk, role, engine, pos, shape, preview, confirm, matched;
} bass;

static int bass_can_set(void) { return bass.preview || bass.role!=role_at(bass.trk); }
static int role_match(int i)
{
    if (bass.engine) return PRESETS[i].engine+1==bass.engine;
    return role_mask[bass.role] >> PRESETS[i].role & 1;
}
static int bass_count(void)
{
    if (bass.role==ROLE_KIT) return NFKITS;
    int n=0;
    for (int i=0;i<NPRESETS;i++) n+=role_match(i);
    return n;
}
static int role_index(int pos)
{
    if (!bass.engine && bass.role==ROLE_BASS) return BASS_INDEX[pos];
    for (int i=0;i<NPRESETS;i++) if (role_match(i) && !pos--) return i;
    return 0;
}
static const preset_t *bass_pick(void) { return &PRESETS[role_index(bass.pos)]; }
static const char *candidate_name(void) { return bass.role==ROLE_KIT ? kit_name(bass.pos) : factory_name(bass_pick()); }
static const uint8_t role_glyph[]={HOME_BASS,B_ARP,B_ENV,B_LFO,B_EDIT,B_SEQ,B_FX,B_GLO};
static int bass_group(void)
{
    int g=0;
    while (g+1<BASS_GROUPS && bass.pos>=BASS_GROUP[g+1].first) ++g;
    return g;
}

static void draw_bass(void)
{
    const int height=240-HDR_H, t=bass.trk;
    int kit=bass.role==ROLE_KIT;
    int engine=kit ? EG_DRUMLINE : bass_pick()->engine;
    int acid=engine==EG_ACID;
    const char *candidate=candidate_name();
    char number[12], original[NAME_LEN+1];
    memcpy(original,proj.trk[t].name,NAME_LEN);
    original[NAME_LEN]=0;
    num_s(bass_count(),s_cat(num_s(bass.pos+1,number),"/"));
    uint32_t h=hash_u(hash_tag(0x42415353u),bass.pos | bass.role<<20 | bass.shape<<8 | bass.preview<<12 | bass.confirm<<16);
    h=hash_u(hash_u(h,bass.keys),bass.engine);
    if (ui.sig[1]==h) return;
    ui.sig[1]=h;
    uint16_t accent=cap_ink[bass.preview ? 1 : 3];
    const char *value[]={role_title[bass.role],number,
        kit ? "-" : !bass.shape ? "Auto" : acid ? (bass.shape==1 ? "Fast" : "Slow") :
        bass.role!=ROLE_BASS ? (bass.shape==1 ? "Poly" : "Mono") : bass.shape==1 ? "Snap" : "Slide",
        bass.preview ? "B" : "A"};
    static const char *const label[]={"ROLE","SOUND","MODE","A / B"};
    for (int r=0;r<height;r+=CV_ROWS) {
        strip_begin(height,r,K_BG);
        home_glyph(role_glyph[bass.role],6,5,3,accent);
        cv_text(34,2,&FONT_S,bass.engine ? "ENGINE" : "ROLE",K_TEXT);
        cv_text(107,2,&FONT_S,TRACK_NAME[t],accent);
        text_r(234,3,&FONT_XS,EG_NAME[bass.preview ? engine : proj.trk[t].par[TP_ENGINE]%NENGINE],K_DIM);
        cv_round(4,32,232,42,6,K_PANEL);
        text_fit(12,36,&FONT_L,bass.preview ? candidate : original[0] ? original : "Original",213,accent);
        /* Show B even while listening to A. */
        cv_text(7,77,&FONT_XS,bass.preview ? "A" : "B",K_DIM);
        text_fit(30,77,&FONT_XS,bass.preview ? (original[0] ? original : "Original") : candidate,142,K_TEXT);
        if (bass.role==ROLE_BASS && !bass.engine)
            text_r(233,77,&FONT_XS,BASS_GROUP[bass_group()].name,cap_ink[0]);
        if (kit) {
            for (int j=0;j<NDRUM;j++) {
                int hit=bass.keys & ((1u<<WHITE_K[j]) | (1u<<BLACK_K[j]));
                kit_icon(j,10+22*j,111,2,hit ? accent : K_DIM);
            }
        } else for (int j=0;j<16;j++) {
            int k=WHITE_K[j];
            cv_round(1+j*15,101,13,21,2,bass.keys>>k&1u ? accent : K_DIM);
            if (j && k-WHITE_K[j-1]==2)
                cv_rect(j*15-4,101,8,12,bass.keys>>(k-1)&1u ? accent : CAP_BLACK);
        }
        for (int i=0;i<4;i++) {
            int x=60*i;
            cv_round(x+1,127,58,49,4,cap_well[i]);
            cv_rect(x+5,128,50,3,cap_ink[i]);
            text_c(x+30,133,&LFONT_XS,label[i],cap_ink[i]);
            text_c(x+30,152,&LFONT_XS,value[i],K_TEXT);
        }
        text_c(120,181,&FONT_XS,bass.keys ? "Release keys" : bass.confirm ? "Edited! SEL again" :
            bass.preview ? "SEL set   HOME back" : bass_can_set() ? "SEL role only" : "K2 try   HOME back",accent);
        cv_blit(0,(uint32_t)(HDR_H+r));
    }
}
