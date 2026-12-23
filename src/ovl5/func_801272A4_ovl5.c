#include "common.h"

typedef struct {
    u8 id;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 name[0x44];
} MoveRec; /* 0x50 bytes */

void bcopy(void *, void *, s32);
s32 func_8003D7C0(u8 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801084CC_ovl5 (group A's section): an Ovl5Resource * */
u8 *func_801084CC_ovl5(s16);
#endif

void func_801272A4_ovl5(MoveRec *arg0, s32 arg1, s16 *arg2) {
    s32 i;
    u8 *p;
    s32 n;
    s32 hi;
    s32 lo;

    for (i = 0; i < 5; i++) {
        if (arg2[i] >= 0) {
#ifdef TARGET_PC
            /* PC: the resource's bytes follow its 8-byte header (Ovl5Resource's data). */
            p = func_801084CC_ovl5(arg2[i] + 0x4B79)->data;
#else
            p = func_801084CC_ovl5(arg2[i] + 0x4B79) + 8;
#endif
            n = *p++;
            if (arg1 < n) {
                while (--arg1 != -1) {
                    p += 0xB;
                    while (*p != 0) {
                        p++;
                    }
                    p++;
                }
                arg0->id = *p++;
                hi = *p++;
                lo = *p++;
                arg0->unk2 = (hi << 8) | lo;
                hi = *p++;
                lo = *p++;
                arg0->unk4 = (hi << 8) | lo;
                hi = *p++;
                lo = *p++;
                arg0->unk6 = (hi << 8) | lo;
                hi = *p++;
                lo = *p++;
                arg0->unk8 = (hi << 8) | lo;
                hi = *p++;
                lo = *p++;
                arg0->unkA = (hi << 8) | lo;
                if (arg0->unkA == -1) {
                    arg0->unkA = 0;
                }
                bcopy(p, arg0->name, func_8003D7C0(p) + 1);
                return;
            }
            arg1 -= n;
        }
    }
}
