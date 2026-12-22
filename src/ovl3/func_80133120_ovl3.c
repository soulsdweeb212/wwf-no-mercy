#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct Part {
    char pad0[0x4A];
    u16 unk4A;
    char pad4C[0x3C];
} Part;                                 /* 0x88 */
#endif

#ifdef TARGET_PC
/* PC: D_80159A8C, D_80159A92, D_80159A9C are places inside the screens D_80158360 (port_decls.h). */
#define D_80159A8C (&D_80158360[19].unk4)
#define D_80159A92 (D_80158360[19].unkA)
#define D_80159A9C (D_80158360[19].unk14)
#else
extern s16 D_80159A8C[];
extern s16 D_80159A92;
extern Part *D_80159A9C;
#endif

s32 func_80133120_ovl3(void) {
    D_80159A92 = 0;
    D_80159A9C[0].unk4A &= 0xFFF0;
    D_80159A9C[1].unk4A &= 0xFFF0;
    D_80159A9C[2].unk4A &= 0xFFF0;
    D_80159A9C[3].unk4A |= 1;
    D_80159A8C[0] = 0;
    return 0x13;
}
