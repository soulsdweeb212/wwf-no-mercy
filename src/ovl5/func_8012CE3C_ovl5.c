#include "common.h"

typedef struct {
    u8 pad0[0x2FE];
    s16 unk2FE;
    s16 unk300;
    u8 pad302[0x16];
} Man;
typedef struct {
    u8 pad0[0x4BC];
    Man *unk4BC;
} Scene;
#ifdef TARGET_PC
/* PC: D_80150716 is the field +6 of overlay 5's move record D_80150710_ovl5 (port_decls.h). */
#define D_80150716 (D_80150710_ovl5.unk6)
#else
extern u16 D_80150716;
#endif

void func_8012CE3C_ovl5(Scene *arg0, u32 arg1) {
    arg0->unk4BC[arg1].unk2FE = D_80150716 + (arg1 + 0x3322);
    arg0->unk4BC[arg1].unk300 = 1;
}
