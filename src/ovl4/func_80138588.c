#include "common.h"

typedef struct {
    char p0[0xC]; int f0C; char p10[8]; int st; char p1c[0x86]; s16 hA2; char pa4[0xE]; u16 hB2;
    char pb4[0x18]; s16 hCC; char pce[0x3E]; int f10C;
} B;
typedef struct { char p0[0x22]; u16 f22; char p24[8]; SLOT_OF(B) b; } T;
typedef struct { u16 f0; char p[0x356]; } E;
#ifdef TARGET_PC
/* PC: D_80159A10 is inside the records at D_80159990. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A10 ((E *)(D_80159990 + 0x80))
#else
extern E D_80159A10[];
#endif
extern int D_8014D208[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
extern void func_800EB6D4();
#endif
#ifdef TARGET_PC /* on PC, with the parameters of the definition */
s32 func_8012F660(void *, u16);
#else
extern int func_8012F660();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E294 */
extern int func_8012E294();
#endif
#ifdef TARGET_PC /* on PC, with the parameters of the definition */
s32 func_8012E0DC(s32);
#else
extern int func_8012E0DC();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848();
#endif
#ifdef TARGET_PC /* on PC, with the parameters of the definition */
void func_80137FD0(void *);
#else
extern void func_80137FD0();
#endif

void func_80138588(T *t) {
    int s;
    func_80137FD0(SLOT_PTR(B, t->b));
    s = SLOT_PTR(B, t->b)->st;
    switch (s) {
    case 0:
        func_8012F848(SLOT_PTR(void, t->b), (D_80159A10[SLOT_PTR(B, t->b)->f0C].f0 & 8) ? 0x3278 : 0x3277, 2);
        SLOT_PTR(B, t->b)->st++;
        break;
    case 1:
        if (t->f22 & 8) {
            u16 v = *(u16 *)((char *)SLOT_PTR(B, t->b) + 0x96);
            if ((v & 0xC0) && !(v & 0x400)) {
                func_800EB6D4(SLOT_PTR(void, t->b), 1);
                break;
            }
        }
        func_8012F660(t, 0);
        break;
    case 2:
#ifdef TARGET_PC
        /* PC: the N64's statement; with the handle macros it needs more than one line. */
        func_8012F848(SLOT_PTR(void, t->b),
                      (func_8012E0DC(func_8012E294(D_8014D208[SLOT_PTR(B, t->b)->hCC], SLOT_PTR(B, t->b)->f10C))
                       < 0x400) ? 0x3279 : 0x327A, 1);
#else
        func_8012F848(t->b, (func_8012E0DC(func_8012E294(D_8014D208[t->b->hCC], t->b->f10C)) < 0x400) ? 0x3279 : 0x327A, 1);
#endif
        SLOT_PTR(B, t->b)->st++;
        break;
    case 3:
        *(u16 *)((char *)SLOT_PTR(B, t->b) + 0x82) |= 0x800;
        SLOT_PTR(B, t->b)->hB2++;
        if (t->f22 & 0x10) *(u8 *)((char *)SLOT_PTR(B, t->b) + 0xF0) |= 2;
        if (SLOT_PTR(B, t->b)->hA2 <= 0) {
            func_8012F848(SLOT_PTR(void, t->b), 0x2F3C, 1);
            func_800EB6D4(SLOT_PTR(void, t->b), 0xA);
            SLOT_PTR(B, t->b)->st = s;
        }
        break;
    }
}
