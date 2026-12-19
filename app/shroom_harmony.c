// SPDX-License-Identifier: MPL-2.0
/* Build edits the current scene. Library moves enter the independent
 * project chain only via Add or Replace. */
static struct {
    hm_block_t edit;
    uint8_t ready, selected, audition, erase, scene;
    uint32_t erase_at;
    uint8_t build, degree, target, key, out, cue, undo, owner, live_preview;
    uint32_t heard;
    hm_block_t previous;
} harmony;

/* Step first belongs to Tricks. A fresh key with ARP alone is a degree. */
static int live_keys(void)
{
    return ui.btn==(1u<<B_ARP) && !ui.held && !lst.open && !ui.ask && !learn.track;
}
static hm_block_t scene_harmony(int n)
{
    if (proj.local[n].degrees) return proj.local[n];
    return (hm_block_t){seq.brain_scale==BS_MINOR ? 2 : 0,seq.brain_key%12,0,2,0};
}
static hm_block_t live_key(void)
{
    hm_state_t *h=&seq.hm;
    unsigned mode=h->active;
    hm_block_t b=mode==HM_MOVE || mode==HM_CHAIN ? h->run.block[h->slot] : scene_harmony(cur_scene());
    b.color=0;
    return b;
}
static void harmony_init(void)
{
    if (harmony.ready) return;
    harmony.ready = 1;
    harmony.target=8;
    harmony.scene=(uint8_t)cur_scene();
    harmony.selected = harmony.audition = harmony.erase = 0;
    harmony.edit = proj.harmony.count ? proj.harmony.block[0] :
        (hm_block_t){0, (uint8_t)(seq.brain_key % 12), 0, 1, 0};
}
static void build_scene(void)
{
    int n=cur_scene();
    harmony.edit=scene_harmony(n);
    harmony.owner=n;
    harmony.target=8;
    harmony.degree=harmony.undo=harmony.audition=harmony.cue=0;
}
static int harmony_page(void)
{
    return sel_trk()==AUX_BRAIN && ui.page==P_PLAY2 && !lst.open && !ui.ask;
}
static unsigned build_at(int i)
{
    return harmony.edit.degrees >> (4*i) & 15u;
}
static int harmony_first(int group)
{
    int i=0;
    while (i < HM_MOVES && hm_moves[i].group < group) i++;
    return i;
}
static void harmony_knobs(knob_t *k)
{
    static const char *const color[] = {"Orig","Triad","7th","9th","Sus4","9/13"};
    static const char *const time[] = {"1/4","1/2","Bar","2 bar"};
    harmony_init();
    hm_block_t b = harmony.edit;
    const hm_move_t *m = &hm_moves[b.move];
    if (harmony.build) {
        kv(&k[0],"KEY",NOTE_NAME[b.root],b.root,11);
        kv(&k[1],"SCALE",m->minor?"Minor":"Major",m->minor,1);
    } else {
        int first = harmony_first(m->group);
        kv(&k[0],"STYLE",hm_style[m->group],m->group,HM_GROUPS-1);
        kv(&k[1],"MOVE",ui_label(hm_titles, b.move),b.move-first,harmony_first(m->group+1)-first-1);
    }
    kname(&k[2],"COLOR",color,b.color,HM_COLORS);
    kname(&k[3],"TIME",time,b.time,HM_TIMES);
}

static const char *const band_voice[]={"Auto","Close","Open","Drop2","Inv 1","Inv 2"};
static const char *const band_links[]={"Keep","Slot1","Slot2","Slot3","Slot4","Slot5","Slot6","Slot7","Slot8","Chain","Stop"};
static void band_knobs(knob_t *k)
{
    harmony_init();
    int scene=harmony.scene;
    kname(&k[0],"BASS",LINK_NAME,proj.band.bass,NTRK+1);
    kname(&k[1],"VOICE",band_voice,proj.band.voice,HV_COUNT);
    kn(&k[2],"SCENE",scene+1,NSCENE);
    kname(&k[3],"LINK",band_links,proj.band.link[scene],HL_STOP+1);
}
