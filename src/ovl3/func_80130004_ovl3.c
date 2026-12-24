#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x801500F8 for a variable of its own; overlay 3's is D_801500F8_ovl3. */
#define D_801500F8 D_801500F8_ovl3
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Row;

extern u8 D_801500F8[];
extern Row D_8015010C[];

/* func_80130004_ovl3 - name: findSlotRow(count, index)
 *
 * The address of row D_801500F8[count] + index of D_8015010C (4 bytes a row).
 *
 * Worth knowing:
 *   - Overlay 4 has a variable of its own at 0x801500F8 (inferred: the two overlays are never loaded together).
 */
Row *func_80130004_ovl3(s32 arg0, s32 arg1) {
    return &D_8015010C[D_801500F8[arg0] + arg1];
}
