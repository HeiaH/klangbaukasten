// SPDX-License-Identifier: MPL-2.0
/* HOME on the FM-1. The first 12 indices are the physical panel, then
 * the first four white keys. Keep the same geometry in both font sizes. */
enum { HOME_BACK = 12, HOME_HARMONY, HOME_BAND, HOME_BASS, HOME_OPEN_MS = 180, HOME_PIN_MS = 650 };
#define HOME_BIT (1u << B_HOME)
static const uint8_t home_order[] = {
    B_FX, B_SEL, B_ENV, B_LFO, B_EDIT, B_GLO, B_ARP, B_SEQ, HOME_BACK, HOME_HARMONY, HOME_BAND, HOME_BASS
};
static const char *const home_name[] = {
    "Throws","Pitch","Voice","LFO","Sound","Route","Close","Spore","Chord","Feel","Redo","Undo",
    "Back","Harmony","Band","Role"
};
static const char *const home_label[] = {
    "FX","SEL","ENV","LFO","EDIT","GLO","HOME","SAVE","ARP","SEQ","PLAY","REC","W1","W2","W3","W4"
};
typedef struct {
    uint8_t dest, trk, inst, page, live, write, sound, bar, want, cut, hold, from;
    int8_t oct;
    uint8_t list, sub, row, top, kind, id;
} home_pos_t;
static struct {
    home_pos_t trail[4];
    uint32_t buttons, keys, body, hash, filled, edits, picks;
    uint8_t choose, depth, used, pinned, focus, beat, start, armed;
} home;

static int home_instrument(void) { return mod_sel() ? ui.last_inst % NTRK : inst_trk(); }
static int home_ready(void)
{
#if LOOM_CARD
    if (cfb.on) return 0;
#endif
    return !ui.ask && !(lst.open && lst.bt) && !ui.chordmode && !recording() && !learn.track && !live.armed;
}
static int home_show(void)
{
    return home.pinned || (!home.used && ui.btn == HOME_BIT && home_ready() &&
                          plat_ms() - ui.btn_t[B_HOME] >= HOME_OPEN_MS);
}
static int home_blocked(int i, int t)
{
    if (i == HOME_BASS)
        return t>=NTRK || is_midi(t) || proj.trk[t].par[TP_ENGINE]==EG_SLICE;
    if (i == HOME_BACK) return !home.depth;
    if (i == B_ARP) return is_drum(t) || pl_type(t) > PL_STRUM;
    if (i==B_SAVE && (lst.open || ui.keys)) return 1;
    if (home.pinned && (i == B_SAVE || i == B_REC)) return 1;
    return (i == B_SAVE || i == B_LFO || i == B_ENV) && is_midi(t);
}
static void home_glyph(int i, int x, int y, int size, uint16_t ink)
{
    static const uint8_t icon[16][7] = {
        {0,6,6,22,22,86,87}, {8,28,42,8,42,28,8}, {16,16,40,47,73,73,65},
        {0,32,80,73,5,2,0}, {8,26,57,121,57,26,8}, {8,8,62,34,34,119,34},
        {8,28,62,127,54,54,54}, {8,42,28,127,28,42,8}, {28,28,0,28,0,28,28},
        {8,8,8,16,36,74,4}, {0,4,2,127,2,4,0}, {0,16,32,127,32,16,0},
        {0,16,32,126,33,17,14}, {2,14,2,14,2,14,12}, {21,0,21,0,21,0,127}, {60,66,99,66,13,16,32}
    };
    static const uint8_t lock[7] = {28,34,34,127,119,119,127};
    static const uint8_t transport[7] = {64,96,116,124,116,96,64};
    const uint8_t *rows = i<0 ? lock : (i==B_PLAY && home.pinned ? transport : icon[i]);
    for (int r=0; r<7; ++r)
        for (int c=0; c<7; ++c)
            if (rows[r] & (64>>c)) cv_rect(x+c*size,y+r*size,size,size,ink);
}
/* HOME + upper key selects a track by number, independent of its role. */
static uint32_t home_tracks(void)
{
    if (ui.rec_armed || ui.keys) return 0;
    uint32_t mask=0;
    for (int t=0; t<NTRK; ++t) mask |= 1u<<BLACK_K[t];
    return mask;
}
#include "shroom_edit.c"
static void start_icon(int,int,int,uint16_t,int);
static const char *const home_role_name[]={"BEAT","BASS","MELODY","HARMONY"};
static unsigned role_keys(int r)
{
    unsigned m=0;
    for(int t=0;t<NTRK;t++)
        if(role_at(t)==(r==0 ? ROLE_KIT : r==1 ? ROLE_BASS : ROLE_LEAD)) m|=1u<<BLACK_K[t];
    return m;
}
/* Overview of musical data, not a predicate for safe overwrite. */
static unsigned home_filled(unsigned upper)
{
    unsigned m=0;
    for(int t=0;t<NTRK;t++) {
        unsigned key=1u<<BLACK_K[t];
        /* Apply mixer/solo, scene and pattern visibility to notes and locks alike. */
        if((seq.mute>>t&1) || eng_amix[t]==AMIX_MUTE || pat_none(t)) upper &= ~key;
        if(!(upper&key)) continue;
        const tpat_t *tp=tpat(t);
        for(int i=0;i<tp_len(tp);) {
            if(!pat_has(tp,i)) { i+=PAGE_STEPS; continue; }
            if(!step_empty(pat_st(&pats,tp,i))) {m|=key;break;}
            ++i;
        }
    }
    for(int i=0;i<NLANE;i++) {
        const lane_t *l=&pats.lane[i];
        if(!l->used || l->trk>=NTRK) continue;
        int t=l->trk;
        if((upper>>BLACK_K[t]&1) && l->pat==cur_pat(t)) m|=1u<<BLACK_K[t];
    }
    return m&upper;
}
static unsigned home_current(unsigned upper)
{
    int t=home_instrument();
    return t>=0 && t<NTRK ? upper&(1u<<BLACK_K[t]) : 0;
}
/* Shared by the LCD and the LEDs for one map frame only. Never reuse
 * occupancy across edits, transport changes, mutes or MIDI input. */
static void home_snapshot(void)
{
    unsigned upper=home_tracks();
    home.filled=home_filled(upper);
    home.edits=quick_lights();
    home.picks=home.pinned && home.choose ? role_keys(home.choose-1)&upper : 0;
}
static unsigned home_candidates(unsigned upper)
{
    return home.pinned && home.choose ? (home.picks ? home.picks : upper) : 0;
}
static void bin_icon(int x,int y,uint16_t c)
{
    cv_rect(x+4,y,5,2,c); cv_rect(x,y+2,13,2,c);
    cv_rect(x+1,y+5,11,9,c);
    for(int i=3;i<11;i+=3) cv_rect(x+i,y+6,1,6,CAP_BLACK);
}

static void draw_home_map(void)
{
    int height=240-HDR_H, t=home_instrument(), active=home.pinned ? home_order[home.focus] : B_HOME;
    uint32_t age=plat_ms()-ui.btn_t[B_HOME];
    int fill=home.pinned || age>=HOME_PIN_MS ? 116 : (int)(age-HOME_OPEN_MS)*116/(HOME_PIN_MS-HOME_OPEN_MS);
    unsigned upper=home_tracks(), edits=home.edits, blocked=0;
    for (int i=0; i<=HOME_BASS; ++i)
        if (home_blocked(i,t)) blocked |= 1u<<i;
    uint32_t body=hash_u(hash_tag(0x484f4d45u+height),blocked | (unsigned)active<<16 |
                     (unsigned)home.depth<<27 | (unsigned)home.pinned<<30 | (unsigned)!!upper<<31);
    unsigned last=home_current(upper), mid=home.filled;
    unsigned choice=home_candidates(upper);
    /* A changing candidate frame touches the bottom strip too. */
    if(choice) body=hash_u(body,home.beat);
    body=hash_u(hash_u(hash_u(hash_u(body,edits),mid),last),choice | home.choose<<24);
    for(int i=0;i<NTRK;i++) body=hash_u(body,role_at(i));
    /* The hold animation only changes the first strip. */
    uint32_t h=hash_u(body,home.pinned ? home.beat : fill);
    if (ui.sig[1]==h) return;
    int progress=home.body==body && ui.sig[1]==home.hash;
    home.body=body;
    home.hash=h;
    ui.sig[1]=h;
    ui.sig[2]=ui.sig[3]=ui.sig[4]=ui.sig[5]=0;
    uint16_t blue=K_TEXT, mint=K_TEXT, gold=K_TEXT;
    for (int r0=0; r0<height; r0+=CV_ROWS) {
        strip_begin(height,r0,K_BG);
        if (home.pinned) {
            if (home.choose) {
                text_c(120,1,&FONT_S,home.picks ? "PICK PULSING TRACK" : "PICK TRACK",K_TEXT);
            } else {
            home_glyph(active,7,3,3,mint);
            text_fit(36,1,&FONT_S,home_name[active],144,K_TEXT);
            text_c(211,2,&FONT_S,home_label[active],mint);
            }
        } else {
            text_c(120,1,&FONT_S,fill==116 ? "Release HOME" : "Hold HOME",gold);
        }
        cv_rect(4,26,232,3,K_LINE);
        if (home.pinned) {
            /* Four equal parts of the bar, in phase with the physical search light. */
            for (int i=0; i<4; ++i)
                cv_rect(4+i*58,26,56,3,home.beat==3-i ? mint : cap_well[1]);
        } else if (fill) cv_rect(120-fill,26,2*fill,3,gold);
        for(int i=0;i<4;i++) {
            int x=i*60+2;
            uint16_t c=cap_ink[i];
            cv_round(x,32,56,43,5,cap_well[i]);
            if(home.pinned) {
                start_icon(i,x+15,34,c,2);
                text_c(x+28,59,&LFONT_XS,home_role_name[i],c);
            } else {
                static const char *const kl[]={"K1","K2","K3","K4"};
                text_c(x+28,34,&LFONT_XS,kl[i],c);
                home_glyph(HOME_BACK,x+21,53,2,c);
            }
            for(int j=0;j<=i;j++) cv_rect(x+4,36+4*j,4,2,c);
        }
        for(int i=0;i<12;i++) {
            int x=i%6*40+2, y=78+i/6*32;
            int off=(blocked>>i)&1, on=i==active && !home.choose;
            uint16_t c=on ? CAP_BLACK : off ? K_DIM : blue;
            cv_round(x,y,36,30,4,on ? mint : off ? CAP_BLACK : K_PANEL);
            home_glyph(off ? -1 : i,x+11,y+2,2,c);
            text_c(x+18,y+15,&LFONT_XS,home_label[i],c);
        }
        for(int i=0;i<5;i++) {
            int x=i*48+2, on=i<4 && i+HOME_BACK==active && !home.choose;
            int off=i==4 ? !(edits>>WHITE_K[4]&1) : (blocked>>(HOME_BACK+i))&1;
            uint16_t c=on ? CAP_BLACK : off ? K_DIM : i==4 ? K_REC : gold;
            cv_round(x,143,44,19,3,on ? mint : off ? CAP_BLACK : K_PANEL);
            if(i==4) bin_icon(x+4,145,c);
            else home_glyph(off ? -1 : i+HOME_BACK,x+4,145,2,c);
            text_c(x+31,144,&LFONT_XS,i==4 ? "W5" : home_label[i+HOME_BACK],c);
        }
        for(int i=0;i<home.depth;i++) cv_rect(5+10*i,160,6,2,gold);
        /* Same grouping as the eleven physical upper keys: 3 + 2 + 3 + 2 + 1. */
        static const uint8_t marks[][7]={
            {0,48,72,73,9,6,0}, {2,14,2,14,2,14,12}, {28,54,99,127,99,54,28},
            {7,25,17,17,23,119,112}, {127,85,85,85,127,73,127}, {62,65,81,65,34,20,8},
            {65,34,20,8,20,34,65}, {65,34,62,65,127,65,62},
            {60,36,47,45,61,9,15}, {28,119,65,93,65,93,127}, {8,8,8,127,8,8,8}
        };
        static const char *const labels[]={"T1","T2","T3","T4","T5","T6","T7","T8","B9","B10","B11"};
        for(int i=0;i<11;i++) {
            int x=i<8 ? 1+i*19+5*(i>=3)+5*(i>=5) : 168+(i-8)*23+3*(i==10);
            unsigned bit=1u<<BLACK_K[i];
            int on=last&bit, pick=choice&bit;
            int available=(upper|edits)&bit;
            uint16_t c=on ? CAP_BLACK : !available ? K_LINE : (mid|edits)&bit ? K_TEXT : K_DIM;
            cv_round(x,165,i<8 ? 18 : 22,34,3,on ? K_TEXT : available ? K_PANEL : CAP_BLACK);
            /* Only the current track has a solid fill. Its marker can
             * pulse independently when the current track is a candidate. */
            if(pick) {
                uint16_t edge=home.beat==3 ? K_TEXT : home.beat==1 ? K_LINE : K_DIM;
                cv_rect(x+1,161,16,3,edge);
                if(!on) {
                    cv_round(x,165,18,34,3,edge);
                    cv_round(x+1,166,16,32,2,CAP_BLACK);
                    c=home.beat==1 ? K_DIM : K_TEXT;
                }
            }
            int kind=i<8 ? role_at(i) : i;
            for(int r=0;r<7;r++) for(int col=0;col<7;col++)
                if(marks[kind][r] & (64>>col)) cv_rect(x+(i<8 ? 2 : 4)+col*2,167+r*2,2,2,c);
            text_c(x+(i<8 ? 9 : 11),182,&LFONT_XS,labels[i],c);
        }
        cv_blit(0,(uint32_t)(HDR_H+r0));
        if (progress) break;
    }
}
