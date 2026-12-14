#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000D3F8 */
extern void func_8000D3F8(void *, void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares these arrays */
extern char D_8007AC40[];
extern char D_8007AFB0[];
extern char D_8007B080[];
extern char D_8007B5A8[];
#endif
extern u16 D_8007D79A;

#ifdef TARGET_PC
/* PC: the records are port.h's SceneNode and ModelPart, which are larger than on the N64. */
void func_8001E3A8(void) {
    u32 i, j;

    if (D_8007D79A != 0) {
        for (i = 0; i < 4; i++) {
            func_8000D3F8(&D_8007AC40[i], &D_8007AFB0[i]);
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                func_8000D3F8(&D_8007B080[i * 3 + j], &D_8007B5A8[i][j]);
            }
        }
        D_8007D79A = 0;
    }
}
#else
void func_8001E3A8(void) {
    char *s0, *s1, *s4, *s5;
    u32 s2, s3;
    if (D_8007D79A != 0) {
        s3 = 0;
        s1 = D_8007AFB0;
        s0 = D_8007AC40;
        do {
            func_8000D3F8(s0, s1);
            s1 += 0x34;
            s3 += 1;
            s0 += 0xDC;
        } while (s3 < 4);
        s3 = 0;
        s5 = D_8007B5A8;
        s4 = D_8007B080;
        do {
            s2 = 0;
            s1 = s5;
            s0 = s4;
            do {
                func_8000D3F8(s0, s1);
                s1 += 0x34;
                s2 += 1;
                s0 += 0xDC;
            } while (s2 < 3);
            s5 += 0x9C;
            s3 += 1;
            s4 += 0x294;
        } while (s3 < 2);
        D_8007D79A = 0;
    }
}
#endif
