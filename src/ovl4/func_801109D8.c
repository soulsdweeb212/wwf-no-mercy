#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
s32 func_800EB6D4(void *, s32);
#endif
s32 func_800EB970(void *, void *, f32, s32 *, s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);

s32 func_801109D8(void *arg0) {
    s32 sp18;
    void *a;
    if (!(F(arg0, u16, 0x20) & 0x4000)) return 0;
    a = SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x30));
    if (!(F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), u16, 0x82) & F(a, u16, 0x82) & 0x3C5)) return 0;
    if (!(F(a, u16, 0x80) & 8)) return 0;
#ifdef TARGET_PC /* on PC, the fields hold 4-byte handles */
    if (!func_800EB970(SLOT_PTR(void, F(arg0, u32, 0x2C)), a, 130.0f, &sp18, 0)) return 0;
#else
    if (!func_800EB970(F(arg0, void *, 0x2C), F(arg0, void *, 0x30), 130.0f, &sp18, 0)) return 0;
#endif
    sp18 = func_8012E0DC(func_8012E294(sp18, F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s32, 0x10C)));
    if (sp18 >= 0x200) return 0;
    func_800EB6D4(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), 0x62);
    return 1;
}
