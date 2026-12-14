#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    char pad0[8];
    s32 unk8;
    char padC[8];
    s32 unk14;
    char pad18[0x18];
    s32 unk30[2];
    char pad38[0x50];
    u16 unk88;
    u16 unk8A;
    char pad8C[0x5D];
    u8 unkE9;
    char padEA[0x2A];
    Vec3 unk114[2];
    char pad12C[0x22C];
} Man;                                  /* 0x358 */
extern Man D_80159990[];
extern u8 D_8009ED20[];
extern s32 D_801591F8;
extern u8 D_8016B598;
extern s16 D_8016B5A0[4][16];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 */
void func_800EBA84(Man *, s32, s32, s32);
#endif
void func_80118368(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(Vec3 *, Vec3 *);
#endif
void func_8012FA78(void);
void func_8012FEDC(void);
void func_8013092C(void);
void func_80140A84(void);
void func_80142620(void);
void func_801442F8(void);

void func_80117F28(s32 mode) {
    s32 i;
    s32 j;
    s32 id;

    switch (mode) {
    case 0:
        D_801591F8 = 0;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 16; j++) {
                D_8016B5A0[i][j] = 0;
            }
        }
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            D_80159990[i].unk88 &= ~0x12;
        }
        func_8012FEDC();
        i = D_801591F8;
        do {
            if (D_80159990[i].unk88 & 4) {
                if (!(D_80159990[i].unk88 & 2)) {
                    func_80118368(i);
                    for (j = 0; j < 2; j++) {
                        id = D_80159990[i].unk30[j];
#ifdef TARGET_PC
                        /* PC: id can be -1. The N64 then reads memory before the first record and does nothing with
                         * it. On the PC another variable or none is there, so the PC looks at id first. */
                        if (id != -1 && !(D_80159990[id].unk88 & 2)) {
                            func_80118368(id);
                        }
#else
                        if (!(D_80159990[id].unk88 & 2)) {
                            if (id != -1) {
                                func_80118368(id);
                            }
                        }
#endif
                    }
                }
            }
            i = (i + 1) & 3;
        } while (i != D_801591F8);
        i = D_801591F8;
        do {
            if (!(D_80159990[i].unk88 & 2)) {
                func_80118368(i);
            }
            i = (i + 1) & 3;
        } while (i != D_801591F8);
        i = D_801591F8;
        do {
            if (D_80159990[i].unk88 & 1) {
                func_80118368(i);
            }
            i = (i + 1) & 3;
        } while (i != D_801591F8);
        if (D_8016B598 & 8) {
            func_80140A84();
        }
        i = D_801591F8;
        do {
            if (D_80159990[i].unk88 & 1) {
                func_80118368(i);
            }
            i = (i + 1) & 3;
        } while (i != D_801591F8);
        D_801591F8 = (D_801591F8 + 1) & 3;
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unk8A & 0x200) {
                func_800EBA84(&D_80159990[i], func_8012EA9C(&D_80159990[i].unk114[1], &D_80159990[D_80159990[i].unk8].unk114[1]), 0x155, 0);
            }
        }
        func_80142620();
        func_801442F8();
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unkE9 & 8) {
                D_8009ED20[i] = 0;
            } else {
                D_8009ED20[i] = 1;
            }
        }
        func_8012FA78();
        func_8013092C();
        for (i = 0; i < 4; i++) {
            if (D_80159990[i].unk14 != 0x30 && D_80159990[i].unk14 != 1 && (D_80159990[i].unk14 != D_8016B5A0[i][0] || (D_80159990[i].unk88 & 0x10))) {
                for (j = 15; j > 0; j--) {
                    D_8016B5A0[i][j] = D_8016B5A0[i][j - 1];
                }
                D_8016B5A0[i][0] = D_80159990[i].unk14;
            }
        }
        break;
    }
}
