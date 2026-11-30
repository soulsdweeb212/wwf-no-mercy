#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x10];
    Gfx *unk18;
    u8 *unk1C;
    u8 unk20;
    u8 pad21[0xC3];
    s32 unkE4[8];
    s32 unk104;
    u8 pad108[0x34];
} Obj;

#define gSPEndDisplayList(pkt) \
    { \
        Gfx *_g = (Gfx *)(pkt); \
        _g->w0 = 0xDF000000; \
        _g->w1 = 0; \
    }

void func_80140918_ovl5(s32 *);
extern Obj *D_8016CA24[2];
extern u8 D_8016CA34;

/* Takes the other set of 0x41 objects and empties it. */
void func_80138FF4_ovl5(void) {
    s32 i;
    Obj *p;

    D_8016CA34 ^= 1;
    p = D_8016CA24[D_8016CA34];
    for (i = 0; i < 0x41; p++, i++) {
        p->unk0 = 0;
        p->unk4 = 0;
        p->unk104 = 0;
        p->unk20 = 0x80;
        gSPEndDisplayList(p->unk18);
        if (p->unk1C != NULL) {
            *(s32 *)(p->unk1C + 0x24) = 0;
        }
        func_80140918_ovl5(p->unkE4);
    }
}
