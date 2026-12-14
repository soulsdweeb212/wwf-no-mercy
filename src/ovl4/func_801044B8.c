#include "common.h"

typedef struct {
    u8 p0[4]; s32 unk4;
    u8 p8[4]; u16 unkC; u16 unkE; u16 unk10;
    u8 p12[6]; s32 unk18;
    u8 p1C[8]; s32 unk24;
} A6F0;
extern void func_800FCEB4(s32);
extern s32 func_8012DFF4();
extern s32 func_8012E040(s32);
extern s32 func_8012E0DC(s32);
extern s32 func_8012E1CC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
extern s32 func_8012E1E4(void *, f32 *);
#endif
extern s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C and func_8012ED34 */
extern f32 func_8012ED0C(f32, f32);
extern s32 func_8012ED34(f32, f32);
#endif
extern s32 D_8014D238[];
extern u16 D_8014D258[];
extern f64 D_80150100;
extern f32 D_80159674[];
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
#define D_8015967C D_80159674[2]
#else
extern f32 D_8015967C;
#endif
extern A6F0 *D_8015A6F0;
extern u8 D_8016B9C0[];

void func_801044B8(void) {
    f32 *pos;
    s32 s1;
    s32 r;
    s32 m;
    A6F0 *p;
    A6F0 *q;

    switch (D_8015A6F0->unk4) {
    case 0:
        pos = D_80159674;
        s1 = func_8012E1E4(D_8016B9C0, pos);
        if (D_80150100 < func_8012ED0C(pos[0], D_8015967C)
            && func_8012E0DC(func_8012E294(D_8014D238[func_8012E1CC(func_8012ED34(pos[0], D_8015967C))], D_8014D238[s1])) < 0x300) {
            m = -2;
            r = func_8012E040(0x1F4) == 0;
            s1 = (s1 + ((-r & m) | 2)) & 7;
        }
        p = D_8015A6F0;
        p->unkC = D_8014D258[s1] | 4;
        D_8015A6F0->unk18 = (func_8012DFF4() & 7) + 8;
        D_8015A6F0->unk4 = D_8015A6F0->unk4 + 1;
        return;
    case 1:
        q = D_8015A6F0;
        switch (q->unk24) {
        case 2:
            if (--q->unk18 < 0) {
                q->unkE = 0xF00;
                func_800FCEB4(0x77);
            }
            break;
        case 4:
            func_800FCEB4(0x77);
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        return;
    }
}
