#include "common.h"

#ifdef TARGET_PC
typedef WorkBlock Ent; /* PC: port.h's record, whose addresses take 8 bytes each */
#else
typedef struct Inner { char pad[0x18]; u8 flags; char pad2[0x83]; int x9C; } Inner;
typedef struct Ent { int kind; Inner *in; char pad[0x30]; struct { char b[64]; } arr[1]; } Ent;
#endif
extern u8 D_80043618[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80060BA0 */
extern Ent *D_80060BA0[];
#endif
extern s16 D_800619B2;
extern s16 D_800619B4;
extern u8 D_800619B8[];
int func_800025B0(s16, int, int);
int func_80038880(void *, void *);

void func_80002730(s16 arg0) {
    u32 i;
    u8 t;
    Ent *a;
    D_800619B4 = 0;
    for (i = 0; i < D_800619B2; i++) {
        a = D_80060BA0[i];
#ifdef TARGET_PC
        t = a->node->unk18;
#else
        t = a->in->flags;
#endif
        D_800619B8[i] = t;
        if (t & 0x80) {
            D_800619B8[i] = 0xFF;
#ifdef TARGET_PC
            func_80038880(a->node->unk9C, a->mtx[arg0]);
        } else if (a->key == 1) {
#else
            func_80038880((char *)a->in + 0x9C, &a->arr[arg0]);
        } else if (a->kind == 1) {
#endif
            D_800619B8[i] = D_80043618[t];
        }
    }
    func_800025B0(arg0, 0, 0);
    func_800025B0(arg0, 0, 1);
    func_800025B0(arg0, 6, 0);
    func_800025B0(arg0, 3, 0);
    func_800025B0(arg0, 4, 1);
    func_800025B0(arg0, 4, 0);
    func_800025B0(arg0, 5, 1);
    func_800025B0(arg0, 5, 0);
}
