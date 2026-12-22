#include "common.h"

#ifdef TARGET_PC
/* PC: D_800A9468 is +0xC of D_800A945C (0x12 bytes); the byte after D_800A945C, at +0x12, is D_800A946E[0], a
 * variable of its own (as the main program's and overlay 1's files name it). */
extern u8 D_800A945C[0x12];
extern u8 D_800A946E[3];
#else
extern u8 D_800A9468[];
#endif
extern u8 D_8015834C[];

void func_800E2CAC_ovl1(void);

void func_8012EC18_ovl3(void) {
    s32 i;

#ifdef TARGET_PC
    /* PC: the seven option bytes are D_800A945C's last six and D_800A946E[0] (see above). */
    for (i = 0; i < 6; i++) {
        D_800A945C[0xC + i] = D_8015834C[i];
    }
    D_800A946E[0] = D_8015834C[6];
#else
    for (i = 0; i < 7; i++) {
        D_800A9468[i] = D_8015834C[i];
    }
#endif
    func_800E2CAC_ovl1();
}
