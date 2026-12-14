#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CAA8 and func_8000D3F8 */
s32 func_8000CAA8(s32);
s32 func_8000D3F8(s32, s32);
#endif

#ifdef TARGET_PC
/* PC: arg0 and arg1 are addresses, s32 on the N64, of arrays of port.h's SceneNode and ModelPart, which are larger
 * than on the N64. */
void func_800154E0(void *arg0, void *arg1) {
    ModelPart *obj;
    SceneNode *man;
#else
void func_800154E0(s32 arg0, s32 arg1) {
    s32 obj;
    s32 man;
#endif
    u32 i;

    i = 0;
    man = arg0;
    obj = arg1;
    do {
        func_8000CAA8(obj);
        func_8000D3F8(man, obj);
#ifdef TARGET_PC
        man++;
        i += 1;
        obj++;
#else
        man += 0xDC;
        i += 1;
        obj += 0x34;
#endif
    } while (i < 0x14U);
}
