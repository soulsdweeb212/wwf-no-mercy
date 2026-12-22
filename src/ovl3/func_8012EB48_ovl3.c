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
typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0x3C];
} Part;
#endif

#ifdef TARGET_PC
/* PC: D_800A9468 is +0xC of D_800A945C (0x12 bytes); the byte after D_800A945C, at +0x12, is D_800A946E[0], a
 * variable of its own (as the main program's and overlay 1's files name it). */
extern u8 D_800A945C[0x12];
extern u8 D_800A946E[3];
#else
extern u8 D_800A9468[];
#endif
extern u8 D_8015834C[];
extern s8 D_80158168;
#ifdef TARGET_PC
/* PC: D_80159954, D_80159964 are places inside the screens D_80158360 (port_decls.h). */
#define D_80159954 (D_80158360[18].unk4)
#define D_80159964 (D_80158360[18].unk14)
#else
extern s16 D_80159954;
extern Part *D_80159964;
#endif

void func_800E2E88_ovl1(void);
void func_8012EC60_ovl3(s32);

s32 func_8012EB48_ovl3(s32 arg0) {
    Part *p;
    s32 i;

    func_800E2E88_ovl1();
#ifdef TARGET_PC
    /* PC: the seven option bytes are D_800A945C's last six and D_800A946E[0] (see above). */
    for (i = 0; i < 6; i++) {
        D_8015834C[i] = D_800A945C[0xC + i];
    }
    D_8015834C[6] = D_800A946E[0];
#else
    for (i = 0; i < 7; i++) {
        D_8015834C[i] = D_800A9468[i];
    }
#endif
    D_80158168 = 1;
    switch (arg0) {
    case 0:
        p = &D_80159964[8];
        for (i = 0; i < 3; i++, p++) {
            p->unk4A |= 2;
        }
        break;
    case 1:
    case 2:
        func_8012EC60_ovl3(0x10);
        break;
    case 3:
        func_8012EC60_ovl3(0x11);
        break;
    }
    D_80159954 = 0;
    return 0x12;
}
