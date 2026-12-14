#include "common.h"

typedef struct { char pad0[0xC]; int unkC; char pad1[8]; int unk18; } S;
typedef struct { char pad[0x2C]; SLOT_OF(S) p; } A;
extern char D_80159990[];
void func_8012F660(void *, int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 and func_80134420 */
void func_8012F848(void *, int, int);
void func_80134420(void *, void *, int);
#endif
void func_801356A4(void *, int);
void func_80141880(void *, int);

void func_801388B0(A *arg0) {
    switch (SLOT_PTR(S, arg0->p)->unk18) {
    case 0:
    case 2:
        func_8012F848(SLOT_PTR(void, arg0->p), 0x327C, 2);
        func_80134420(SLOT_PTR(void, arg0->p), D_80159990 + SLOT_PTR(S, arg0->p)->unkC * 0x358, 0);
        func_80141880(SLOT_PTR(void, arg0->p), 0);
        SLOT_PTR(S, arg0->p)->unk18 = SLOT_PTR(S, arg0->p)->unk18 + 1;
        break;
    case 1:
    case 3:
        func_801356A4(SLOT_PTR(void, arg0->p), 0);
        func_8012F660(arg0, 0);
        break;
    }
}
