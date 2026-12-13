#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct Tri {
    char pad0[0x30];
} Tri;
typedef struct Man {
    char pad0[0x8E];
    u16 unk8E;
    char pad90[0x10];
    s16 unkA0;
    char padA2[0x2];
    s16 unkA4;
    char padA6[0x114 - 0xA6];
    Vec3 unk114[28];
    char pad264[0x2F2 - 0x264];
    u8 unk2F2;
    char pad2F3[0x358 - 0x2F3];
} Man;                                  /* 0x358 */
typedef struct Item {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    char padC[0x14];
    u16 unk20;
    char pad22[0xB4 - 0x22];
} Item;                                 /* 0xB4 */
extern Man D_80159990[];
extern Item D_8016AE10[];
extern s8 D_8014E0CC[];
extern u8 D_8014E0B0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F050 */
s32 func_8012F050(Vec3 *, Vec3 *, Tri *, Vec3 *, f32 *, s32);
#endif
void func_80143B94(s32, Tri *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801445F8 */
s32 func_801445F8(s32, s32, s32);
#endif

void func_801442F8(void) {
    Tri tri[2];
    Vec3 top;
    Vec3 bottom;
    s32 i;
    s32 j;
    s32 k;
    s32 best;
    s32 item;
    s32 mask;

    for (i = 0; i < 4; i++) {
        if (D_80159990[i].unkA0 != -1 && D_80159990[i].unk2F2 != 0 && D_80159990[i].unkA4 == D_80159990[i].unk2F2) {
            best = 0;
            for (j = 0; j < 7; j++) {
                if (D_8016AE10[j].unk4 != -1 && D_8016AE10[j].unk8 == -1 && (D_8016AE10[j].unk20 & 4)
                    && !(D_8016AE10[j].unk20 & 0x4000)) {
                    func_80143B94(j, tri);
                    for (k = 0; D_8014E0CC[k] != -1; k++) {
                        bottom = D_80159990[i].unk114[D_8014E0CC[k]];
                        top = bottom;
                        top.y += 90.0;
                        bottom.y -= 45.0;
                        if (func_8012F050(&top, &bottom, tri, NULL, NULL, 0) || func_8012F050(&bottom, &top, tri, NULL, NULL, 0)) {
                            break;
                        }
                    }
                    if (D_8014E0CC[k] != -1) {
                        if (best < D_8014E0B0[D_8016AE10[j].unk4]) {
                            best = D_8014E0B0[D_8016AE10[j].unk4];
                            item = j;
                        }
                    }
                }
            }
            if (best != 0) {
                switch (func_801445F8(i, item, 4)) {
                case 0x28:
                    mask = 8;
                    break;
                case 0x2F:
                    mask = 4;
                    break;
                case 0:
                    mask = 0x10;
                    break;
                case 0x37:
                    mask = 0x20;
                    break;
                default:
                    mask = 2;
                    break;
                }
                D_80159990[i].unk8E |= mask;
            }
        }
    }
}
