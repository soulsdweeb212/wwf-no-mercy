#include "common.h"

typedef struct { s32 f0; char p4[0x28]; void *f2C; void *f30; } A;
typedef struct { char p0[0x18]; s32 state; char p1c[0x20]; s32 f3C; char p40[0x62]; s16 fA2; char pA4[0x264]; u16 f308; } B;
typedef struct { u16 f0; char p[0xB2]; } E;
typedef struct { s32 v; char p[0x354]; } G;
typedef struct { s16 v; char p[0x356]; } H;
extern G D_801599A4[];
extern H D_80159A30[];
extern E D_8016AE30[];
extern s32 func_8012A400(void*);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013A738 */
extern void *func_8013A738(void*, void*);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
extern void func_8012F848(void*, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
extern void func_800EB5E0(void*, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EC698 */
extern void func_800EB6D4(void*, s32);
extern void func_800EC698(void*, s32, s32);
#endif
void func_8012B680(A *arg0) {
    B *p;
    s32 n;
    s32 r;
    s32 s1;
    if (func_8012A400(arg0->f2C)) return;
    p = arg0->f2C;
    switch (p->state) {
    case 0:
        n = 0;
        do {
            if (D_80159A30[n].v != -1 && n != arg0->f0) {
                if (D_801599A4[n].v == 0xB8 || D_801599A4[n].v == 0xBD) {
                    func_800EB5E0(arg0->f2C, 0xB1);
                    return;
                }
            }
            n++;
        } while (n < 4);
        r = (s32)func_8013A738(arg0->f2C, arg0->f30);
        if (r == 0) {
            func_800EB5E0(arg0->f2C, 0xB1);
            return;
        }
        ((B*)arg0->f2C)->f308 = r;
        func_8012F848(arg0->f2C, 0x32C4, 6);
        ((B*)arg0->f2C)->state++;
        break;
    case 1:
        if (p->fA2 < 2) {
            if (D_8016AE30[p->f3C].f0 & 0x4000) {
                p->state = 2;
                return;
            }
            r = (s32)func_8013A738(p, arg0->f30);
            if (r) {
                func_800EC698(arg0->f2C, arg0->f0, r);
            } else {
                p = arg0->f2C;
                func_800EC698(p, arg0->f0, (s16)p->f308);
            }
            switch ((s16)(((B*)arg0->f2C)->f308 - 0x100)) {
            case 0: case 1: s1 = 0x79; break;
            case 7: case 8: s1 = 0x7A; break;
            case 5: case 6: s1 = 0x7B; break;
            case 23: s1 = 0x7C; break;
            case 24: s1 = 0x7D; break;
            }
            func_800EB6D4(arg0->f2C, s1);
        }
        break;
    case 2:
        break;
    }
}
