#include "common.h"

typedef struct { u8 pad0[4]; u8 a4; u8 a5; u8 a6; u8 pad7; u16 a8; u8 padA[4]; u16 aE; u16 a10; } SrcE;
extern int func_8000AE78(int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000B60C and func_8000B780 */
extern void func_8000B60C(void *, void *);
extern void func_8000B780(void *, u16);
#endif
extern void bzero(void *, int);
extern SrcE *D_80047124[][4];
extern char *D_80047EA0;

void func_8000B834(int arg0, int arg1, char *arg2) {
    int v;
    SrcE *s;
    if (arg0 == 0) {
        v = 0;
    } else {
        v = func_8000AE78(arg0);
    }
    if (arg0 == 0xC00) {
        bzero(arg2, 0x15);
        return;
    }
    s = D_80047124[v][arg1];
#ifdef TARGET_PC
    func_8000B60C(arg2, (u8 *)D_80047EA0 + s->aE * 0x26);
#else
    func_8000B60C(arg2, D_80047EA0 + s->aE * 0x26);
#endif
    func_8000B780(arg2, s->a10);
    *(u8 *)(arg2 + 0x4A) = s->a6;
    *(u16 *)(arg2 + 0x48) = s->a8;
    *(u8 *)(arg2 + 0x4B) = s->a4;
    *(u8 *)(arg2 + 0x4C) = s->a5;
}
