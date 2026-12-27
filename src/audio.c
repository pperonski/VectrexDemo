#include <vectrex/bios.h>
#include "audio.h"
#include "song_data.h"
#include "global.h"

static const uint8_t kick_tp_lo[4] = {250 & 255, 500 & 255, 900 & 255, 1400 & 255};
static const uint8_t kick_tp_hi[4] = {250 >> 8, 500 >> 8, 900 >> 8, 1400 >> 8};
static const uint8_t kick_v[4] = {15, 13, 10, 6};
static const uint8_t snare_v[4] = {14, 11, 8, 5};
static const uint8_t hat_v[2] = {9, 5};
static const uint8_t lead_v[4] = {0, 9, 11, 13};

#ifndef WP_WORK_REVERSED
#define WP_WORK_REVERSED 1
#endif
#define WORK ((uint8_t *)0xC83F)
#if WP_WORK_REVERSED
#define SETREG(r, v) (WORK[13 - (r)] = (v))
#else
#define SETREG(r, v) (WORK[(r)] = (v))
#endif

void vx_do_sound(void)
{
    asm
    {
        pshs  u,y
        lda   #$D0
        tfr   a,dp             ; Do_Sound needs DP = $D0; CMOC code never uses DP
        jsr   $F289            ; Do_Sound
        puls  u,y
    }
}

static void load_step()
{
    const uint8_t *o = song_order[GLOBALS.wp_bar];
    uint8_t d = drum_pat[o[2] & 15][GLOBALS.wp_step >> 2];
    GLOBALS.cur_bass = bass_pat[o[0]][GLOBALS.wp_step];
    GLOBALS.cur_lead = lead_pat[o[1]][GLOBALS.wp_step];
    GLOBALS.cur_drum = (d >> ((GLOBALS.wp_step & 3) << 1)) & 3;
    GLOBALS.cur_loud = o[2] >> 4;
}

void wp_init()
{
    uint8_t i;
    vx_music_flag(0); /* keep the BIOS music player idle */
    for (i = 0; i < 14; i++)
        GLOBALS.regs[i] = 0;
    GLOBALS.regs[13] = 0x08; /* repeating saw down; never changed */
    GLOBALS.wp_acc = 0;
    GLOBALS.wp_fi = 0;
    GLOBALS.wp_step = 0;
    GLOBALS.wp_bar = 0;
    load_step();
}

/* returns 0 when the song has ended (call wp_init() to loop) */
uint8_t wp_frame()
{
    uint8_t i, mix, vc;
    uint16_t t;

    if (GLOBALS.wp_acc >= WP_STEP_LEN)
    {
        GLOBALS.wp_acc -= WP_STEP_LEN;
        GLOBALS.wp_fi = 0;
        if (++GLOBALS.wp_step == 16)
        {
            GLOBALS.wp_step = 0;
            if (++GLOBALS.wp_bar == SONG_BARS)
                return 0;
        }
        load_step();
    }
    GLOBALS.wp_acc += WP_STEP_ADD;

    GLOBALS.regs[11] = bass_ep[GLOBALS.cur_bass];
    GLOBALS.regs[12] = 0;
    GLOBALS.regs[8] = GLOBALS.cur_loud ? 0x10 : 0;

    t = lead_tp[GLOBALS.cur_lead];
    GLOBALS.regs[2] = (uint8_t)(t & 255);
    GLOBALS.regs[3] = (uint8_t)(t >> 8);
    GLOBALS.regs[9] = (lead_v[GLOBALS.cur_loud] > GLOBALS.wp_fi) ? (uint8_t)(lead_v[GLOBALS.cur_loud] - GLOBALS.wp_fi) : 0;

    mix = 0x39; /* tone B on; A, C tone off; all noise off; port A input */
    vc = 0;
    if (GLOBALS.cur_drum == 1 && GLOBALS.wp_fi < 4)
    {
        GLOBALS.regs[4] = kick_tp_lo[GLOBALS.wp_fi];
        GLOBALS.regs[5] = kick_tp_hi[GLOBALS.wp_fi];
        mix &= ~0x04;
        vc = kick_v[GLOBALS.wp_fi];
    }
    else if (GLOBALS.cur_drum == 2 && GLOBALS.wp_fi < 4)
    {
        GLOBALS.regs[6] = 6;
        mix &= ~0x20;
        vc = snare_v[GLOBALS.wp_fi];
    }
    else if (GLOBALS.cur_drum == 3 && GLOBALS.wp_fi < 2)
    {
        GLOBALS.regs[6] = 1;
        mix &= ~0x20;
        vc = hat_v[GLOBALS.wp_fi];
    }
    GLOBALS.regs[7] = mix;
    GLOBALS.regs[10] = vc;

    for (i = 0; i < 14; i++)
        SETREG(i, GLOBALS.regs[i]);
    GLOBALS.wp_fi++;
    return 1;
}