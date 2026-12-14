#include "common.h"

extern s16 D_8005084C[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007B898 */
extern s32 D_8007B898;
#endif
#ifdef TARGET_PC
/* PC: the records are port.h's ModelPart, which is larger than on the N64. */
extern ModelPart D_8007B8A0[15];
#else
extern u8 D_8007B8A0[];
#endif
extern s16 D_8007D798;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007EC60 */
extern u8 D_8007EC60[];
#endif
extern s16 *D_8004FC48[];
extern s8 D_8004FD94[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800105B4 */
void func_800105B4(void *, s32, s16);
#endif

void func_8001DA24(void) {
    func_800105B4(D_8007B8A0, D_8007B898, D_8005084C[D_8007D798]);
    D_8007B898 = 0;
}



