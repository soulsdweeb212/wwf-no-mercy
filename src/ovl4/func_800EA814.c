#include "common.h"

typedef struct V4 { int v[4]; } V4;
typedef struct V2 { int v[2]; } V2;
typedef struct Inner {
    char p0[0x18]; int state;
    char p1[0x8A - 0x1C]; u16 flags;
    char p2[0xFC - 0x8C]; V4 a; V2 a2;
    char p3[0x2A0 - 0x114]; V4 b; V2 b2;
} Inner;
typedef struct Obj {
    char p0[0x2C]; SLOT_OF(Inner) in;
    char p1[0x38 - 0x30]; int x38; int x3C;
} Obj;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130878 */
extern int func_80130878(int, int);
#endif
extern void func_800EBBB4(Inner *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 and func_8012CA7C */
extern void func_800EE1E4(Inner *);
extern void func_8012CA7C(Inner *, int, int, int);
#endif
extern void func_8012F660(Obj *, int);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848(Inner *, int, int);
#endif

void func_800EA814(Obj *arg0) {
    Inner *p;
    SLOT_PTR(Inner, arg0->in)->flags |= 0x2000;
    switch (SLOT_PTR(Inner, arg0->in)->state) {
    case 0:
        func_8012F848(SLOT_PTR(Inner, arg0->in), func_80130878(SLOT_PTR(void, arg0->x38), 2), 0);
        func_800EBBB4(SLOT_PTR(Inner, arg0->in));
        p = SLOT_PTR(Inner, arg0->in);
        p->b = p->a;
        p->b2 = p->a2;
        SLOT_PTR(Inner, arg0->in)->state++;
        break;
    case 1:
        func_8012CA7C(SLOT_PTR(Inner, arg0->in), SLOT_PTR(void, arg0->x38), SLOT_PTR(void, arg0->x3C), 0);
        func_800EE1E4(SLOT_PTR(void, arg0->in));
        func_8012F660(arg0, 0x7A00);
        break;
    }
}
