/* func_8000B5E8: finds the 216-byte record of an id (func_8000B560 of the id's row). Suggested name:
 * wrestlerRecordOfId(id). It has no parameters in C: the caller's a0, the id, reaches func_8000AE78 unchanged. It is
 * declared to return nothing, but its caller uses the record's address, which the last call leaves in v0. */
#include "common.h"

s32 func_8000AE78();
s32 func_8000B560(s32);

void func_8000B5E8(void) {
    func_8000B560(func_8000AE78());
}
