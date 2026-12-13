#include "common.h"

extern u8 D_80047FE8[];
extern u8 D_8006A268[];
extern f64 D_80055BA0, D_80055BA8, D_80055BB0, D_80055BB8;
extern u8 *D_8006A224;
extern s32 D_80047EB8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000093C and D_80069EF0 */
extern s32 D_80069EF0[2][4];
extern void func_8000093C(s32);
#endif

void func_80011528(s16 a, s8 b);

f32 func_80011270(f32 x);

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011D30 */
u8 *func_80011D30(s16 i);
#endif

#ifdef TARGET_PC
/* PC: the same steps with the blocks as addresses. The N64 code reads D_80069F00 as the second row of D_80069EF0. */
extern void *D_80069F00[4];

void func_80010BD8(void) {
    u32 i;

    if (D_80047EB8 == 0) {
        for (i = 0; i < 4; i++) {
            if (D_80069EF0[i] != NULL) {
                func_8000093C(D_80069EF0[i]);
                D_80069EF0[i] = NULL;
            }
        }
        for (i = 0; i < 4; i++) {
            if (D_80069F00[i] != NULL) {
                func_8000093C(D_80069F00[i]);
                D_80069F00[i] = NULL;
            }
        }
        D_80047EB8 = 1;
    }
}
#else
void func_80010BD8(void) {
    u32 i;
    s16 j;
    if (D_80047EB8 == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 4; j++) {
                if (D_80069EF0[i][j] != 0) {
                    func_8000093C(D_80069EF0[i][j]);
                    D_80069EF0[i][j] = 0;
                }
            }
        }
        D_80047EB8 = 1;
    }
}
#endif
