#include "common.h"

typedef struct { char p0[0x4]; s32 v04; char pp[4]; u16 u0C; s16 s0E; char p1[0x14]; s32 v24; } S;
typedef struct { char p0[0x94]; u16 f94; char p1[0x358 - 0x96]; } Q;
extern s32 D_80097EC0;
extern Q *D_80159618;
extern S *D_8015A6F0;
extern Q *D_8016B8E8;
extern Q *D_8016B8EC;
extern u16 D_8014D258[];
extern f64 D_80150768;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 and func_8012EA74 */
s32 func_8012E1E4(void *, void *);
f32 func_8012EA74(void *, void *);
#endif
void func_800FCEB4(s32);

void func_8010E3F4(void) {
    Q *found = 0;
    s32 i;
    s32 snd;
    if ((D_80097EC0 & 0x4000) && (D_80159618->f94 & 1)) {
        for (i = 0; i < 4; i++) {
            if (&D_8016B8EC[i] != D_8016B8E8 && !(D_8016B8EC[i].f94 & 1)) { found = &D_8016B8EC[i]; break; }
        }
    }
    snd = 0;
    if (found) {
        switch (D_8015A6F0->v04) {
        case 0:
            D_8015A6F0->u0C = D_8014D258[func_8012E1E4((char *)D_8016B8E8 + 0xFC, (char *)found + 0xFC)] | 4;
            D_8015A6F0->v04++;
            return;
        case 1:
            switch (D_8015A6F0->v24) {
            case 2:
                if (!(func_8012EA74((char *)D_8016B8E8 + 0xFC, (char *)found + 0xFC) < D_80150768)) return;
                D_8015A6F0->s0E = 0xF00;
                snd = 0x77;
                break;
            case 4:
                snd = 0x77;
                break;
            default:
                snd = 0;
                break;
            }
            break;
        default:
            return;
        }
    }
    func_800FCEB4(snd);
}
