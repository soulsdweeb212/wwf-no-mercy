#include "common.h"

typedef struct { char p0[0x18]; s32 st; char p1c[0x86]; s16 hA2; char pa4[0x46]; u8 fEA; char peb[0x21D]; s16 f308; } B;
typedef struct { s32 id; char p4[0x28]; SLOT_OF(B) b; int f30; } T;
extern s32 D_8014DB60[];
extern s32 D_80162A7C;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698, func_8012F848, func_80130878 and func_80139F10 */
extern void func_800EC698();
extern s32 func_80130878();
extern void func_8012F848();
extern int func_80139F10();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
extern void func_800EC990();
#endif
#ifdef TARGET_PC /* on PC, with the parameters of the definition */
void func_8013A63C(void *, s32);
#else
extern void func_8013A63C();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4, func_8012FFF0, func_801399B0 and func_80139E74 */
extern void func_801399B0();
extern void func_8012FFF0();
extern void func_800EB6D4();
extern void func_80139E74();
#endif

void func_8013B704(T *t) {
    B *b;
    switch (SLOT_PTR(B, t->b)->st) {
    case 0:
        SLOT_PTR(B, t->b)->fEA = 0;
        func_800EC698(SLOT_PTR(void, t->b), t->id, SLOT_PTR(B, t->b)->f308);
        func_8012F848(SLOT_PTR(void, t->b), func_80130878(SLOT_PTR(void, t->b), 0), 3);
        SLOT_PTR(B, t->b)->st++;
        break;
    case 1:
        if (func_80139F10(SLOT_PTR(void, t->b), SLOT_PTR(void, t->f30))) {
            if (SLOT_PTR(B, t->b)->fEA & 8) func_800EC990(SLOT_PTR(void, t->b), SLOT_PTR(void, t->f30), 0);
            SLOT_PTR(B, t->b)->st++;
        }
    case 2:
        if (!(SLOT_PTR(B, t->b)->fEA & 8)) D_80162A7C &= ~D_8014DB60[t->id];
        func_8013A63C(SLOT_PTR(B, t->b), 0);
        func_801399B0(SLOT_PTR(void, t->b), SLOT_PTR(void, t->f30), 1);
        b = SLOT_PTR(B, t->b);
        if (b->hA2 <= 0) {
#ifdef TARGET_PC
            /* PC: the N64 call passes no argument: b is still in a0, where the callee reads it. The PC passes it. */
            func_8012FFF0(b);
#else
            func_8012FFF0();
#endif
            b = SLOT_PTR(B, t->b);
            if (b->fEA & 8) func_800EB6D4(b, 0x30);
#ifdef TARGET_PC
            else func_80139E74((u8 *)b); /* PC: b is still in a0 here too */
#else
            else func_80139E74();
#endif
        }
        break;
    }
}
