/* SPDX-License-Identifier: GPL-3.0-only */
/* The firmware's side of the BLE-MIDI peripheral (ble/ble.h, FELUCCA_BLE): the four MIDI hooks the stack calls from
 * its interrupts, the bond and identity hooks of its pairing, and the boot call. Included from felucca.c after
 * usb.c (midi_enqueue is static there, in the same translation unit).
 *
 * Status (feat/ble-midi): untested on a real FM-1. MIDI in reaches the sequencer's input as source BLE_MIDI_SRC;
 * MIDI out over BLE is not sent yet; the bond is not kept across power-offs (pairing is needed again after a reboot). */
#include "../ble/ble.h"

#if FELUCCA_BLE

/* the MIDI IN source of a BLE message: USB is 0 and the TRS jack 2 (midi_enqueue callers, fm_midi_src in seq.c) */
#define BLE_MIDI_SRC 3u

/* the random static address (its two top bits are 11, as the spec wants): fixed, so the name FM1-XXXX is stable */
static const uint8_t BLE_ADDR[6] = {0x31, 0x4D, 0x46, 0x00, 0x00, 0xC0};

/* boot: the stack's address (ble_init before the driver's interrupts are on, ble/ble.h). Advertising is not on yet:
 * fa_cfg_load sets it from GLOBAL > BLUETOOTH (ble_set_on) */
static uint8_t ble_up;                  /* ble_init has run: before it, ble_set_on does nothing */
static void ble_boot(void)
{
    ble_init(BLE_ADDR, 1);
    ble_up = 1;
}

/* GLOBAL > BLUETOOTH: advertising and the link on (1) or off (0; a central connected is let go) */
static void ble_set_on(uint8_t on)
{
    if (ble_up)
        ble_enable(on ? 1 : 0);
}

/* ---- the four MIDI hooks (BLE interrupts' context: single producer per ring) ---- */
int ble_app_midi_peek(uint32_t *pkt, uint32_t *t_ms)
{
    (void)pkt;
    (void)t_ms;
    return 0;                        /* nothing to send to the central yet */
}

void ble_app_midi_pop(void)
{
}

void ble_app_midi_in(uint32_t pkt, uint16_t ts, uint16_t last_ts)
{
    (void)ts;
    (void)last_ts;
    midi_enqueue(pkt, BLE_MIDI_SRC);  /* the same queue as USB and the TRS jack; its time is the millisecond now */
}

void ble_app_state(void)
{
}

/* ---- pairing: nothing kept yet (ble/ble.h BLE_SMP_LEGACY) ---- */
void ble_app_bond(const uint8_t rand[8], uint16_t ediv, const uint8_t ltk[16])
{
    (void)rand;
    (void)ediv;
    (void)ltk;
}

void ble_app_peer_id(const uint8_t irk[16], const uint8_t addr[6], uint8_t addr_rand)
{
    (void)irk;
    (void)addr;
    (void)addr_rand;
}

#endif
