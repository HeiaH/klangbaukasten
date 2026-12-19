/* SPDX-License-Identifier: MPL-2.0 */
/* Bluetooth MIDI. Preserve the legacy audio flag (rsv[2] bit 6) without acting on it. */
#define BT_MIDI_OFF 128u                             /* proj.rsv[2]: Bluetooth MIDI off (no advertising, no links) */
#define BT_ROWS 8                                    /* the devices a list shows */

static struct {
    uint8_t midi;                                    /* Bluetooth MIDI on, as the player set it */
    uint8_t boot;                                    /* power-on: apply the MIDI setting when the radio is ready */
    uint32_t t0;                                     /* MIDI discovery start */
    int32_t pin;                                     /* the pairing code said last (-1 none) */
} bt;
static char bt_nm[BT_ROWS][21];                      /* the list's devices' names (its rows point here) */

#ifdef PLAT_HOST
static int sim_passkey = -1;                         /* the script's "passkey N" (host.c): a pairing waiting */
#endif
#if defined(PLAT_HOST) && !defined(PLAT_WEB)
#define BT_PASSKEY() sim_passkey
#else
#define BT_PASSKEY() plat_ble_passkey()
#endif

/* the Bluetooth MIDI device: connected, connecting, or idle (Setup "none", GLO's list "choose"); a computer's link
 * leaves no room for one */
static void bt_dev_text(char *t, const char *idle, const char *off)
{
    int d = plat_ble_device();
    *t = 0;
    s_cat(t, !bt.midi ? off : d == BLE_DEV_READY ? btdev_name() : d == BLE_DEV_CONNECTING || d == BLE_DEV_SEARCHING ? "connecting"
             : plat_ble_linked() ? "computer connected" : idle);
}
static void bt_keep(void)                          /* the settings, into the project (saved as any change) */
{
    proj.rsv[2] = (uint8_t)(bt.midi ? proj.rsv[2] & ~BT_MIDI_OFF : proj.rsv[2] | BT_MIDI_OFF);
}
