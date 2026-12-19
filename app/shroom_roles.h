// SPDX-License-Identifier: MPL-2.0
/* A role is a browsing preference. trk_t is saved and undone as a unit.
 * rsv[3] low nibble stays WEAVE, GROUP and ARP KEYS. High nibble zero
 * (old projects) uses the track default. A drum engine always uses kits. */
enum { ROLE_BASS, ROLE_CHORD, ROLE_PAD, ROLE_LEAD, ROLE_KEYS, ROLE_PLUCK, ROLE_FX, NROLE, ROLE_KIT=NROLE };
_Static_assert(NROLE<=15 && NTRK==NROLE+1, "track role storage and defaults");
static const char *const role_title[]={"Bass","Chords","Pads","Lead","Keys","Pluck","FX","Drums"};
#define RBIT(x) (1u<<RL_##x)
static const uint16_t role_mask[NROLE]={
    RBIT(BASS), RBIT(CHORD)|RBIT(STAB)|RBIT(BRASS)|RBIT(KEYS),
    RBIT(PAD)|RBIT(STRINGS), RBIT(LEAD), RBIT(KEYS), RBIT(PLUCK)|RBIT(BELL), RBIT(FX)
};
#undef RBIT
static int role_at(int t)
{
    if (proj.trk[t].par[TP_ENGINE]==EG_DRUMLINE) return ROLE_KIT;
    unsigned code=proj.trk[t].rsv[3]>>4;
    if (code && code<=NROLE) return (int)code-1;
    return t ? t-1 : ROLE_KEYS;
}
static void role_set(int t,int role)
{
    if (role>=0 && role<NROLE)
        proj.trk[t].rsv[3]=(uint8_t)((proj.trk[t].rsv[3]&15u) | ((role+1)<<4));
}
