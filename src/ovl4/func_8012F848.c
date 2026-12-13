#include "common.h"

typedef struct Anim {
    char pad0[4];
    u8 unk4;        /* number of frames */
    char pad5[3];
    u8 unk8;
    u8 unk9;
    char padA[6];
    u8 unk10;
    char pad11[2];
    u8 unk13;
    u8 unk14;
    char pad15[5];
    u8 unk1A;
} Anim;
typedef struct Man {
    char pad0[0x9E];
    s16 unk9E;
    char padA0[2];
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    char padA8[0x240];
    Anim unk2E8;
} Man;

extern s16 D_801593A0[];
extern s32 D_801593D8[];
void func_80011BD8(Anim *, s16);

#ifdef TARGET_PC
void func_8012F848(void *arg0, s32 anim, s32 blend) {
    Man *man = arg0; /* PC: port_decls.h declares the record void *, as each caller has a type of its own for it */

#else
void func_8012F848(Man *man, s32 anim, s32 blend) {
#endif
    D_801593A0[man->unk9E] = man->unkA6;
    man->unkA6 = anim;
    if (man->unkA6 != D_801593A0[man->unk9E]) {
        D_801593A0[man->unk9E] = man->unkA6;
        func_80011BD8(&man->unk2E8, man->unkA6);
        if (man->unk2E8.unk8 == 0) {
            man->unk2E8.unk8 = 1;
        }
        if (man->unk2E8.unk8 == 0xFF) {
            man->unk2E8.unk8 = man->unk2E8.unk4;
        }
        if (man->unk2E8.unk9 == 0) {
            man->unk2E8.unk9 = 1;
        }
        if (man->unk2E8.unk9 == 0xFF) {
            man->unk2E8.unk9 = man->unk2E8.unk4;
        }
        if (man->unk2E8.unk13 == 0xFF) {
            man->unk2E8.unk13 = man->unk2E8.unk4;
        }
        if (man->unk2E8.unk10 == 0) {
            man->unk2E8.unk10 = 1;
        }
        if (man->unk2E8.unk14 == 0) {
            man->unk2E8.unk14 = 1;
        }
        if (man->unk2E8.unk1A == 0) {
            man->unk2E8.unk1A = man->unk2E8.unk4;
        }
        man->unkA4 = 0;
        man->unkA2 = man->unk2E8.unk4;
        D_801593D8[man->unk9E] = blend;
    }
}
