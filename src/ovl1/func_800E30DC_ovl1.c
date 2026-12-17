#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Pair;

typedef struct {
    Pair unk0[9];
    u16 unk24;
    u8 unk26[0x12];
} Dst;

typedef struct {
    u8 unk0[0xE];
    u8 unkE[9];
} Src;

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008468 and func_8000AE38 */
void func_80008468(void *, void *, s32);
s16 func_8000AE38(s16);
#endif
extern Dst D_800A9990[];
extern u8 *D_800F6134;

void func_800E30DC_ovl1(void) {
    Dst *dst = D_800A9990;
    Src *src = (Src *) (D_800F6134 + 0x6C48);
    s32 i;
    s32 j;

    bzero(dst, 0x2A0);
    for (i = 0; i < 12;) {
        func_80008468(dst->unk26, src, 0x10);
        dst->unk24 = 0;
        for (j = 0; j < 9; j++) {
            u8 v = src->unkE[j];

            if (v != 0) {
                dst->unk0[j].unk2 = v;
                dst->unk0[j].unk0 = func_8000AE38(v);
                dst->unk24++;
            } else {
                dst->unk0[j].unk2 = 0;
                dst->unk0[j].unk0 = 0;
            }
        }
        i++;
        src++;
        dst++;
    }
}
