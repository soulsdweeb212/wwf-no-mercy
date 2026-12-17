#include "common.h"

s32 func_800075DC(s32, s32, s32);
s32 func_800078B8(s32, s32);

/* func_80005EFC - name: unpackCreated(stream, slots, packed, out)
 *
 * The reverse: func_800078B8 unpacks the settings, func_800075DC the moves.
 */
void func_80005EFC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_800078B8(arg2, arg3);
    func_800075DC(arg0, arg1, arg3);
}
