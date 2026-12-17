#include "common.h"

/* identical to func_80013F8C (matched), with its names changed by decompdecomp */
extern s16 D_80070D0A[];
extern u8 D_8007626C[];
extern s16 D_80070D00[];
extern s32 func_800120DC(s16, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000CA18 */
extern s32 func_8000CA18(s16, s16, s16);
#endif
/* func_80013FBC - name: wrestlerModelKind(slot)
 *
 * D_80070D0A[slot], a 16-bit value per wrestler slot that func_800148F0 sets from the table D_80048A48 when it
 * builds the wrestler's model (inferred: a kind of model or body).
 *
 * Worth knowing:
 *   - Its one caller, func_80025C98, picks a mesh by it from D_80052D00.
 */
s16 func_80013FBC(s16 a) { return D_80070D0A[a]; }
