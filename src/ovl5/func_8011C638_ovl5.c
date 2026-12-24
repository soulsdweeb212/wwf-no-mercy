#include "common.h"

typedef struct { s8 pad0[0x2B0]; s8 parts[60]; } Sub;
#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    s8 pad0[0x6F8]; /* N64 +0x000 */
    Sub *sub;       /* N64 +0x4BC */
} Work;
_Static_assert(offsetof(Work, sub) == OVL5_SCENE_PC_OFFSET(0x4BC),
               "Work follows Ovl5Scene");
#else
typedef struct { s8 pad0[0x4BC]; Sub *sub; } Work;
#endif

typedef struct { s32 v[23]; } PartMap;

/* Part number of each setting; func_80115A38 and func_80116CC4 use the same table. */
extern PartMap D_8014C7A8;

s32 func_8011C638_ovl5(Work *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    PartMap map = D_8014C7A8;
    s32 r = 0;

    switch (arg1) {
    case 4:
    case 10:
    case 14:
    case 15:
        if (arg4 & 1) {
            if (arg0->sub->parts[map.v[arg1 - 4] * 3] != arg2) {
                arg0->sub->parts[map.v[arg1 - 4] * 3] = arg2;
                r = 1;
            }
        }
        break;
    case 7:
        if (arg4 & 1) {
            if (arg0->sub->parts[map.v[17] * 3] != arg2) {
                arg0->sub->parts[map.v[17] * 3] = arg2;
                r = 1;
            }
        }
        break;
    case 11:
    case 12:
    case 18:
    case 19:
        if (arg4 & 1) {
            if (arg0->sub->parts[map.v[arg1 - 4] * 3] != arg2) {
                arg0->sub->parts[map.v[arg1 - 4] * 3] = arg2;
                r = 1;
            }
        }
        if (arg4 & 2) {
            if (arg0->sub->parts[map.v[arg1 - 4] * 3 + 1] != arg3) {
                arg0->sub->parts[map.v[arg1 - 4] * 3 + 1] = arg3;
                r = 1;
            }
        }
        break;
    case 16:
        if (arg4 & 1) {
            if (arg0->sub->parts[map.v[19] * 3] != arg2) {
                arg0->sub->parts[map.v[19] * 3] = arg2;
                r = 1;
            }
        }
        if (arg4 & 2) {
            if (arg0->sub->parts[map.v[20] * 3] != arg3) {
                arg0->sub->parts[map.v[20] * 3] = arg3;
                r = 1;
            }
        }
        break;
    case 17:
        if (arg4 & 1) {
            if (arg0->sub->parts[map.v[21] * 3] != arg2) {
                arg0->sub->parts[map.v[21] * 3] = arg2;
                r = 1;
            }
        }
        if (arg4 & 2) {
            if (arg0->sub->parts[map.v[22] * 3] != arg3) {
                arg0->sub->parts[map.v[22] * 3] = arg3;
                r = 1;
            }
        }
        break;
    }
    return r;
}
