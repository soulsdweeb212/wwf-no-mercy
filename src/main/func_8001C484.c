#include "common.h"

#ifdef TARGET_PC
/* PC: the records are port.h's SceneNode and ModelPart, which are larger than on the N64. */
typedef SceneNode A_t;
typedef ModelPart B_t;
#else
typedef struct { u8 x[0xDC]; } A_t;
typedef struct { u8 x[0x34]; } B_t;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000D3F8 */
extern int func_8000D3F8(A_t *, B_t *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800105B4 */
extern int func_800105B4(u8 *, s32, s32);
#endif
extern int func_8001D354();
extern int func_8001DA24();
extern int func_8001E3A8();
extern int func_8001EF40();
#ifndef TARGET_PC /* on PC, port_decls.h declares these arrays and single records */
extern A_t D_800785B0[], D_8007A3B0[];
extern B_t D_80079B30[], D_8007A9B8[];
extern u8 D_8007A048[], D_8007A080[], D_8007A228[], D_8007A370[], D_8007AC08[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8007A044, D_8007A07C, D_8007A220, D_8007A36C and D_8007AC04 */
extern s32 D_8007A044, D_8007A07C, D_8007A220, D_8007A36C, D_8007AC04;
#endif
extern u32 D_8007D790;
extern s16 D_8007D798;
extern u8 D_80097FD8;

void func_8001C484(void) {
    u32 i;
    A_t *a;
    B_t *b;
    s32 unused[1];

    a = D_800785B0;
    b = D_80079B30;
    for (i = 0; i < D_8007D790; i++) {
        func_8000D3F8(&a[i], &b[i]);
    }
#ifdef TARGET_PC
    func_800105B4(&D_8007A048, D_8007A044, 1);
#else
    func_800105B4(D_8007A048, D_8007A044, 1);
#endif
    D_8007A044 = 0;
    func_800105B4(D_8007A080, D_8007A07C, 8);
    D_8007A07C = 0;
    if (D_8007A36C != 0) {
#ifdef TARGET_PC
        func_800105B4(&D_8007A370, D_8007A36C, 1);
#else
        func_800105B4(D_8007A370, D_8007A36C, 1);
#endif
        D_8007A36C = 0;
    }
    if (D_8007D798 != 0x1E) {
        func_800105B4(D_8007A228, D_8007A220, 2);
        D_8007A220 = 0;
        if (D_8007AC04 != 0) {
            a = D_8007A3B0;
            b = D_8007A9B8;
            for (i = 0; i < 7; i++) {
                func_8000D3F8(&a[i], &b[i]);
            }
#ifdef TARGET_PC
            func_800105B4(&D_8007AC08, D_8007AC04, 1);
#else
            func_800105B4(D_8007AC08, D_8007AC04, 1);
#endif
            D_8007AC04 = 0;
        }
        func_8001D354();
        func_8001DA24();
        func_8001E3A8();
        if (D_80097FD8 != 3) func_8001EF40();
    }
}
