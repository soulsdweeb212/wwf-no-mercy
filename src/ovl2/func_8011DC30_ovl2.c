#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 5 uses 0x80150640 for a variable of its own; overlay 2's is D_80150640_ovl2. */
#define D_80150640 D_80150640_ovl2
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Info;

#ifdef TARGET_PC
/* PC: the records of D_80150640 are port_decls.h's SceneModel, whose node takes more room on the PC. */
typedef SceneModel Unk80150640;
#else
typedef struct {
    Info *unk0;
    u8 pad4[0xE8];
    s16 unkEC;
    u8 padEE[6];
} Unk80150640;
#endif

extern s32 D_801056CC;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80150640_ovl2 */
extern Unk80150640 D_80150640[];
#endif
extern s16 D_801525B4;
extern s16 D_801525B8;

/* func_8011DC30_ovl2 - name: setModelGroup(group)
 *
 * Starts the scene models of group (their info record's +0x01) that have flag 0x20, or with a negative group stops
 * them all; 0xFF only sets D_801525B8.
 */
void func_8011DC30_ovl2(s32 arg0) {
    Unk80150640 *p;
    s32 i;

    if (arg0 == 0xFF) {
        D_801525B8 = 1;
    } else {
        D_801525B8 = 0;
        for (i = 0, p = D_80150640; i < D_801525B4; i++, p++) {
            if (p->unk0->unk2 & 0x20) {
                if (arg0 < 0) {
                    p->unkEC = -1;
                } else if (p->unk0->unk1 == arg0) {
                    p->unkEC = 0;
                }
            }
        }
        D_801056CC = arg0;
        if (arg0 < 0) {
            D_801056CC = 0;
        }
    }
}
