#include "common.h"

typedef struct {
    u8 pad0[0x14];
    void *unk14;
    u8 unk18; /* 0x80 = hidden */
    u8 pad19[0xC3];
} Obj;

#ifndef TARGET_PC /* on PC, port_decls.h declares the three nodes as SceneNodes, whose unk18 is Obj's unk18 */
extern Obj D_80156C60;
extern Obj D_80156F70;
extern Obj D_80158028;
#endif

void func_80146610_ovl3(s16 arg0) {
    if (arg0 != 0) {
        D_80156F70.unk18 &= 0x7F;
        D_80156C60.unk18 &= 0x7F;
        D_80158028.unk18 &= 0x7F;
    } else {
        D_80156F70.unk18 |= 0x80;
        D_80156C60.unk18 |= 0x80;
        D_80158028.unk18 |= 0x80;
    }
}
