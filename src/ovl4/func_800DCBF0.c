#include "common.h"

extern void func_80010034(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003BD0 */
extern void func_80003BD0(void *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801589C0 and D_80158D30 */
extern char D_801589D4[];
extern char D_80158D30[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158E90 */
extern s32 D_80158E90;
#endif
extern s16 D_80158E94;
extern u8 D_80154638[];
#ifndef TARGET_PC /* nothing in this file uses them */
extern char *D_801549D8[];
extern char *D_801549F8[];
#endif

#ifdef TARGET_PC
/* PC: the arrays have port.h's types; the N64 code steps through them by the records' sizes there. */
void func_800DCBF0(void) {
    u32 i;

    D_80158E90 = NULL;
    D_80158E94 = 0;
    for (i = 0; i < 4; i++) {
        D_801589C0[i].work->key |= 0x80;
        func_80010034(&D_80158D30[i]);
    }
}
#else
void func_800DCBF0(void) {
    u32 i;
    s32 off;
    char *p;
    i = 0;
    p = D_80158D30;
    off = 0;
    D_80158E90 = 0;
    D_80158E94 = 0;
    do {
        char *q = p;
        p += 0x34;
        **(u32 **)(D_801589D4 + off) |= 0x80;
        off += 0xDC;
        i++;
        func_80010034(q);
    } while (i < 4);
}
#endif

