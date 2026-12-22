#include "common.h"

#ifdef TARGET_PC
/* PC: the screens and their entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x120];
    s32 unk120;
    s32 unk124;
} Node;

typedef struct {
    u8 pad0[0x6C];
    Node *unk6C;
    u8 pad70[0x18];
} Part;

typedef struct {
    s32 unk0;
    u8 unk4;
} Def;

typedef struct {
    Def *unk0;
    u8 pad4[0x10];
    Part *unk14;
    u8 pad18[0x44];
    s32 unk5C;
    u8 pad60[0xD4];
    s32 unk134;
} Menu;
#endif

void func_8010895C_ovl3(Menu *arg0) {
    Part *p;
    s32 i;

    arg0->unk134 = 0;
#ifdef TARGET_PC /* PC: +0x5C is the first child of the screen's node (SceneNode's child) */
    arg0->unk58.child = NULL;
#else
    arg0->unk5C = 0;
#endif
    p = arg0->unk14;
    for (i = 0; i < arg0->unk0->unk4; i++, p++) {
        p->unk6C->unk120 = 0;
        p->unk6C = NULL;
    }
}
