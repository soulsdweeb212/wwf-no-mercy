#include "common.h"

extern u8 D_80052D18[];
extern u16 D_8009FDEA;
#ifdef TARGET_PC
/* PC: D_80084E54 is the name of D_80084DF0's entry 25 on the N64 (port_decls.h). */
#define D_80084E54 (D_80084DF0[25])
#else
extern s32 D_80084E54;
#endif
#ifdef TARGET_PC
/* PC: the records are port.h's ModelPart, which is larger than on the N64. */
extern ModelPart D_80085510[4];
extern ModelPart D_80088FF8[1];
#else
extern u8 D_80085510[];
extern u8 D_80088FF8[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8008902C */
extern s32 D_8008902C;
#endif
extern u8 D_80088F11[][2];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80088748 */
struct W { u8 pad[0x14]; u32 *p; u8 pad2[0xC4]; };
extern struct W D_80088748[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800105B4 */
void func_800105B4(void *, s32, s32);
#endif

s32 func_80025C48(s32 a);

void func_80025B4C(void) {
#ifdef TARGET_PC
    /* PC: the display list is an address, an s32 on the N64. */
    Gfx **p = &D_80084E54;
#else
    s32 *p = &D_80084E54;
#endif
    func_800105B4(D_80085510, *p, 4);
    *p = 0;
    func_800105B4(D_80088FF8, D_8008902C, 1);
    D_8008902C = 0;
}

