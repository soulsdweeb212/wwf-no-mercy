#include "common.h"

#ifdef TARGET_PC
/* PC: the types of the definitions of func_800075DC and func_800078B8: addresses, s32 here. */
void func_800075DC(void *stream, void *slots, s16 *sel);
void func_800078B8(u8 *packed, s16 *out);
#else
s32 func_800075DC(s32, s32, s32);
s32 func_800078B8(s32, s32);
#endif

/* func_80005EFC - name: unpackCreated(stream, slots, packed, out)
 *
 * The reverse: func_800078B8 unpacks the settings, func_800075DC the moves.
 */
#ifdef TARGET_PC
/* PC: the four parameters are addresses, s32 on the N64. */
void func_80005EFC(void *arg0, void *arg1, u8 *arg2, s16 *arg3) {
    func_800078B8(arg2, arg3);
    func_800075DC(arg0, arg1, arg3);
}
#else
void func_80005EFC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_800078B8(arg2, arg3);
    func_800075DC(arg0, arg1, arg3);
}
#endif
