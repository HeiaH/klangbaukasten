// SPDX-License-Identifier: MPL-2.0
/* Nine by seven silhouettes follow the physical kit slots, not the sample names.
 * The same masks mark the miniature keyboard and the corresponding grid lanes. */
static const uint16_t kit_pic[NDRUM][7] = {
    {0x07c,0x082,0x101,0x111,0x109,0x086,0x07d}, /* bass drum and beater */
    {0x102,0x084,0x048,0x1ff,0x155,0x101,0x1ff}, /* snare and sticks */
    {0x010,0x07c,0x1ff,0x010,0x010,0x038,0x044}, /* closed hat */
    {0x010,0x1ff,0x010,0x1ff,0x010,0x038,0x044}, /* open hat */
    {0x092,0x054,0x010,0x082,0x1c7,0x0ee,0x07c}, /* hands and impact */
    {0x000,0x1ff,0x101,0x183,0x101,0x1ff,0x082}, /* floor tom */
    {0x07c,0x044,0x044,0x07c,0x010,0x010,0x038}, /* high tom */
    {0x07c,0x082,0x082,0x082,0x044,0x044,0x038}, /* conga */
    {0x00e,0x015,0x017,0x00e,0x010,0x020,0x040}, /* shaker */
    {0x003,0x006,0x00c,0x078,0x0b0,0x110,0x0e0}, /* plucked string */
    {0x040,0x0a0,0x0a0,0x111,0x00a,0x00a,0x004}  /* FM wave */
};

static void kit_icon(int drum, int cx, int cy, int zoom, uint16_t ink)
{
    for (int j = 0; j < 7; ++j)
        for (int i = 0; i < 9; ++i)
            if (kit_pic[drum][j] & (256u >> i))
                cv_rect(cx+(i-4)*zoom,cy+(j-3)*zoom,zoom,zoom,ink);
}

static void kit_guide(int sound, int bottom)
{
    int room = MAIN_H-bottom;
    int tall = room >= 50, keys = seq_live && room >= 34;
    int y = bottom + (room - (tall ? 45 : 32))/2;
    for (int i = 0; i < NDRUM; ++i) {
        /* Number of white keys to the left of this black key. */
        int pos = BLACK_K[i]-i;
        int cx = 46+11*i+2*(pos-i-1);
        int selected = i == sound;
        uint16_t ink = selected ? K_BG : K_TEXT;
        if (selected) cv_round(cx-5,0,11,11,2,K_NOW);
        kit_icon(i,cx,5,1,ink);
        if (!keys) continue;
        cx = 8+14*pos;
        int held = (ui.keys >> BLACK_K[i]) & 1u;
        uint16_t bg = held ? K_TEXT : selected ? K_NOW : K_PANEL2;
        cv_round(cx-6,y,13,tall ? 21 : 14,4,bg);
        kit_icon(i,cx,y+(tall ? 10 : 6),1,held ? K_BG : ink);
    }
    if (!keys) return;
    y += tall ? 24 : 16;
    for (int i = 0; i < 16; ++i) {
        int cx = 15+14*i, held = (ui.keys >> WHITE_K[i]) & 1u;
        int on = i%NDRUM == sound;
        uint16_t bg = held ? K_SEL : on ? K_NOW : K_TEXT;
        int h = tall ? 21 : 15;
        cv_round(cx-6,y,13,h,4,bg);
        kit_icon(i%NDRUM,cx,y+h/2,1,K_BG);
    }
}
