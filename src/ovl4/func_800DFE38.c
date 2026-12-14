#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares the arrays whose fields these are */
extern char D_8015467C[];
extern char D_80154B94[];
extern char D_801551A8[];
extern char D_80155704[];
extern char D_80155B64[];
#endif

void func_800DFDCC(void);

#ifdef TARGET_PC
/* PC: the arrays are port.h's SceneNode; the N64 code steps through them by the record's size there. */
void func_800DFE38(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        D_80154B80[i].work->key |= 0x80;
        D_80154668[i].work->key |= 0x80;
        D_80155B50[i].work->key |= 0x80;
        D_801556F0[i].work->key |= 0x80;
        D_80155198[i].work->key |= 0x80;
    }
}
#else
void func_800DFE38(void) {
    s32 off;
    u32 i;
    i = 0;
    off = 0;
    do {
        *(*(u32 **)(D_80154B94 + off)) |= 0x80;
        *(*(u32 **)(D_8015467C + off)) |= 0x80;
        *(*(u32 **)(D_80155B64 + off)) |= 0x80;
        *(*(u32 **)(D_80155704 + off)) |= 0x80;
        *(*(u32 **)(D_801551A8 + 4 + off)) |= 0x80;
        i++;
        off += 0xDC;
    } while (i < 4);
}
#endif
