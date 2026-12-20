#include "common.h"

typedef struct { s32 a, b, c, d; } Q;
#ifdef TARGET_PC
/* PC: the entries of the two overlays that slot 1 at 0x800D9960 can hold, with their definitions' types: overlay 1's
 * (src/ovl1/func_800D9960_ovl1.c) and overlay 4's (src/ovl4/func_800D9960.c). Both return nothing. */
void func_800D9960_ovl1(void);
void func_800D9960(void);
void func_800007AC(Q q) {
    /* PC: the N64 calls 0x800D9960, the first function of whichever overlay is loaded in slot 1. The PC asks which one
     * that is and calls its entry by name (pc_rules.md 3.14). */
    s32 loaded = port_loaded_overlay(PORT_SLOT_1);
    switch (loaded) {
    case 1:
        func_800D9960_ovl1();
        break;
    case 4:
        func_800D9960();
        break;
    default:
        port_fatal("func_800007AC: overlay %d in slot 1 has no entry at 0x800D9960", loaded);
    }
}
#else
s32 func_800D9960();
void func_800007AC(Q q) {
    func_800D9960();
}
#endif
