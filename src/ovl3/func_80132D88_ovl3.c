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
    u8 pad0[0x4A];
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    u8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    u16 unk50;
    u8 pad52[0x5A - 0x52];
    u16 unk5A;
    u8 pad5C[0x60 - 0x5C];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x88 - 0x64];
} Part;
#endif

#ifdef TARGET_PC
/* PC: D_800A945C has 0x12 bytes; the option byte at +0x12 is D_800A946E[0], a variable of its own (as the main
 * program's and overlay 1's files name it). */
typedef struct {
    u8 pad0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
} Unk800A945C;
extern u8 D_800A946E[3];
#else
typedef struct {
    u8 pad0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
} Unk800A945C;
#endif

#ifdef TARGET_PC
/* PC: D_8015982C, D_80159A9C are places inside the screens D_80158360 (port_decls.h). */
#define D_8015982C (D_80158360[17].unk14)
#define D_80159A9C (D_80158360[19].unk14)
#else
extern Part *D_8015982C;
extern Part *D_80159A9C;
#endif
extern Unk800A945C D_800A945C;
void func_80003714(s32);
void func_800E2CAC_ovl1(void);

void func_80132D88_ovl3(void) {
    Part *p = D_8015982C;
    s32 r;

    D_800A945C.unkC = p[0].unk4E;
    D_800A945C.unkD = p[1].unk4E;
    D_800A945C.unkE = p[3].unk4E;
    p = D_80159A9C;
    D_800A945C.unk10 = p[0].unk4E;
    D_800A945C.unk11 = p[1].unk4E;
#ifdef TARGET_PC
    /* PC: +0x12 is D_800A946E[0] (see above). */
    D_800A946E[0] = p[2].unk4E;
#else
    D_800A945C.unk12 = p[2].unk4E;
#endif
    if (D_800A945C.unk10 == 0) {
        func_80003714(1);
    } else {
        func_80003714(0);
    }
    func_800E2CAC_ovl1();
}
