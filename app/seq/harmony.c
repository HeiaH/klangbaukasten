// SPDX-License-Identifier: MPL-2.0
/* Included by seq.c. One chord per grid event, no allocations or retuning of
 * voices belonging to the sequencer. The conductor underneath keeps running. */
enum { H_M, H_m, H_M7, H_m7, H_7, H_half, H_flat9, H_M9, H_m9, H_9, H_sus, H_power, H_13, H_dim };
const char *const hm_suffix[] = {"","m","maj7","m7","7","m7b5","7b9","maj9","m9","9","sus4","5","13","dim"};
/* Four conductor voices. Keep 3 and 7 for extended chords, omit the fifth. */
static const uint8_t hm_shape[][4] = {
    {0,4,7},{0,3,7},{0,4,7,11},{0,3,7,10},{0,4,7,10},{0,3,6,10},
    {0,4,10,13},{0,4,11,14},{0,3,10,14},{0,4,10,14},{0,5,7},{0,7},{0,4,10,21},{0,3,6}
};
#define HC(n,q) ((n) | (H_##q << 4))
/* Keep HC01 IDs in order. One style per group, one packed list of titles.
 * The sequencer still reads chords directly, without scanning UI strings.
 * Rows are group, minor destination, display title and the actual chords. */
const char *const hm_style[HM_GROUPS] = {"Jazz", "Soul", "R&B", "Blues", "Rock", "Pop", "EDM", "Film", "Gospel", "Bridge", "Forms"};
#define HM_LIBRARY(X) \
    X(m0, 0, 0, "ii V I", HC(2,m7),HC(7,7),HC(0,M7)) \
    X(m1, 0, 0, "Turn", HC(0,M7),HC(9,7),HC(2,m7),HC(7,7)) \
    X(m2, 0, 1, "ii V i", HC(2,half),HC(7,flat9),HC(0,m9)) \
    X(m3, 1, 0, "Down", HC(5,M9),HC(4,m7),HC(2,m9),HC(0,M9)) \
    X(m4, 1, 0, "Back", HC(5,m7),HC(10,7),HC(0,M9)) \
    X(m5, 2, 0, "Slow", HC(9,m9),HC(5,M7),HC(0,M7),HC(7,7)) \
    X(m6, 2, 0, "Loop", HC(2,m9),HC(7,7),HC(4,m7),HC(9,7)) \
    X(m7, 3, 0, "12", HC(0,7),HC(0,7),HC(0,7),HC(0,7),HC(5,7),HC(5,7),HC(0,7),HC(0,7),HC(7,7),HC(5,7),HC(0,7),HC(7,7)) \
    X(m8, 3, 0, "IV", HC(0,7),HC(5,7),HC(0,7),HC(0,7)) \
    X(m9, 4, 0, "Mixo", HC(0,M),HC(10,M),HC(5,M)) \
    X(m10, 4, 1, "Power", HC(0,power),HC(3,power),HC(5,power),HC(10,power)) \
    X(m11, 5, 0, "Axis", HC(0,M),HC(7,M),HC(9,m),HC(5,M)) \
    X(m12, 5, 0, "Four", HC(9,m),HC(5,M),HC(0,M),HC(7,M)) \
    X(m13, 6, 1, "Lift", HC(0,m),HC(5,M),HC(3,M),HC(10,M)) \
    X(m14, 6, 1, "Fest", HC(0,m),HC(8,M),HC(3,M),HC(10,M)) \
    X(m15, 7, 1, "Wide", HC(0,m),HC(8,M),HC(3,M),HC(5,m)) \
    X(m16, 7, 1, "Dark", HC(0,m),HC(10,M),HC(8,M),HC(7,flat9)) \
    X(m17, 8, 0, "Pass", HC(2,m7),HC(7,7),HC(4,m7),HC(9,7)) \
    X(m18, 8, 0, "Amen", HC(5,M7),HC(5,m7),HC(0,M9)) \
    X(m19, 9, 0, "I", HC(0,M7)) \
    X(m20, 9, 1, "i", HC(0,m9)) \
    X(m21, 9, 0, "V I", HC(7,7),HC(0,M9)) \
    X(m22, 9, 1, "V i", HC(7,flat9),HC(0,m9)) \
    X(m23, 9, 0, "ii V I", HC(2,m7),HC(7,7),HC(0,M9)) \
    X(m24, 9, 1, "ii V i", HC(2,half),HC(7,flat9),HC(0,m9)) \
    X(m25, 9, 0, "sub I", HC(2,m7),HC(1,7),HC(0,M9)) \
    X(m26, 9, 1, "sub i", HC(2,half),HC(1,7),HC(0,m9)) \
    X(m27, 10, 0, "Vamp", HC(0,M),HC(9,m)) \
    X(m28, 10, 0, "Doo Wop", HC(0,M),HC(9,m),HC(5,M),HC(7,M)) \
    X(m29, 10, 0, "Standard", HC(0,M7),HC(9,m7),HC(2,m7),HC(7,7)) \
    X(m30, 10, 0, "Rag", HC(0,M),HC(9,7),HC(2,7),HC(7,7)) \
    X(m31, 10, 0, "Lydian", HC(0,M),HC(2,M),HC(5,M),HC(0,M)) \
    X(m32, 10, 0, "Ballad", HC(0,M),HC(4,m),HC(5,M),HC(7,M)) \
    X(m33, 10, 0, "Blues 8", HC(0,7),HC(0,7),HC(5,7),HC(5,7),HC(0,7),HC(7,7),HC(0,7),HC(7,7)) \
    X(m34, 10, 1, "Minor 12", HC(0,m7),HC(0,m7),HC(0,m7),HC(0,m7),HC(5,m7),HC(5,m7),HC(0,m7),HC(0,m7),HC(7,m7),HC(5,m7),HC(0,m7),HC(0,m7))
#define HM_TITLE(id, g, minor, name, ...) name "\0"
const char hm_titles[] = HM_LIBRARY(HM_TITLE);
#undef HM_TITLE
/* Byte offsets instead of flash pointers. Layout, data and offsets come
 * from the same rows so the HC01 IDs cannot drift between tables. */
#define HM_BYTES(id,g,m,name,...) uint8_t id[sizeof((uint8_t[]){__VA_ARGS__})];
typedef struct { HM_LIBRARY(HM_BYTES) } hm_data_t;
#undef HM_BYTES
#define HM_BYTES(id,g,m,name,...) __VA_ARGS__,
static const uint8_t hm_data[]={ HM_LIBRARY(HM_BYTES) };
#undef HM_BYTES
_Static_assert(sizeof hm_data==sizeof(hm_data_t) && sizeof hm_data<=256,"Harmony offsets");
#define HM_ROW(id,g,minor,name,...) {g,minor,sizeof((uint8_t[]){__VA_ARGS__}),__builtin_offsetof(hm_data_t,id)},
const hm_move_t hm_moves[] = { HM_LIBRARY(HM_ROW) };
#undef HM_ROW
#undef HM_LIBRARY
_Static_assert(sizeof hm_moves / sizeof *hm_moves == HM_MOVES, "check harmony library IDs");
#undef HC

uint8_t hm_chord(hm_block_t b, unsigned index)
{
    const hm_move_t *m = &hm_moves[b.move];
    int v;
    if (b.degrees) {
        /* Natural minor shares its diatonic triads with relative major.
         * I and the upper I have the same pitch class. */
        unsigned d = ((b.degrees >> (4*(index&7))) & 15u);
        d = (d + (m->minor ? 4u : 6u)) % 7;
        unsigned quality = d==6 ? (b.color>=2 ? H_half : H_dim) :
                           d==4 && b.color>=2 ? H_7 :
                           (d==1 || d==2 || d==5) ? H_m : H_M;
        v = (int)(quality<<4) | ((12*d+5)/7 + (m->minor ? 3 : 0))%12;
    } else v = hm_data[m->at + index % m->count];
    int q = v >> 4;
    if (b.color && q != H_dim && q != H_half && q != H_flat9 && q != H_power) {
        static const uint8_t colors[][3] = {
            {H_M,H_m,H_M},{H_M7,H_m7,H_7},{H_M9,H_m9,H_9},{H_sus,H_sus,H_sus},{H_M9,H_m9,H_13}
        };
        q = colors[b.color-1][q == H_7 ? 2 : q == H_m || q == H_m7 || q == H_m9];
    }
    return (uint8_t)((q << 4) | ((v & 15) + b.root) % 12);
}

/* KQ_PREVIEW owns 0x500. A Step/Learn preview can share the chord's track and pitch. */
#define TAG_HM 0x700u
#define TAG_BASS 0x600u
static void hm_bass_off(seq_t *s, const seq_sink_t *o)
{
    hm_state_t *h = &s->hm;
    if (h->bass_note) {
        player_note_off(s,h->bass_track,h->bass_note,TAG_BASS | h->bass_note,o);
        h->bass_note = 0;
    }
}
static void hm_chords_off(seq_t *s, const seq_sink_t *o)
{
    hm_state_t *h = &s->hm;
    for (uint32_t w = h->sounding; w; w >>= 8) {
        int n = (int)(w & 255);
        player_note_off(s, h->track, n, TAG_HM | (unsigned)n, o);
    }
    h->sounding = 0;
}
static void hm_release(seq_t *s, const seq_sink_t *o)
{
    hm_bass_off(s,o);
    hm_chords_off(s,o);
}
static void hm_end(seq_t *s, const seq_sink_t *o)
{
    hm_release(s,o);
    s->hm.resolve=0;
    s->hm.from_scene=0;
    s->hm.active = HM_IDLE;
    s->hm.word = s->hm.prior = 0;
    s->hm.remaining = 0;
}

/* Place each chord tone in a compact register. Rotate the inversion to
 * minimize motion between adjacent voicings. Root remains separate for bass. */
uint32_t hm_voicing(uint8_t chord, uint32_t prev, int voice)
{
    uint8_t note[4];
    int count = 0, cost = 999;
    uint32_t best = 0;
    for (int i=0; i<4; i++) {
        int n = hm_shape[chord >> 4][i];
        if (i && !n) break;
        note[count++] = (uint8_t)(54 + ((chord & 15) + n + 6) % 12);
    }
    if (voice != HV_AUTO) {
        /* Root position from C4 to B4. Sort again after octave displacements. */
        for (int i=0;i<count;i++) note[i]=(uint8_t)(60+(chord&15)+hm_shape[chord>>4][i]);
        if (voice == HV_OPEN && count >= 3) note[1]+=12;
        if (voice == HV_DROP2 && count >= 3) note[count-2]-=12;
        if (voice == HV_INV1 || voice == HV_INV2) note[0]+=12;
        if (voice == HV_INV2 && count >= 3) note[1]+=12;
        return chord_word(note,count);
    }
    uint32_t sorted = chord_word(note,count);
    for (int start=0; start<count; start++) {
        int score = 0;
        uint32_t word = 0;
        for (int i=0; i<count; i++) {
            int idx = (start+i) % count;
            int n = ((sorted >> (8*idx)) & 255) + (idx < start ? 12 : 0);
            int before = (prev >> (8*i)) & 255;
            int d = n - (before ? before : 56+4*i);
            score += d < 0 ? -d : d;
            word |= (uint32_t)n << (8*i);
        }
        if (score < cost) cost = score, best = word;
    }
    return best;
}
static int hm_audible(const seq_t *s,int t)
{
    return t>=0 && t<NTRK && !is_drum(s,t) && s->par[t][TP_ENGINE]!=EG_MIDI &&
        s->par[t][TP_ENGINE]!=EG_SLICE && !trk_off(s,t) && !(s->mute >> t & 1u) && !punch_muted(s,t);
}
static void hm_sound(seq_t *s, uint8_t chord, const seq_sink_t *o)
{
    hm_state_t *h = &s->hm;
    hm_release(s,o);
    h->chord = chord;
    uint32_t voiced = hm_voicing(chord,h->prior,h->band.voice);
    h->prior = voiced;
    /* W8 puts the tonic an octave higher without pulling the next
     * automatic inversion or the separate bass up with it. */
    if (h->live ? h->live==8 : ((h->active==HM_MOVE || h->active==HM_CHAIN) && h->pos<8 &&
        ((h->run.block[h->slot].degrees >> (4*h->pos))&15u)==8))
        voiced=hm_upper(voiced);
    uint8_t notes[4] = {0};
    for (int i=0; i<4; i++) {
        int v = hm_shape[chord >> 4][i];
        if (!i || v) notes[i] = (uint8_t)(60 + (chord & 15) + v);
    }
    h->word = chord_word(notes,4);
    s->brain_hit++;
    /* Dedicated root in C2..B2, independent of the inversion and Follow. */
    int bass = h->band.bass - 1;
    if (bass != h->out-1 && hm_audible(s,bass)) {
        h->bass_note = (uint8_t)(36+(chord&15));
        h->bass_track = (uint8_t)bass;
        player_note_on(s,bass,h->bass_note,90,0,TAG_BASS | h->bass_note,o);
    }
    int t = h->out - 1;
    if (!hm_audible(s,t)) return;
    h->track = (uint8_t)t;
    h->sounding = voiced;
    for (uint32_t w=h->sounding; w; w >>= 8) {
        int n = (int)(w & 255);
        player_note_on(s,t,n,86,0,TAG_HM | (unsigned)n,o);
    }
}
/* Advance even under a hold. -1 means no new score event (C is zero). */
static int hm_advance(seq_t *s, const seq_sink_t *o)
{
    hm_state_t *h = &s->hm;
    int scene=h->scene_pending;
    h->scene_pending=0;
    /* A scene change wins over a pending edit. While playing, keep the
     * cursor on edits, but re-evaluate the old link on last-note removal. */
    if (h->request==HM_PATCH && (scene || !s->in_bar)) {
        h->request=0;
        if (!scene && h->local && s->scene<NSCENE) {
            const hm_block_t *edit=&h->local[s->scene];
            if (h->from_scene && edit->degrees) h->run.block[0]=*edit;
            else if (edit->degrees || h->from_scene) scene=s->scene+1;
        }
    }
    int valid=scene && scene<=NSCENE;
    const hm_block_t *local=valid && h->local ? &h->local[scene-1] : 0;
    int link=valid ? h->band.link[scene-1] : HL_KEEP;
    /* A linked launch owns its downbeat, even when the UI has not yet
     * cleared the drop macros. Never transpose the incoming scene. */
    if (scene || h->request) h->resolve=0;
    if (h->resolve && !s->in_bar && (h->active==HM_MOVE || h->active==HM_CHAIN)) {
        hm_block_t key=h->run.block[h->slot];
        h->resolve=0;
        h->left=(uint8_t)bar_now(s);
        return key.root | ((hm_moves[key.move].minor?H_m:H_M)<<4);
    }
    /* Explicit W13/W14 wins on launch. Scene cues can fall inside a bar. */
    if (!s->in_bar && (h->request == HM_MOVE || h->request == HM_CHAIN)) {
        h->from_scene=0;
        h->run = h->queued;
        h->active = h->request;
        h->request = 0;
        h->slot = h->pos = 0;
    } else if (local && local->degrees) {
        h->request=0;
        h->run.block[0]=*local;
        h->run.count=h->from_scene=1;
        h->active=HM_MOVE;
        h->slot=h->pos=0;
    } else if (link != HL_KEEP || (scene && h->from_scene)) {
        h->from_scene=0;
        h->request=0;
        if (link==HL_CHAIN && h->bank.count) {
            h->run=h->bank;
            h->active=HM_CHAIN;
        } else if (link>=HL_FIRST && link<=h->bank.count) {
            h->run.count=1;
            h->run.block[0]=h->bank.block[link-1];
            h->active=HM_MOVE;
        } else {
            if (h->live) h->active=HM_IDLE;
            else hm_end(s,o);
            return -1;
        }
        h->slot=h->pos=0;
    } else {
        if (h->active != HM_MOVE && h->active != HM_CHAIN) return -1;
        if (--h->left) return -1;
        ++h->pos;
    }
    hm_block_t b = h->run.block[h->slot];
    /* Each stored move has at least one chord. Gaps are keyboard positions,
     * not extra bars. A live edit never rewinds the sequence clock. */
    for (;;) {
        if (!b.degrees) {
            if (h->pos < hm_moves[b.move].count) break;
        } else {
            while (h->pos<8 && !(b.degrees >> (4*h->pos) & 15u)) h->pos++;
            if (h->pos<8) break;
        }
        h->pos=0;
        h->slot=(uint8_t)((h->slot+1)%h->run.count);
        b=h->run.block[h->slot];
    }
    h->left = (uint8_t)(b.time < 2 ? 4u << b.time : bar_now(s) << (b.time-2));
    unsigned x=scene?0:h->tension;
    uint8_t chord=hm_chord(b,h->pos);
    if (x>=75) {
        /* Dominant of the local tonic. Strongest level adds a flat ninth. */
        chord=(uint8_t)(((b.root+7)%12) | ((x>=90?H_flat9:H_7)<<4));
    } else if (x>=25) {
        b.color=x>=50?3:2;
        chord=hm_chord(b,h->pos);
    }
    return chord;
}
static void hm_tick(seq_t *s, const seq_sink_t *o)
{
    hm_state_t *h=&s->hm;
    int event=hm_advance(s,o);
    if (event>=0) h->score=(uint8_t)event;
    /* Commit before the other tracks fire. Restore even in the middle
     * of a two-bar chord. Never retrigger on a hidden score change. */
    if (!s->in_bar && h->cue) {
        h->live=h->cue;
        h->cue=0;
        if (h->live==9) {
            h->live=0;
            if (h->active==HM_IDLE) { hm_end(s,o); return; }
        } else h->held_chord=h->cue_chord;
    } else if (h->live ? h->word!=0 : event<0) {
        /* After STOP the held degree survives but its audio word is empty. */
        return;
    }
    hm_sound(s,h->live ? h->held_chord : h->score,o);
}
static void hm_poll(seq_t *s, uint32_t samples, const seq_sink_t *o)
{
    hm_state_t *h = &s->hm;
    if (h->request == HM_OFF) {
        h->scene_pending=0;
        h->request = 0;
        if (h->live && s->playing) h->active=HM_IDLE;
        else hm_end(s,o);
    } else if (h->request == HM_PREVIEW) {
        h->request = 0;
        if (!s->playing) {
            h->active = HM_PREVIEW;
            h->remaining = SEQ_FS;
            hm_sound(s,h->audition,o);
        }
    } else if (h->active == HM_PREVIEW) {
        if (s->playing || h->remaining <= samples) hm_end(s,o);
        else h->remaining -= samples;
    }
    if (h->sounding && (h->out != h->track+1 || !hm_audible(s,h->track))) hm_chords_off(s,o);
    if (h->bass_note && (h->band.bass != h->bass_track+1 || h->band.bass==h->out ||
        !hm_audible(s,h->bass_track))) hm_bass_off(s,o);
}
