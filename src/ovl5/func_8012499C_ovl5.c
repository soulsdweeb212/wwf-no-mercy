#include "common.h"

typedef struct {
    u8 pad0[0x268];
    u8 name[0x15];       /* 268 */
    u8 name2[0xB];       /* 27D */
    u8 text[0x28];       /* 288 */
    u16 unk2B0;
    u8 unk2B2;
    u8 unk2B3;
    u8 unk2B4;
    u8 pad2B5[0x207];
    u8 *unk4BC;
    s32 *unk4C0;
    u8 pad4C4[0xBC];
    u8 unk580[0x6D8];
    s16 unkC58;
} Scene;

typedef struct {
    s32 v[4];
} S80003BD0;

void bcopy(void *, void *, s32);
s32 func_8003D7C0(u8 *);
void func_8001A4A4(s32, s32, u8 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 (it returns the descriptor) and func_80005EFC */
void func_80003C94(S80003BD0 *, s32, void *);
void func_80005EFC(u8 *, u8 *, u8 *, s16 *);
#endif
void func_8012422C_ovl5(Scene *);
void func_801244B0_ovl5(Scene *);

void func_8012499C_ovl5(Scene *arg0) {
    u8 sp10[0xB8];
    u8 spC8[0x20];
#ifndef TARGET_PC /* on PC, func_80003C94 returns the descriptors, which this function does not use */
    S80003BD0 spE8;
    S80003BD0 spF8;
#endif

    bcopy("\?\?\?\?\?\?", arg0->name, func_8003D7C0("\?\?\?\?\?\?") + 1);
    bcopy("\?\?\?\?\?\?", arg0->name2, func_8003D7C0("\?\?\?\?\?\?") + 1);
    bcopy("", arg0->text, func_8003D7C0("") + 1);
    arg0->unk2B2 = 0xF;
    arg0->unk2B0 = 0x8C;
    arg0->unk2B3 = 0x33;
    arg0->unk2B4 = 0;
    *arg0->unk4C0 = -0xF;
    func_8001A4A4(-1, 0, arg0->unk4BC + 0x2AF, 1);
#ifdef TARGET_PC
    /* PC: func_80003C94 returns the descriptor instead of writing it through a first argument. */
    func_80003C94(0x28C, sp10);
    func_80003C94(0x28B, spC8);
#else
    func_80003C94(&spE8, 0x28C, sp10);
    func_80003C94(&spF8, 0x28B, spC8);
#endif
    func_80005EFC(sp10, arg0->unk580, spC8, &arg0->unkC58);
    func_8012422C_ovl5(arg0);
    func_801244B0_ovl5(arg0);
}
