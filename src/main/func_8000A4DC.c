#include "common.h"

typedef struct A { s32 a; s32 b; u8 pad[0x14]; } A;
typedef struct B { u8 pad[0x50]; s32 a; s32 b; } B;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 and func_80003C94 */
extern s32 func_80003C94();
extern void *func_800007D4();
#endif
extern u8 D_80063560[], D_80064260[], D_80065060[], D_80065E60[];
extern A *D_80091C84;
extern B *D_8009EDD8;
extern s32 D_8009EDD0;

void func_8000A4DC(s32 arg0) {
    s32 sp10[4];
    s32 sp20[4];
    s32 sp30[4];
    s32 sp40[4];
    s32 sp50[4];
    s32 i;
    A *p;
    B *q;

    if (arg0 != 0) {
        func_80003C94(sp20, 0x4993, D_80063560);
        func_80003C94(sp30, 0x4478, D_80064260);
        func_80003C94(sp40, 0x4479, D_80065060);
        func_80003C94(sp50, 0x4477, D_80065E60);
        D_80091C84 = func_800007D4(0xE00);
        i = 0;
        p = D_80091C84;
        do {
            p->a = 0;
            p->b = 0;
            p++;
            i++;
        } while (i < 0x80);
        D_8009EDD8 = func_800007D4(0xDC0);
        for (i = 0; i < 0x28; i++) {
            D_8009EDD8[i].a = 0;
            D_8009EDD8[i].b = 0;
        }
        D_8009EDD0 = 0;
    } else {
        func_80003C94(sp20, 0x4477, D_80065E60);
    }
}
