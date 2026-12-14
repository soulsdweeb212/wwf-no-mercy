#include "common.h"

#ifdef TARGET_PC /* on PC, the number at +0x20 is an s32: an 8-byte pointer there would move the fields behind it */
typedef struct { u8 pad0[0x20]; s32 p20; u8 pad1[0x24]; s32 s48; u8 padx[4]; s16 s50; u8 pad2[0x30]; u16 f82; } P;
#else
typedef struct { u8 pad0[0x20]; void *p20; u8 pad1[0x24]; s32 s48; u8 padx[4]; s16 s50; u8 pad2[0x30]; u16 f82; } P;
#endif
typedef struct { u8 pad[0x38]; u32 flags; } Q;
typedef struct { u8 pad[0x2E4]; SLOT_OF(Q) q; } R;
extern P *D_8015A6F0;
extern R *D_8016B8E8;
extern s8 D_8016B93C;
extern s16 D_80145574[];
extern s32 func_800F8594(s32);
extern void func_800FCEB4(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E040 */
extern s32 func_8012E040(void *);
#endif

s32 func_800F66B8(void) {
    if (D_8015A6F0->f82 & 1) {
        if (func_800F8594(0) << 24) {
            if (!(D_8015A6F0->s48 == 0x13 && func_8012E040(D_8015A6F0->p20) && (SLOT_PTR(Q, D_8016B8E8->q)->flags & 0x80000))) {
                if (!(D_8015A6F0->s50 > D_80145574[D_8016B93C])) return 0;
                if (!(SLOT_PTR(Q, D_8016B8E8->q)->flags & 0x80000)) return 0;
            }
            func_800FCEB4(0x59);
            return 1;
        }
    }
    return 0;
}
