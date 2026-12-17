#include "common.h"

typedef struct {
    u8 pad0[0xA];
    u8 unkA[4];
    u8 unkE[0x12];
    u8 unk20[0x30];
} PakFile;

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
PakFile *func_800007D4(s32);
#endif
s32 func_8003A6B0(s32 *, s32, PakFile *);
s32 func_8003ACF0(s32 *, s32 *);
s32 func_8003AE00(s32 *, s32 *, s32 *);
void func_800E4BA4_ovl1(void);
void func_800E4BC8_ovl1(void);
u8 *func_800E4BF4_ovl1(u8 *, u8 *, s32);
s32 func_800E4E6C_ovl1(s32);
extern PakFile *D_800F613C;
extern s32 D_80104B60[];
extern s32 D_80104BC8;
extern s32 D_80104BD8;
extern s32 D_80104BDC;
extern s32 D_80104BE0;

/* func_800E4F80_ovl1 - name: pakListFiles(channel)
 *
 * Lists the files on the Controller Pak of port channel: counts the free blocks and the files (osPfsFreeBlocks,
 * osPfsNumFiles), allocates the list D_800F613C (0x50 bytes a file) and fills it from osPfsFileState, with each
 * file's name and extension turned into text (func_800E4BF4_ovl1). Returns the libultra result.
 */
s32 func_800E4F80_ovl1(s32 arg0) {
    PakFile *p;
    u8 *s;
    s32 i;
    s32 n;

    func_800E4BA4_ovl1();
    D_80104BC8 = func_800E4E6C_ovl1(arg0);
    if ((D_80104BC8 != 0) & (D_80104BC8 != 5)) {
        D_80104BDC = 0;
    } else {
        D_80104BC8 = func_8003ACF0(D_80104B60, &D_80104BD8);
        D_80104BC8 = func_8003AE00(D_80104B60, &D_80104BE0, &D_80104BDC);
        if (D_800F613C == NULL) {
            D_800F613C = func_800007D4(D_80104BDC * 0x50);
        }
        p = D_800F613C;
        n = 0;
        for (i = 0; i < D_80104BE0; i++) {
            if (func_8003A6B0(D_80104B60, i, p) == 0) {
                s = p->unk20;
                bzero(s, 0x30);
                s = func_800E4BF4_ovl1(p->unkE, s, 0x10);
                if (p->unkA[0] != 0) {
                    func_800E4BF4_ovl1(p->unkA, s, 1);
                }
                p++;
                n++;
                if (n >= D_80104BDC) {
                    break;
                }
            }
        }
    }
    func_800E4BC8_ovl1();
    return D_80104BC8;
}
