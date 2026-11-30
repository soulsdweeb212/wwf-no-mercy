#include "common.h"

typedef struct {
    char pad0[4];
    u16 button;
    u16 press;
    u16 release;
    s8 x;
    s8 y;
} PadState;

typedef struct {
    f32 x, y;
    u16 held;
    u16 pressed;
    u16 released;
    u16 changed;
    u16 repeat;
    u16 repeat2;
} Input;

extern PadState D_8009EDA0[4];
extern u16 D_80147D10;
extern s32 D_8016D950[16];
extern s32 D_8016D990[16];

void bzero(void *, s32);

/* Reads the first controller: stick, buttons, buttons with auto-repeat (held for 16 frames), and every fourth frame. */
void func_80146EC0_ovl5(Input *in) {
    s32 *delay;
    s32 *rate;
    s32 i;

    bzero(in, sizeof(Input));
    if (D_8009EDA0[0].x >= -3 && D_8009EDA0[0].x <= 3) {
        in->x = 0.0f;
    } else {
        in->x = D_8009EDA0[0].x * 0.0125f;
    }
    if (D_8009EDA0[0].y >= -3 && D_8009EDA0[0].y <= 3) {
        in->y = 0.0f;
    } else {
        in->y = D_8009EDA0[0].y * 0.0125f;
    }
    in->held = D_8009EDA0[0].button;
    if (D_80147D10 == 0xFFFF) {
        D_80147D10 = in->held;
    }
    in->changed = D_80147D10 ^ in->held;
    in->pressed = in->changed & in->held;
    in->released = in->changed & D_80147D10;
    for (delay = D_8016D950, rate = D_8016D990, i = 0; i < 16; delay++, rate++, i++) {
        if (*delay < 16) {
            (*delay)++;
            in->repeat |= in->pressed & (1 << i);
        } else {
            in->repeat |= in->held & (1 << i);
        }
        if (*rate < 3) {
            (*rate)++;
            in->repeat2 |= in->pressed & (1 << i);
        } else {
            in->repeat2 |= in->held & (1 << i);
            *rate = 0;
        }
        if ((in->changed >> i) & 1) {
            *delay = 0;
            *rate = 0;
        }
    }
    D_80147D10 = in->held;
}
