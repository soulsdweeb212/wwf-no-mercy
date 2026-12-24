#include "common.h"

#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150648 for a variable of its own; overlay 5's is D_80150648_ovl5. Page is port_decls.h's
 * CreatePage (the page to go back to, at +4, is an address). */
#define D_80150648 D_80150648_ovl5
typedef CreatePage Page;
#else
typedef struct { s32 unk0; s32 unk4; } Page;
#endif
typedef struct { s8 b[0x3F]; } Parts;
typedef struct {
    s8 pad0[0x2AF];
    Parts parts;
    s8 pad2EE[2];
    u16 unk2F0;
    s8 pad2F2[0xA];
    s16 unk2FC;
    s8 pad2FE[6];
    u16 unk304;
    s8 pad306[2];
    s32 unk308;
} Sub;
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s8 pad0[0xE];     /* N64 +0x000 */
    u16 trig;         /* N64 +0x00E */
    s8 pad10[0x8];    /* N64 +0x010 */
    Page *page;       /* N64 +0x018 */
    s8 pad1C[0xA8];   /* N64 +0x01C */
    s32 unk70;        /* N64 +0x070 */
    s8 pad74[0xC4];   /* N64 +0x074 */
    s32 unkD4;        /* N64 +0x0D4 */
    s8 padD8[0x2FC];  /* N64 +0x0D8 */
    s32 unk258;       /* N64 +0x258 */
    s32 unk25C;       /* N64 +0x25C */
    s32 unk260;       /* N64 +0x260 */
    s32 unk264;       /* N64 +0x264 */
    s8 pad268[0x258]; /* N64 +0x268 */
    Sub *sub;         /* N64 +0x4BC */
    s32 *unk4C0;      /* N64 +0x4C0 */
    s32 unk4C4;       /* N64 +0x4C4 */
} Work;
_Static_assert(offsetof(Work, page) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Work, unk70) == OVL5_SCENE_PC_OFFSET(0x70) &&
                   offsetof(Work, unkD4) == OVL5_SCENE_PC_OFFSET(0xD4) &&
                   offsetof(Work, unk258) == OVL5_SCENE_PC_OFFSET(0x258) &&
                   offsetof(Work, unk25C) == OVL5_SCENE_PC_OFFSET(0x25C) &&
                   offsetof(Work, unk260) == OVL5_SCENE_PC_OFFSET(0x260) &&
                   offsetof(Work, unk264) == OVL5_SCENE_PC_OFFSET(0x264) &&
                   offsetof(Work, sub) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Work, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Work, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Work follows Ovl5Scene");
#else
typedef struct {
    s8 pad0[0xE];
    u16 trig;
    s8 pad10[8];
    Page *page;
    s8 pad1C[0x54];
    s32 unk70;
    s8 pad74[0x60];
    s32 unkD4;
    s8 padD8[0x180];
    s32 unk258;
    s32 unk25C;
    s32 unk260;
    s32 unk264;
    s8 pad268[0x254];
    Sub *sub;
    s32 *unk4C0;
    s32 unk4C4;
} Work;
#endif

void func_80108548_ovl5(s16, u32);
void func_80121BD0_ovl5(u8);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80123074_ovl5 (u8 parameters) */
void func_80123074_ovl5(s32, u8, s32, s32);
#endif
extern u8 D_801479A4;
extern u8 D_80150610;
extern s32 D_80150620;
extern s8 D_80150624;
extern s16 D_80150626;
extern s16 D_80150628;
extern u16 D_8015062A;
extern s32 D_80150640;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150644 and D_80150648 (CreatePage *) */
extern s32 *D_80150644;
extern s32 *D_80150648;
#endif
extern s32 *D_8016D9D0;
extern s32 *D_8016D9DC;
extern Parts D_8016D9E8;
extern s32 D_8016DA2C;

s32 func_80120170_ovl5(Work *arg0) {
    if (D_801479A4 != 0) {
        if (arg0->sub->unk2FC == 0) {
            arg0->unk258 = D_80150626;
            arg0->unk25C = D_80150628;
            arg0->sub->unk2F0 = D_8015062A;
            arg0->sub->parts = D_8016D9E8;
            D_801479A4 = 0;
            arg0->unk260 = 0;
#ifdef TARGET_PC
            /* PC: the page to go back to lies in this screen's record at +0xD4 (its PC layout is the next wave's). */
            D_80150648 = (CreatePage *)&arg0->unkD4;
#else
            D_80150648 = &arg0->unkD4;
#endif
            D_80150640 = 3;
            D_80150644 = 0;
            arg0->sub->unk304 |= 2;
            arg0->unk264 = 1;
        }
        return 0;
    }
    if (arg0->trig & 0x8000) {
        func_80121BD0_ovl5(D_80150620);
        func_80123074_ovl5(arg0->page->unk0, D_80150610, 0, -1);
        D_8016DA2C = 0xF;
        D_80150624 = 1;
        func_80108548_ovl5(0x402, 0x80);
        *D_8016D9D0 = arg0->unk258;
        *D_8016D9DC = arg0->unk25C;
        D_801479A4 = 1;
        return 0;
    }
    if (arg0->trig & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        D_801479A4 = 1;
        return 0;
    }
    return 1;
}
