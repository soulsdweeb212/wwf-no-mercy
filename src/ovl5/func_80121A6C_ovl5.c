#include "common.h"

typedef struct {
    u8 pad0[0x46C];
    u8 name[0x15];       /* 46C */
    u8 name2[0x33];      /* 481 */
    u16 unk4B4;
    u8 unk4B6;
} Scene;

void bcopy(void *, void *, s32);
s32 func_8003D7C0(u8 *);
u8 *func_8000B530(s32, s32);
#ifdef TARGET_PC
/* PC: the N64 C calls func_80036AD0 (the game's sprintf) without a declaration; its definition takes char * for the
 * buffer, whose characters' sign does not matter to it. */
s32 func_80036AD0(u8 *buf, char *fmt, ...);
#endif

void func_80121A6C_ovl5(Scene *arg0, s32 arg1, s32 arg2) {
    u8 *name;

    if (arg1 == -1) {
        bcopy("Empty", arg0->name, func_8003D7C0("Empty") + 1);
        bcopy(arg0->name, arg0->name2, func_8003D7C0(arg0->name) + 1);
        arg0->unk4B6 = 0xFF;
        arg0->unk4B4 = 0xFFFF;
    } else if (arg1 & 0x8000) {
        func_80036AD0(arg0->name, "Data %d", (arg1 & 0x7FFF) - 0xA00);
        bcopy(arg0->name, arg0->name2, func_8003D7C0(arg0->name) + 1);
        arg0->unk4B6 = 0xF;
        arg0->unk4B4 = 0x8C;
    } else {
        bcopy(func_8000B530(arg1, arg2), arg0->name, 0x4E);
    }
}
