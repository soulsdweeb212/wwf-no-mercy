#include "common.h"

#ifdef TARGET_PC
/* PC: overlay 4 uses 0x80150508 and 0x80150648 for variables of its own; overlay 5's are D_80150508_ovl5 and
 * D_80150648_ovl5. Ent is port_decls.h's CreateTeam, the rows of D_80150508_ovl5. */
#define D_80150508 D_80150508_ovl5
#define D_80150648 D_80150648_ovl5
typedef CreateTeam Ent;
#else
typedef struct { s8 id; s8 pad[0x15]; } Ent;
#endif
typedef struct { s16 unk0; char name[0x36]; } Name;
#ifdef TARGET_PC
/* PC: port_decls.h's CreatePage (the page to go back to, at +4, is an address). */
typedef CreatePage Page;
#else
typedef struct { s32 unk0; s32 unk4; } Page;
#endif
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s8 pad0[0xE];   /* N64 +0x000 */
    u16 trig;       /* N64 +0x00E */
    s8 pad10[0x8];  /* N64 +0x010 */
    Page *page;     /* N64 +0x018 */
    s8 pad1C[0x80]; /* N64 +0x01C */
    s32 unk5C;      /* N64 +0x05C */
} Work;
_Static_assert(offsetof(Work, page) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Work, unk5C) == OVL5_SCENE_PC_OFFSET(0x5C),
               "Work follows Ovl5Scene");
#else
typedef struct {
    s8 pad0[0xE];
    u16 trig;
    s8 pad10[8];
    Page *page;
    s8 pad1C[0x40];
    s32 unk5C;
} Work;
#endif

void func_80108548_ovl5(s16, u32);
void func_80113B2C_ovl5(char *, char *, s32, s32, s32);
#ifdef TARGET_PC
/* PC: D_800A99B4 is the count (+0x24) of D_800A9990's row 0 (port_decls.h's Stable), and the N64 code reaches the
 * rows' names (+0x26) through it; the PC reaches them through the rows. */
extern Stable D_800A9990[12];
#else
extern Name D_800A99B4[];
#endif
extern s32 D_80150500;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150508 (D_80150508_ovl5) */
extern Ent D_80150508[];
#endif
extern s32 D_80150620;
extern s32 D_80150640;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150644 and D_80150648 (CreatePage *) */
extern s32 *D_80150644;
extern s32 D_80150648;
#endif

s32 func_801213A0_ovl5(Work *arg0) {
    if (D_80150620 == 1) {
#ifdef TARGET_PC
        /* PC: the row's name, as above; the page that the next screen starts with lies in this screen's record at
         * +0x5C (its PC layout is the next wave's). */
        func_80113B2C_ovl5("Stable Name", D_800A9990[D_80150508[D_80150500].id].name, 1, 0xE, 0xA);
        D_80150644 = (CreatePage *)&arg0->unk5C;
#else
        func_80113B2C_ovl5("Stable Name", D_800A99B4[D_80150508[D_80150500].id].name, 1, 0xE, 0xA);
        D_80150644 = &arg0->unk5C;
#endif
        D_80150648 = 0;
        D_80150640 = 3;
        return 0;
    }
    if (arg0->trig & 0x8000) {
        func_80108548_ovl5(0x402, 0x80);
        D_80150620 = 1;
        return 0;
    }
    if (arg0->trig & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        D_80150644 = 0;
        D_80150640 = 3;
        D_80150648 = arg0->page->unk4;
        return 0;
    }
    return 1;
}
