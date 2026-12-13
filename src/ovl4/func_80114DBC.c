#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    char pad8[8];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    char pad1C[0x14];
    s32 unk30;
    s32 unk34;
    char pad38[0x20];
    s32 unk58;
    char pad5C[0x10];
    s32 unk6C;
    char pad70[0x10];
    u16 unk80;
    char pad82[6];
    u16 unk88;
    u16 unk8A;
    u16 unk8C;
    u16 unk8E;
    char pad90[4];
    u16 unk94;
    char pad96[8];
    s16 unk9E;
    s16 unkA0;
    char padA2[8];
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    char padB0[4];
    s16 unkB4;
    s16 unkB6;
    char padB8[2];
    s16 unkBA;
    s16 unkBC;
    s16 unkBE;
    char padC0[0xA];
    s16 unkCA;
    char padCC[0xA];
    s16 unkD6;
    char padD8[4];
    s16 unkDC;
    s16 unkDE;
    char padE0[3];
    u8 unkE3;
    u8 unkE4;
    u8 unkE5;
    char padE6;
    u8 unkE7;
    char padE8;
    u8 unkE9;
    char padEA[2];
    u8 unkEC;
    char padED;
    u8 unkEE;
    u8 unkEF;
    u8 unkF0;
    char padF1;
    u8 unkF2;
    u8 unkF3;
    char padF4[0xC];
    f32 unk100;
    char pad104[0x2C4 - 0x104];
    f32 unk2C4[5];
    char pad2D8[0x358 - 0x2D8];
} Man;
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
} Setup;
typedef struct {
    char pad0[0xF8];
    Setup unkF8[4];
} Match;
extern Match D_80097EC0;
extern Man D_80159990[];

void func_800EC940(s32);
void func_800F01E0(s32);
void func_80111EC0(Man *);
void func_8011CCF0(Man *, s32);
void func_8011CF14(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D100 */
s32 func_8011D100(Man *, s32);
#endif

void func_80114DBC(s32 id, s32 arg1, s32 keep) {
    Man *man = &D_80159990[id];

    man->unkAE = 0x32;
    man->unk9E = id;
    man->unkA0 = arg1;
    man->unkE3 = 0;
    man->unkE4 = 0;
    man->unkE5 = 0;
    man->unkCA = 0;
    man->unkB4 = 0;
    man->unkB6 = 0;
    man->unkBC = -1;
    man->unk0 = 0;
    man->unk4 = 0;
    man->unk30 = -1;
    man->unk34 = -1;
    man->unk10 = -1;
    man->unk6C = 0;
    man->unkDC = 0;
    man->unkBA = 0;
    man->unk58 = 0;
    man->unkBE = 0;
    man->unkD6 = -1;
    man->unkEC = 0;
    man->unkEE = 0;
    man->unkEF = 0;
    man->unkF0 = 0;
    man->unk94 = 0;
    man->unk80 = 0;
    man->unk88 = 0;
    man->unkF2 = 0;
    man->unkF3 = 0;
    man->unk8A = 0;
    man->unk8C = 0;
    man->unk8E = 0;
    man->unk100 = 90.0f;
    if (keep == 0) {
        man->unk14 = 0;
        man->unk18 = 0;
        man->unkAC = D_80097EC0.unkF8[id].unk0;
        man->unkAA = D_80097EC0.unkF8[id].unk0;
        man->unk2C4[0] = D_80097EC0.unkF8[id].unk1;
        man->unk2C4[1] = D_80097EC0.unkF8[id].unk4;
        man->unk2C4[2] = D_80097EC0.unkF8[id].unk2;
        man->unk2C4[3] = D_80097EC0.unkF8[id].unk3;
        man->unk2C4[4] = D_80097EC0.unkF8[id].unk5;
        man->unkE7 = D_80097EC0.unkF8[id].unk7;
        if (man->unkE7 >= 4) {
            man->unkE7 = 0;
        }
    } else {
        man->unkAC = 0xFF;
        man->unkAA = 0xFF;
        man->unkE7 = 0;
        man->unk2C4[0] = 50.0f;
        man->unk2C4[1] = 50.0f;
        man->unk2C4[2] = 50.0f;
        man->unk2C4[3] = 50.0f;
        man->unk2C4[4] = 50.0f;
        man->unkE9 &= 0x38;
    }
    man->unkDE = man->unkAA;
    func_800F01E0(id);
    func_800EC940(id);
    func_80111EC0(man);
    func_8011CF14(man, 0);
    func_8011D100(man, 0);
    func_8011CCF0(man, 0);
}
