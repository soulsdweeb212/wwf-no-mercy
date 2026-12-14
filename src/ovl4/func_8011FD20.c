#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84, func_8012C0A0 and func_8012C928 */
extern void func_800EBA84(s32, s32, s32, s32);
extern void func_8012C0A0(s32, f32);
extern s32 func_8012C928(s32, f32, s32, s32);
#endif
extern void func_8012EAC4(s32, f32, f32 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED34 and func_8012F848 */
extern s32 func_8012ED34(f32, f32);
extern void func_8012F848(s32, s32, s32);
#endif
extern s32 func_80130364(void *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
extern void func_80131BD0(s32, f32 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
extern f32 func_80131C40(s32, s32);
#endif

#ifdef TARGET_PC
u16 func_8011FD20(void *rec0, s32 arg1) {
    /* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
    u8 *arg0 = rec0;
#else
u16 func_8011FD20(u8 *arg0, s32 arg1) {
#endif
    f32 v[3];
    f32 f;
#ifdef TARGET_PC
    /* PC: the field at +0x2C holds a 4-byte handle of the record's address. */
    void *rec = SLOT_PTR(void, *(u32 *)(arg0 + 0x2C));
    f = func_80131C40(rec, 2);
    func_800EBA84(rec, arg1, 0x155, 0);
    func_8012EAC4(arg1, f, v);
    func_80131BD0(rec, v);
    func_8012F848(rec, func_80130364(arg0, 0, func_8012ED34(v[0], v[2])), 3);
    func_8012C0A0(rec, 2.0f);
    return func_8012C928(rec, 1.0f, 0, 2);
#else
    f = func_80131C40(*(s32 *)(arg0 + 0x2C), 2);
    func_800EBA84(*(s32 *)(arg0 + 0x2C), arg1, 0x155, 0);
    func_8012EAC4(arg1, f, v);
    func_80131BD0(*(s32 *)(arg0 + 0x2C), v);
    func_8012F848(*(s32 *)(arg0 + 0x2C), func_80130364(arg0, 0, func_8012ED34(v[0], v[2])), 3);
    func_8012C0A0(*(s32 *)(arg0 + 0x2C), 2.0f);
    return func_8012C928(*(s32 *)(arg0 + 0x2C), 1.0f, 0, 2);
#endif
}
