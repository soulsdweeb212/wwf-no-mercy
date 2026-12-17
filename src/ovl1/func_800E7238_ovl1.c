#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} S80003BD0;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    s32 unk4;
} Unk800F880C;

typedef struct {
    u8 pad0[6];
    u8 unk6;
    u8 pad7[2];
    u8 unk9;
    u8 unkA;
    u8 padB[0x15];
    s32 unk20;
} Rec24;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4, func_8000093C, func_80003BD0 and func_80003C94 */
void *func_800007D4(s32);
void func_8000093C(void *);
void func_80003BD0(S80003BD0 *, s32);
void func_80003C94(S80003BD0 *, s32, void *);
#endif
extern void *D_800F8804;
extern void *D_800F8808;
extern Unk800F880C *D_800F880C;
extern void *D_80104D28;
extern void *D_80105818;
extern void *D_80105B64;
extern void *D_8010642C;
extern void *D_8010644C;
extern void *D_80106494;
extern void *D_801064A8;
extern void *D_80106520;
extern void *D_8010665C;
extern void *D_80106678;

/* func_800E7238_ovl1 - name: allocMenuTables()
 *
 * Allocates overlay 1's work tables and loads three resources: 0x68 into D_800F8808, 0x69 into D_800F8804, and
 * 0x1EF, whose 0x858 rows of 0x24 bytes it reduces to 8-byte rows in D_800F880C (bytes +6, +9, +0xA and the word at
 * +0x20 of each), then frees. Also allocates D_801064A8, D_8010644C, D_80105B64, D_8010642C, D_80106678,
 * D_80104D28, D_80106520, D_8010665C, D_80105818 and D_80106494.
 */
void func_800E7238_ovl1(void) {
    S80003BD0 sp10;
#ifndef TARGET_PC /* on PC, func_80003C94 returns the descriptor that the N64 callers give it these for */
    S80003BD0 sp20;
    S80003BD0 sp30;
    S80003BD0 sp40;
#endif
    Rec24 *buf;
    s32 i;

    func_80003BD0(&sp10, 0x68);
    D_800F8808 = func_800007D4(sp10.c);
#ifdef TARGET_PC
    /* PC: func_80003C94 returns the resource's descriptor (port_decls.h), which the N64 writes to sp20; it is not
     * used. */
    func_80003C94(0x68, D_800F8808);
#else
    func_80003C94(&sp20, 0x68, D_800F8808);
#endif
    func_80003BD0(&sp10, 0x69);
    D_800F8804 = func_800007D4(sp10.c);
#ifdef TARGET_PC
    /* PC: as above, the descriptor is returned. */
    func_80003C94(0x69, D_800F8804);
#else
    func_80003C94(&sp30, 0x69, D_800F8804);
#endif
    D_800F880C = func_800007D4(0x42C0);
    D_801064A8 = func_800007D4(0x160);
    D_8010644C = func_800007D4(0x2C0);
    D_80105B64 = func_800007D4(0x100);
    D_8010642C = func_800007D4(0x42C0);
    D_80106678 = func_800007D4(0x42C0);
    func_80003BD0(&sp10, 0x1EF);
    buf = func_800007D4(sp10.c);
#ifdef TARGET_PC
    /* PC: as above. */
    func_80003C94(0x1EF, buf);
#else
    func_80003C94(&sp40, 0x1EF, buf);
#endif
    for (i = 0; i < 0x858; i++) {
        D_800F880C[i].unk0 = buf[i].unk6;
        D_800F880C[i].unk1 = buf[i].unk9;
        D_800F880C[i].unk2 = buf[i].unkA;
        D_800F880C[i].unk4 = buf[i].unk20;
    }
    func_8000093C(buf);
    D_80104D28 = func_800007D4(0x6D8);
    D_80106520 = func_800007D4(0x6E);
    D_8010665C = func_800007D4(0x160);
    D_80105818 = func_800007D4(0x248);
    D_80106494 = func_800007D4(0x2C0);
}
