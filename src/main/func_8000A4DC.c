#include "common.h"

#ifdef TARGET_PC
/* PC: a and b are addresses; the layout is TextSlot's (port_decls.h). */
typedef struct A { uptr a; u8 *b; u8 pad[0x18]; } A;
_Static_assert(sizeof(A) == sizeof(TextSlot) && offsetof(A, b) == offsetof(TextSlot, image), "A's layout");
#else
typedef struct A { s32 a; s32 b; u8 pad[0x14]; } A;
#endif
typedef struct B { u8 pad[0x50]; s32 a; s32 b; } B;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 and func_80003C94 */
extern s32 func_80003C94();
extern void *func_800007D4();
#endif
extern u8 D_80063560[], D_80064260[], D_80065060[], D_80065E60[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091C84 */
extern A *D_80091C84;
#endif
extern B *D_8009EDD8;
extern s32 D_8009EDD0;

void func_8000A4DC(s32 arg0) {
#ifndef TARGET_PC /* the PC ignores func_80003C94's results */
    s32 sp10[4];
    s32 sp20[4];
    s32 sp30[4];
    s32 sp40[4];
    s32 sp50[4];
#endif
    s32 i;
    A *p;
    B *q;

    if (arg0 != 0) {
#ifdef TARGET_PC
        /* PC: func_80003C94 returns its descriptor, which the N64 callers give a buffer for in a0. The table's 128
         * entries are larger than on the N64. */
        func_80003C94(0x4993, D_80063560);
        func_80003C94(0x4478, D_80064260);
        func_80003C94(0x4479, D_80065060);
        func_80003C94(0x4477, D_80065E60);
        D_80091C84 = func_800007D4(0x80 * sizeof(TextSlot));
        i = 0;
        p = (A *)D_80091C84;
#else
        func_80003C94(sp20, 0x4993, D_80063560);
        func_80003C94(sp30, 0x4478, D_80064260);
        func_80003C94(sp40, 0x4479, D_80065060);
        func_80003C94(sp50, 0x4477, D_80065E60);
        D_80091C84 = func_800007D4(0xE00);
        i = 0;
        p = D_80091C84;
#endif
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
#ifdef TARGET_PC
        func_80003C94(0x4477, D_80065E60);
    }
#else
        func_80003C94(sp20, 0x4477, D_80065E60);
    }
#endif
}
