#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80012130 */
extern void func_80012130(s16, s16, s16, f32 *, s32, s32, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
extern s32 func_8012E13C(s32, s32, void *);
#endif
extern s16 D_8014DAC0[];

#ifdef TARGET_PC
/* PC: arg1 is the address of three floats or NULL (func_80012130 takes it as such), which an s32 cannot hold on PC. */
void func_8012F9CC(void *man, void *arg1, s32 arg2) {
    u8 *arg0 = man;
#else
void func_8012F9CC(u8 *arg0, s32 arg1, s32 arg2) {
#endif
    f32 sp[4];
    s32 a3, v1;
    sp[0] = *(f32 *)(arg0 + 0xFC);
    sp[1] = *(f32 *)(arg0 + 0x100);
    sp[2] = *(f32 *)(arg0 + 0x104);
    *(s32 *)&sp[3] = *(s32 *)(arg0 + 0x10C);
    if (*(u16 *)(arg0 + 0x82) & 8) {
        a3 = *(s32 *)(arg0 + 0x108);
        v1 = *(s32 *)(arg0 + 0x110);
    } else {
        a3 = 0;
        v1 = 0;
    }
    func_80012130(*(s16 *)(arg0 + 0x9E), *(s16 *)(arg0 + 0xA6), *(s16 *)(arg0 + 0xA4), sp, arg1, (s8)arg2, a3, v1);
    *(f32 *)(arg0 + 0xFC) = sp[0];
    *(f32 *)(arg0 + 0x100) = sp[1];
    *(f32 *)(arg0 + 0x104) = sp[2];
}

