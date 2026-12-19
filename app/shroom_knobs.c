// SPDX-License-Identifier: MPL-2.0
/* Fixed left-to-right hardware cues. Keep the same caps across themes. */
static const uint16_t cap_ink[4] = {
    RGB(144,212,255), RGB(115,240,162), RGB(255,209,42), RGB(255,109,40)
};
static const uint16_t cap_well[4] = {
    RGB(16,36,55), RGB(11,43,35), RGB(48,39,14), RGB(54,26,17)
};
#define CAP_BLACK RGB(6,12,22)
static void cap_tile(int i, int cx, int hot)
{
    int h = KNB_H-2, w = 58;
    uint16_t ink = cap_ink[i];
    int top = LARGE ? 26 : 15;
    cv_round(cx-w/2, 0, w, h, 7, hot ? ink : cap_well[i]);
    if (hot) cv_round(cx-w/2+2, 0, w-4, h-2, 5, CAP_BLACK);
    /* The coloured cap shares the top corners of the tile. */
    for (int y = 0; y < top; ++y) {
        int pad = y == 0 ? 5 : y == 1 ? 3 : y == 2 ? 2 : y < 5 ? 1 : 0;
        cv_rect(cx-w/2+pad,y,w-2*pad,1,ink);
    }
    /* One through four tactile-style dots, independent of hue. */
    for (int j = 0; j <= i; ++j)
        cv_rect(cx-w/2+2, (LARGE ? 42 : 27)-2*i+4*j, 2, 2, ink);
}

/* Draw the meaning next to short values. Name identity avoids stale icons on
 * record, lock, mapping and alternate pages that share the same four knobs. */
static int cap_picture(int i, const knob_t *k, int cx)
{
    int x = cx-21, y = LARGE ? 42 : 26;
    uint16_t ink = cap_ink[i], dim = K_LINE;
    if (k->name == macro_names[i]) {
        int n = (k->num+24)/25;
        if (!i) {                                   /* build: growing staircase */
            for (int j = 0; j < 4; ++j)
                cv_rect(x+4*j, y+4-4*j, 3, 4+4*j, j<n ? ink : dim);
        } else if (i == 1) {                        /* space: expanding echoes */
            cv_round(x,y-2,4,5,2,ink);
            for (int j = 0; j < 3; ++j) {
                int a = x+4+4*j, h = 3+2*j;
                uint16_t c = k->num > j*33 ? ink : dim;
                cv_line(a,y-h,a+2,y,c);
                cv_line(a+2,y,a,y+h,c);
            }
        } else if (i == 2) {                        /* move: wave depth */
            int h = 2+k->num*6/100;
            cv_line(x,y,x+4,y-h,ink);
            cv_line(x+4,y-h,x+11,y+h,ink);
            cv_line(x+11,y+h,x+15,y,ink);
        } else {                                    /* fill: drum hits */
            for (int j = 0; j < 8; ++j)
                cv_round(x+4*(j%4), y-5+6*(j/4), 3, 4, 1, j*100 < k->num*8 ? ink : dim);
        }
    } else if (s_eq(k->name,"PATTERN")) {
        for (int j = 0; j < 4; ++j)
            cv_round(x+(j%2)*8,y-7+(j/2)*8,6,6,2, j == ((k->num-1)&3) ? ink : dim);
    } else if (s_eq(k->name,"PAT LEN")) {
        cv_rect(x,y-5,2,11,ink);
        cv_rect(x+14,y-5,2,11,ink);
        cv_rect(x,y,16,2,ink);
    } else if (s_eq(k->name,"SCALE") && ui.page == P_STEPS && i == 2) {
        cv_round(x,y-7,15,15,7,ink);
        cv_round(x+2,y-5,11,11,5,CAP_BLACK);
        cv_rect(x+7,y-4,2,6,ink);
        static const int8_t hand[][2] = {{0,-5},{4,-3},{5,0},{4,3},{0,5},{-4,3},{-5,0},{-4,-3},{0,-5}};
        int n = clampi(k->num,0,8);
        cv_line(x+7,y,x+7+hand[n][0],y+hand[n][1],ink);
    } else if (s_eq(k->name,"GROOVE") && k->ctr) {
        cv_rect(x,y-6,3,12,ink);
        cv_rect(x+13,y-6,3,12,ink);
        cv_rect(x+6+(k->num-99)/25,y-3,3,6,ink);
    } else if (s_eq(k->name,"Latch") && k->max == 1) {
        /* A held note, distinct from the map's unavailable padlock. */
        cv_round(x+1,y-7,14,14,7,ink);
        cv_round(x+3,y-5,10,10,5,cap_well[i]);
        if (k->num) cv_round(x+5,y-3,6,6,3,ink);
        else cv_rect(x+11,y-3,5,6,cap_well[i]);
    } else if (k->max > 1 && !LARGE) {
        static const int8_t mark[][2]={{-4,4},{-6,1},{-5,-3},{-3,-5},{0,-6},{3,-5},{5,-3},{6,1},{4,4}};
        int n=clampi(8*k->num/k->max,0,8);
        cv_round(x,y-7,15,15,7,ink);
        cv_round(x+2,y-5,11,11,5,CAP_BLACK);
        cv_line(x+7,y,x+7+mark[n][0],y+mark[n][1],ink);
    } else return 0;
    return 1;
}
