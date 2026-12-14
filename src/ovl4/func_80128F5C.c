#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(void *, s16, s32);
#endif
s32 func_800EC7D8(void *, void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(void *, void *, s32);
#endif
#define F(p, t, o) (*(t *)((char *)(p) + (o)))
#ifdef TARGET_PC
/* PC: no a2. The calls, all in func_8012888C, pass two arguments, and a2 is read before it is set only where none of
 * the bits 0x100 to 0x800 is set in the word at a0 + 0x78; each call stands behind a test that one of them is set. */
s32 func_80128F5C(void *a0, void *a1) {
    s32 a2 = 0;
#else
s32 func_80128F5C(void *a0, void *a1, s32 a2) {
#endif
    s32 v;
    u8 f = F(a1, u8, 0xF0);
    if (f & 4) {
#ifdef TARGET_PC
        /* PC: the fields at 0x310 and 0x2E4 hold handles. */
        if (F(SLOT_TO_PTR(F(a0, u32, 0x310)), s32, 0x20) & 1) {
#else
        if (F(F(a0, void *, 0x310), s32, 0x20) & 1) {
#endif
            v = F(a0, s32, 0x78);
            if (v & 0x800) {
                if (v & 0x80) {
                    a2 = 0xA2;
#ifdef TARGET_PC
                    if (!(F(SLOT_TO_PTR(F(a1, u32, 0x2E4)), s32, 0x34) & 0x1000)) {
#else
                    if (!(F(F(a1, void *, 0x2E4), s32, 0x34) & 0x1000)) {
#endif
                        if (v & 4) {
                            a2 = 0x55;
                            F(a1, s32, 0x78) = 4;
                        } else {
                            a2 = 0x54;
                        }
                    }
                } else {
                    F(a1, u8, 0xF0) = f | 2;
                    func_800EC698(a1, F(a0, s16, 0x9E), func_800EC7D8(a0, a1, 0));
                    return 0;
                }
            } else {
                if (v & 0x100) {
                    F(a1, u8, 0xF0) = f | 2;
                    func_800EC698(a1, F(a0, s16, 0x9E), func_800EC7D8(a0, a1, 0));
                    return 0;
                }
                if (v & 0x200) a2 = 0x94;
                if (v & 0x400) a2 = 0x98;
            }
            func_800EC698(a1, F(a1, s16, 0x9E), a2);
            func_800EC990(a1, a0, 1);
            return 1;
        }
        return 0;
    }
    return 0;
}
