#include "common.h"

s32 bzero(void *, s32);
s32 func_800E3664_ovl1();
#ifdef TARGET_PC
/* PC: the N64 clears 0x2D8 bytes from D_800A3E48 + 0x68 (asm: a1 = 0x2D8), which run over the rest of D_800A3E48 (its
 * seven groups of saved pairs and the 4 bytes after them: 0x170 bytes, to its end at 0x1D8), libultra's PI access
 * queue D_800A4020 (0x18 bytes, which the port does not have), D_800A4038 (0x18 bytes) and the first 0x138 bytes of
 * D_800A4050 (six of overlay 4's model parts). The PC clears the same variables of the game one by one. */
#define SAVED_PAIRS_OFFSET 0x68     /* where D_800A3E48's groups start */
#define SAVED_PAIRS_END 0x1D8       /* D_800A3E48's size */
#define CLEARED_MODEL_PARTS 6       /* 0x138 bytes of 0x34-byte model parts on the N64 */
extern u8 D_800A3E48[SAVED_PAIRS_END];
extern s32 D_800A4038[6];

void func_8013B44C_ovl3(void) {
    bzero(&D_800A3E48[SAVED_PAIRS_OFFSET], SAVED_PAIRS_END - SAVED_PAIRS_OFFSET);
    bzero(D_800A4038, sizeof(D_800A4038));
    bzero(D_800A4050[0], CLEARED_MODEL_PARTS * sizeof(ModelPart));
    func_800E3664_ovl1();
}
#else
extern s32 D_800A3E48;

void func_8013B44C_ovl3(void) {
    bzero(((s8 *)&D_800A3E48 + 0x68), 0x2D8);
    func_800E3664_ovl1();
}
#endif
