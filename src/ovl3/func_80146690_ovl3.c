#include "common.h"

#ifndef TARGET_PC /* on PC, a command is port.h's Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    u8 pad0[0x12];
    u8 unk12;
    u8 unk13; /* 1 = another entry follows */
} Ent;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
#ifdef TARGET_PC
    /* PC: an s32, which func_80126624_ovl3 sets to an entry's unk56 (sw); the N64 reads its low byte as byte +0xF. */
    s32 unkC;
#else
    u8 padC[3];
    u8 unkF;
#endif
} Arg;

typedef struct {
    u8 pad0[0x1A];
    u16 unk1A;
} Pad;

#ifdef TARGET_PC
/* PC: the u16 that this file reads at D_8009EDB0 + 0x1A is the buttons pressed of port 3 of the main program's
 * PadRecord D_8009EDA0[4] (0x10 + 0x1A = 3 * 0xC + 6). */
extern PadRecord D_8009EDA0[4];
#else
extern Pad D_8009EDB0;
#endif
extern s32 D_80151550;
extern Ent *D_80151508[];
extern Ent *D_8015152C[];
extern void *D_801511C0[];
extern void *D_801513C0[];
extern void *D_80151454[];
extern void *D_801514DC[];
void func_80146800_ovl3(Gfx **, void **, Ent *, void *, void *, s32, s32, Arg *);
void func_80146AF0_ovl3(Gfx **, void **, Arg *);

/* func_80146690_ovl3 - name: drawBracketTree(gfx, vtx, info)
 *
 * Draws the lines of a tournament bracket (inferred): sets the colour (SETPRIMCOLOR with info +0x0F), its two halves
 * (func_80146800_ovl3 for rows info +4 and, when not 0, +8), and while D_80151550 bit 0 is set the growing line
 * (func_80146AF0_ovl3); Z pressed (bit 0x2000 of the u16 at D_8009EDB0 +0x1A, inferred: a controller's presses)
 * toggles it.
 */
void func_80146690_ovl3(Gfx **arg0, void **arg1, Arg *arg2) {
    Gfx *g = *arg0;
    void *v = *arg1;

#ifdef TARGET_PC
    /* PC: unkC's low byte, the byte at +0xF on the big-endian N64 (see Arg). */
    GW(g++, 0xFA000000, arg2->unkC & 0xFF);
#else
    GW(g++, 0xFA000000, arg2->unkF);
#endif
#ifdef TARGET_PC
    /* PC: D_8009EDA0[3].pressed, as above. */
    if (D_8009EDA0[3].pressed & 0x2000) {
        D_80151550 ^= 1;
    }
#else
    if (D_8009EDB0.unk1A & 0x2000) {
        D_80151550 ^= 1;
    }
#endif
    func_80146800_ovl3(&g, &v, D_80151508[arg2->unk4], D_801511C0[0], D_80151454[0], 0, D_80151550, arg2);
    if (arg2->unk8 != 0) {
        func_80146800_ovl3(&g, &v, D_8015152C[arg2->unk8], D_801513C0[0], D_801514DC[0], 1, D_80151550, arg2);
    }
    if (D_80151550 & 1) {
        func_80146AF0_ovl3(&g, &v, arg2);
    }
    GW(g++, 0xE7000000, 0);
    *arg0 = g;
    *arg1 = v;
}
