// SPDX-License-Identifier: MPL-2.0
/* A one-shot guide in the regular UI. No waits, image assets or project data. */
enum { START_CHOOSE=1, START_BEAT, START_BASS, START_MELODY, START_HARMONY };
static uint8_t start_pending;
static const char *const start_name[]={"BEAT","BASS","MELODY","HARMONY"};
/* Preview owns no project state. The physical key mask is distinct from
 * home.keys, which also includes navigation keys swallowed until release. */
static struct {
    uint32_t keys, notes[4];
    uint8_t track;
} preview;
static int start_key(int i)
{
    return i==3 ? WHITE_K[1] : BLACK_K[preview.track];
}
static void start_icon(int i,int x,int y,uint16_t ink,int scale)
{
    static const uint16_t shapes[4][13]={
        {0x1001, 0x0c06, 0x0208, 0x0110, 0x07fc, 0x1803, 0x13f9, 0x1c07, 0x1445, 0x12a9, 0x1111, 0x1803, 0x07fc},
        {0x0000, 0x0700, 0x0d80, 0x0c80, 0x08c0, 0x1840, 0x1041, 0x0043, 0x0062, 0x0026, 0x0036, 0x001c, 0x0000},
        {0x0007, 0x007f, 0x03fd, 0x03c1, 0x0201, 0x0201, 0x0201, 0x020f, 0x021f, 0x0e1e, 0x1e00, 0x1e00, 0x0c00},
        {0x0010, 0x0010, 0x00f0, 0x01f0, 0x00f0, 0x0010, 0x00f0, 0x01f0, 0x00f0, 0x0010, 0x00f0, 0x01f0, 0x00e0},
    };
    for(int r=0;r<13;r++)
        for(int c=0;c<13;c++)
            if(shapes[i][r] & (1u<<(12-c))) cv_rect(x+scale*c,y+scale*r,scale,scale,ink);
}
static void draw_start(void)
{
    const int chosen=home.start-START_BEAT;
    uint32_t h=hash_u(hash_tag(0x53544152u),home.start | home.armed<<4);
    h=hash_u(h,preview.keys);
    if(ui.sig[1]==h) return;
    ui.sig[1]=h;
    for(int off=0; off<240; off+=CV_ROWS) {
        strip_begin(240,off,CAP_BLACK);
        if(chosen<0) {
            for(int i=0;i<4;i++) {
                int x=4+(i%2)*118,y=4+(i/2)*108;
                uint16_t color=cap_ink[i];
                cv_round(x,y,114,104,8,cap_well[i]);
                cv_round(x+8,y+5,98,4,2,color);
                start_icon(i,x+31,y+13,color,4);
                text_c(x+57,y+67,&FONT_S,start_name[i],color);
                for(int j=0;j<=i;j++) cv_rect(x+54-5*i+j*10,y+93,6,5,color);
            }
        } else {
            int k=start_key(chosen);
            uint16_t c=cap_ink[chosen];
            char label[]={'B',(char)('1'+preview.track),0};
            if(chosen==3) { label[0]='W'; label[1]='2'; }
            start_icon(chosen,94,5,c,4);
            text_c(120,62,&FONT_B,start_name[chosen],c);
            cv_round(10,96,88,40,6,c);
            text_c(54,105,&FONT_S,"HOME",CAP_BLACK);
            text_c(120,105,&FONT_S,"+",c);
            cv_round(142,96,88,40,6,home.armed ? c : cap_well[chosen]);
            text_c(186,105,&FONT_S,label,home.armed ? CAP_BLACK : c);
            for(int j=0;j<16;j++)
                cv_rect(1+15*j,155,13,55,(home.armed ? WHITE_K[j]==k : (int)(preview.keys>>WHITE_K[j]&1u)) ? c : RGB(176,192,210));
            for(int j=1;j<16;j++) if(WHITE_K[j]-WHITE_K[j-1]==2) {
                int on=home.armed ? WHITE_K[j]-1==k : (int)(preview.keys>>(WHITE_K[j]-1)&1u);
                cv_rect(j*15-6,155,11,34,CAP_BLACK);
                if(on) cv_rect(j*15-5,155,9,32,c);
            }
            if(home.armed) {
                int cx=chosen==3 ? 22 : 15*preview.track+15+15*(preview.track>=3)+15*(preview.track>=5);
                for(int j=0;j<5;j++) cv_rect(cx-5+j,142+2*j,11-2*j,2,c);
            }
        }
        text_c(120,218,&FONT_XS,chosen<0 ? "K1 - K4      SEQ > SKIP" : home.armed ? "SEQ > BACK" : chosen==3 ? "WHITE KEYS: CHORDS    SEQ > BACK" : "PLAY KEYS    SEQ > BACK",RGB(185,202,222));
        cv_blit(0,(uint32_t)off);
    }
}
