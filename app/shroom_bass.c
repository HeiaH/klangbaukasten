// SPDX-License-Identifier: MPL-2.0
/* The project is A. Only the audio bank hears B until SEL. Keep the
 * keyboard out of step entry, recorder, throws and shortcut handling. */
static void bass_open(int t)
{
    if (ui.keys || ui.held || latch_track || ui.rec_armed || ui.lockpg) {
        say_no("SOUND","release keys");
        return;
    }
    memset(&bass,0,sizeof bass);
    bass.on=1;
    bass.trk=(uint8_t)t;
    bass.role=(uint8_t)role_at(t);
    int total=bass_count();
    for (int j=0;j<total;j++) {
        const preset_t *p=is_drum(t) ? 0 : &PRESETS[role_index(j)];
        if (p ? proj.trk[t].par[TP_ENGINE]==p->engine && name_is(proj.trk[t].name,factory_name(p))
              : name_is(proj.trk[t].name,kit_name(j))) {
            bass.pos=(uint8_t)j;
            bass.matched=1;
            break;
        }
    }
    home.buttons |= ui.btn;
    ui.btn=0;
    ui.msg_until=0;
    ui_redraw();
    sp_msg("SOUND",TRACK_NAME[t],ANN_NOW);
}
static void bass_feel(uint8_t *p)
{
    if (!bass.shape) return;
    if (p[TP_ENGINE]==EG_ACID) p[TP_E3]=bass.shape==1 ? 4 : 42;
    else if (bass.role!=ROLE_BASS) p[TP_VMODE]=bass.shape==1 ? VM_POLY : VM_MONO;
    else {
        p[TP_VMODE]=bass.shape==1 ? VM_RETRIG : VM_LEGATO;
        p[TP_PORTA]=bass.shape==1 ? 0 : 25;
    }
}
static void bass_listen(void)
{
    int t=bass.trk;
    engine_sound_new(t);
    if (bass.preview) {
        uint8_t par[NTP];
        memcpy(par,proj.trk[t].par,NTP);
        if (bass.role==ROLE_KIT) {
            uint8_t img[KIT_LEN];
            kit_factory(bass.pos,img);
            kit_unpack(par,img,0);
        } else {
            preset_sound(par,bass_pick());
            bass_feel(par);
        }
        engine_set_bank(t,par);
    } else engine_set_all(t);
    sp_msg("SOUND",bass.preview ? candidate_name() : "Original",ANN_NOW);
}
static void bass_close(int accept)
{
    int t=bass.trk;
    if (accept) undo.valid=0; /* Each explicit SEL starts its own undo. */
    if (accept && !bass.preview) {
        undo_sound(t);
        role_set(t,bass.role);
        mark_dirty();
    } else if (accept && bass.role==ROLE_KIT) {
        uint8_t img[KIT_LEN];
        kit_factory(bass.pos,img);
        kit_apply(t,img,0);
        sound_edits &= ~(1u<<t);
        ui.pick_kit=bass.pos;
        lst.open=lst.bt=0;
    } else if (accept) {
        int i=role_index(bass.pos);
        preset_apply(t,i); /* capture the previous role in the same undo as its sound */
        role_set(t,bass.role);
        ui.preset_i=ui.pick_preset=(uint16_t)i;
        if (bass.shape) {
            bass_feel(proj.trk[t].par);
            engine_set_all(t);
            sound_edits |= 1u<<t;
        }
        /* Engine-specific subpages and their lists may no longer exist. */
        lst.open=lst.bt=0;
        if (sel_trk()==t && ui.page!=P_MOD && grp_index(ui.page)<0) ui.page=P_ENGINE;
        ui.touched=-1;
    } else if (bass.preview) {
        bass.preview=0;
        bass_listen();
    }
    bass.on=0;
    ui_redraw();
    say(accept ? "SET" : "BACK",accept ? (bass.preview ? candidate_name() : role_title[bass.role]) : "Original");
}
static void bass_input(uint32_t buttons, uint32_t keys)
{
    uint32_t down=buttons & ~home.buttons;
    home.buttons=buttons;
    home.keys &= keys;
    keys &= ~home.keys;
    uint32_t changed=bass.keys^keys;
    bass.keys=keys;
    for (int k=0;k<NKEYS;k++)
        if (changed>>k&1u) engine_key(bass.trk,bass.role==ROLE_KIT ? key_sound(k) : key_note(k),keys>>k&1u,127);
    int e[NE], moved=0;
    for (int i=0;i<NE;i++) moved |= (e[i]=plat_enc(i));
    if (down || moved || changed) ui.act_t=sp_in_t=plat_ms();
    if (down==(1u<<B_PLAY)) play_press();
    if (keys) return; /* never change a voice under a held key */
    if (down & HOME_BIT) { bass_close(0); return; }
    if (down==(1u<<B_SEL) && bass_can_set()) {
        if (bass.preview && !bass.confirm && (sound_edits>>bass.trk&1u)) { bass.confirm=1; return; }
        bass_close(1);
        return;
    }
    if (!moved) return;
    int d=e[EN_K2] ? e[EN_K2] : e[EN_SELECT] ? e[EN_SELECT] : e[EN_PRESET];
    if (bass.role==ROLE_KIT) {
        if (!d && !e[EN_K4]) return;
        bass.pos=(uint8_t)((bass.pos+d%NFKITS+NFKITS)%NFKITS);
    } else if (e[EN_K1]) {
        bass.role=(uint8_t)((bass.role+e[EN_K1]%NROLE+NROLE)%NROLE);
        bass.pos=bass.shape=bass.engine=0;
    } else if (e[EN_SELECT] && !bass.engine && bass.role==ROLE_BASS) {
        int g=(bass_group()+e[EN_SELECT]%BASS_GROUPS+BASS_GROUPS)%BASS_GROUPS;
        bass.pos=BASS_GROUP[g].first;
    } else if (d) {
        int local=(buttons>>B_EDIT&1) && e[EN_PRESET];
        if (local!=!!bass.engine) {
            const preset_t *current=bass_pick();
            bass.engine=local ? current->engine+1 : 0;
            bass.matched=0;
            bass.pos=0;
            int count=bass_count();
            for (int j=0;j<count;j++) if (&PRESETS[role_index(j)]==current) {
                bass.pos=(uint8_t)j;
                bass.matched=1;
                break;
            }
            bass.shape=0;
        }
        int n=bass_count();
        if (!bass.matched && d>0) --d;
        bass.pos=(uint8_t)((bass.pos+d%n+n)%n);
    } else if (e[EN_K3]) bass.shape=(uint8_t)((bass.shape+e[EN_K3]%3+3)%3);
    else if (!e[EN_K4]) return;
    bass.matched=1;
    bass.confirm=0;
    int preview=e[EN_K1] || e[EN_K2] || e[EN_SELECT] || e[EN_PRESET] || e[EN_K3] || e[EN_K4]>0;
    if (!preview && !bass.preview) return;
    bass.preview=(uint8_t)preview;
    bass_listen();
}

static void role_browse(int t, int d)
{
    if (home_blocked(HOME_BASS,t)) { preset_step(t,d); return; }
    if (!home_ready() || ui.keys || ui.held || ui.lockpg || latch_track) {
        say_no("SOUND","release keys / REC");
        return;
    }
    bass_open(t);
    if (!bass.on) return;
    int n=bass_count();
    bass.pos=(uint8_t)(bass.matched ? (bass.pos+d+n)%n : d>0 ? 0 : n-1);
    bass.preview=bass.matched=1;
    bass_listen();
}
