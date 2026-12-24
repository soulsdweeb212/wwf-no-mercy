#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x801506A0 for a variable of its own; overlay 5's is D_801506A0_ovl5. */
#define D_801506A0 D_801506A0_ovl5
#endif

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Entry;
#else
typedef struct Entry {
    s32 unk0;
    struct Entry *unk4;
    s32 unk8[3];
} Entry; /* 0x14 bytes */
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    u8 pad0[0xE];     /* N64 +0x000 */
    u16 unkE;         /* N64 +0x00E */
    u8 pad10[0x6];    /* N64 +0x010 */
    u16 unk16;        /* N64 +0x016 */
    Entry *unk18;     /* N64 +0x018 */
    Entry *unk1C;     /* N64 +0x01C */
    Entry unk20[28];  /* N64 +0x020 */
    u8 pad250[0xA6];  /* N64 +0x250 */
    s16 unk2F6[0x8C]; /* N64 +0x2F6 */
    s8 unk40E[20];    /* N64 +0x40E */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk1C) == OVL5_SCENE_PC_OFFSET(0x1C) &&
                   offsetof(Scene, unk20) == OVL5_SCENE_PC_OFFSET(0x20) &&
                   offsetof(Scene, unk2F6) == OVL5_SCENE_PC_OFFSET(0x2F6) &&
                   offsetof(Scene, unk40E) == OVL5_SCENE_PC_OFFSET(0x40E),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    u8 pad0[0xE];
    u16 unkE;
    u8 pad10[6];
    u16 unk16;
    Entry *unk18;
    Entry *unk1C;
    Entry unk20[28];
    u8 pad250[0xA6];
    s16 unk2F6[0x8C];
    s8 unk40E[20];
} Scene;
#endif

typedef struct {
    u8 flags;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 name[0x44];
} MoveRec; /* 0x50 bytes */

extern s32 D_8016DA28;
extern s32 D_80150664;
extern s32 D_80150668;
extern s32 D_801479DC;
extern s32 D_801506AC;
extern s16 D_801506A0[5];
extern u8 D_801479D8;
extern u8 D_8016D9D8;
extern char D_8014CD74[]; /* "%d" */

void func_800030F4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80108548_ovl5 (group A's section) */
void func_80108548_ovl5(s32, s32);
#endif
s32 func_801458A0_ovl5(s32);
s32 func_80126FFC_ovl5(s32, s32, s32);
u8 func_80127048_ovl5(s32, s32, s32);
void func_801270BC_ovl5(s16 *, s32, s32, s32);
void func_801272A4_ovl5(MoveRec *, s32, s16 *);
void func_8012743C_ovl5(MoveRec *, s32, u8);
void func_8012878C_ovl5(Scene *, s32, MoveRec *);
void func_80127AD0_ovl5(s32, u8);
void func_8012ADBC_ovl5(Scene *);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
#ifdef TARGET_PC
/* PC: func_80036AD0 (sprintf) takes variable arguments, which a call reaches only through its prototype. */
s32 func_80036AD0(char *buf, char *fmt, ...);
#endif

void func_801268F0_ovl5(Scene *arg0) {
    MoveRec rec;
    char buf[0x20];
    s32 i;
    s32 n;
    s32 index;
    u8 found;

    func_8012ADBC_ovl5(arg0);
    if (arg0->unk16 & 0x800) {
        func_800030F4();
        func_801458A0_ovl5(0);
    } else if (arg0->unk16 & 0x400) {
        func_800030F4();
        func_801458A0_ovl5(1);
    } else if (arg0->unk16 & 8) {
        func_801458A0_ovl5(2);
    } else if (arg0->unk16 & 4) {
        func_801458A0_ovl5(3);
    }
    index = func_80126FFC_ovl5(D_8016DA28, D_80150664, func_801458A0_ovl5(6));
    found = 0;
    for (i = 0; i < 20; i++) {
        if (arg0->unk40E[i] == index) {
            found = 1;
            break;
        }
    }
    if (index != D_801479DC) {
        D_801479DC = index;
        func_801270BC_ovl5(D_801506A0, D_8016DA28, D_80150664, func_801458A0_ovl5(6));
        func_801272A4_ovl5(&rec, arg0->unk2F6[index], D_801506A0);
        if (arg0->unk16 & 0xC00) {
            func_800030F4();
        }
        func_8012743C_ovl5(&rec, 3, found);
        D_80150668 = func_801458A0_ovl5(6);
        func_8012878C_ovl5(arg0, func_80126FFC_ovl5(D_8016DA28, D_80150664, D_80150668), &rec);
    }
    if (func_80127048_ovl5(D_8016DA28, D_80150664, func_801458A0_ovl5(6))) {
        if ((arg0->unkE & 2) && func_801458A0_ovl5(9) == 0) {
            if (found) {
                for (i = 0; i < 20; i++) {
                    if (arg0->unk40E[i] == index) {
                        arg0->unk40E[i] = -1;
                        func_80108548_ovl5(0x402, 0x80);
                        break;
                    }
                }
            } else {
                for (i = 0; i < 20; i++) {
                    if (arg0->unk40E[i] == -1) {
                        arg0->unk40E[i] = index;
                        func_80108548_ovl5(0x402, 0x80);
                        break;
                    }
                }
                if (i == 20) {
                    found ^= 1;
                }
            }
            n = 20;
            for (i = 0; i < 20; i++) {
                if (arg0->unk40E[i] >= 0) {
                    n--;
                }
            }
            func_80036AD0(buf, D_8014CD74, n);
            func_8013AB54_ovl5(1, 0xC, 0x120, 0xDA, 8, 0x10, buf, 5, -1, -1);
            func_8012743C_ovl5(NULL, 3, found ^ 1);
            func_801458A0_ovl5(7);
        }
        func_801409D4_ovl5(0, 0x31, 0, 0x8005, 0, 0);
        func_801409D4_ovl5(1, 0xB, 0, 0x8005, 0, 0);
        func_801409D4_ovl5(1, 0xC, 0, 0x8005, 0, 0);
    } else {
        func_801409D4_ovl5(0, 0x31, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, 0xB, 0, 0x80, 0, 0);
        func_801409D4_ovl5(1, 0xC, 0, 0x80, 0, 0);
    }
    if ((arg0->unkE & 0x8000) && D_8016D9D8 == 0) {
        func_80108548_ovl5(0x402, 0x80);
        D_801479DC = -1;
        D_80150668 = func_801458A0_ovl5(6);
        if ((arg0->unk18 = &arg0->unk20[21]) != NULL) {
            arg0->unk18->unk4 = arg0->unk1C;
        }
        D_801479D8 = 0;
        D_801506AC = func_801458A0_ovl5(6);
    } else if (arg0->unkE & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        D_801479DC = -1;
        func_80127AD0_ovl5(3, 1);
        func_801409D4_ovl5(1, 0, 0xF, 5, 0, 3);
        D_801479D8 = 1;
        D_801506AC = 0;
        arg0->unk18 = arg0->unk18->unk4;
    }
}
