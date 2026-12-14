#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares the arrays of these records */
typedef struct { char x[0xDC]; } A;
typedef struct { char x[0x34]; } B;
#endif
extern s16 D_80052334[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80052354 */
extern int D_80052354[];
#endif
extern s16 D_800523CC[];
extern u16 D_80052738[], D_800527CC[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007D88C */
extern int D_8007D88C;
#endif
#ifdef TARGET_PC
/* PC: the records are port.h's ModelPart, which is larger than on the N64. */
extern ModelPart D_8007D890[78];
#else
extern char D_8007D890[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007E944 */
extern int D_8007E944;
#endif
#ifdef TARGET_PC
extern ModelPart D_8007E948[15];
#else
extern char D_8007E948[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares these arrays */
extern A D_8007EC60[], D_80082D40[];
extern B D_800820D0[], D_80083500[], D_80083800[], D_80083C98[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800837B8 and D_80083C58 */
extern int D_800837B8[], D_80083C58[];
#endif
extern s16 D_80083FDE;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000D3F8 */
extern void func_8000D3F8();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800105B4 */
extern void func_800105B4();
#endif
extern void func_8002173C();

void func_80020940(void) {
    u32 i;
    func_800105B4(D_8007D890, D_8007D88C, D_80052334[D_80083FDE]);
    D_8007D88C = 0;
    if (D_80052354[D_80083FDE] != 0) {
        func_800105B4(D_8007E948, D_8007E944, D_800523CC[D_80083FDE]);
        D_8007E944 = 0;
    }
    for (i = 0; i < 0x3D; i++) {
        func_8000D3F8(&D_8007EC60[i], &D_800820D0[i]);
    }
    for (i = 0; i < 9; i++) {
        func_8000D3F8(&D_80082D40[i], &D_80083500[i]);
    }
    if (D_80052738[D_80083FDE] != 0) {
        for (i = 0; i < D_80052738[D_80083FDE]; i++) {
            func_800105B4(&D_80083800[i], D_800837B8[i], 1);
            D_800837B8[i] = 0;
        }
    }
    if (D_800527CC[D_80083FDE] != 0) {
        for (i = 0; i < D_800527CC[D_80083FDE]; i++) {
            func_800105B4(&D_80083C98[i], D_80083C58[i], 1);
            D_80083C58[i] = 0;
        }
    }
    func_8002173C(0);
}
