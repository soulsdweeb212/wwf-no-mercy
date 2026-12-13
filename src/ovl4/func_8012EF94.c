#include "common.h"

typedef struct { char pad[0x9E]; s16 f9E; s16 pA0; s16 pA2; s16 fA4; char pad2[0x2F9-0xA6]; u8 f2F9; } S0;
typedef struct { char pad[0x9E]; s16 f9E; } S1;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C474 */
void func_8012C474(void *, void *, f32, u16, s32, s32);
#endif
void func_8012C420(S0 *a0, S1 *a1, f32 a2, u16 a3);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 */
void func_8012ECA0(void *, void *, void *);
#endif
void func_8012EE80(void *, void *, void *);
void func_8012EDCC(void *);
void func_8012EF94(void *a0, void *a1, void *a2, void *a3) {
    char s10[16]; char s20[16];
    func_8012ECA0(a0, a1, s10);
    func_8012ECA0(a1, a2, s20);
    func_8012EE80(s10, s20, a3);
    func_8012EDCC(a3);
}
