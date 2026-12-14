#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698, func_8012F848 and func_80130878 */
extern s32 func_800EC698(void *, s32, s32);
extern s32 func_80130878(void *, s32);
extern s32 func_8012F848(void *, s32, s32);
#endif
extern s32 func_8012F660(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4, func_8012CA7C and func_80134420 */
extern s32 func_800EE1E4(void *);
extern s32 func_8012CA7C(void *, void *, s32, s32);
extern s32 func_80134420(void *, void *, s32);
#endif
extern s32 func_801356A4(void *, s32);

void func_800E93D8(void *arg0) {
    switch (F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s32, 0x18)) {
    case 0:
#ifdef TARGET_PC
        /* PC: the same text on more lines, because the macros of port.h make it long. */
        func_800EC698(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), F(arg0, s32, 0),
                      F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s16, 0x308) + 1);
#else
        func_800EC698(F(arg0, void *, 0x2C), F(arg0, s32, 0), F(F(arg0, void *, 0x2C), s16, 0x308) + 1);
#endif
        func_8012F848(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), func_80130878(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), 0), 3);
        F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s32, 0x18) = F(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), s32, 0x18) + 1;
        break;
    case 1:
        func_800EE1E4(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)));
        func_8012F660(arg0, 0x2480);
        break;
    }
    func_8012CA7C(SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x2C)), SLOT_PTR(void, F(arg0, SLOT_OF(void), 0x30)), 0, 0);
}

