#include "common.h"

typedef struct {
    char pad0[0x308];
    s32 unk308;
    char pad30C[0xC];
} Ent318;

#ifdef TARGET_PC
/* PC: D_8014E5BC and D_8014E5C4 are the fields unk4BC and unk4C4 of the scene D_8014E100 (port_decls.h's Ovl5Scene,
 * which keeps the wrestlers' address as a void *). */
#define D_8014E5BC ((Ent318 *)D_8014E100.unk4BC)
#define D_8014E5C4 (D_8014E100.unk4C4)
#else
extern Ent318 *D_8014E5BC;
extern s32 D_8014E5C4[];
#endif

void func_80108494_ovl5(s32 arg0) {
    D_8014E5BC[arg0].unk308 = D_8014E5C4[arg0];
}
