#include "common.h"

#ifdef TARGET_PC
/* PC: the screens and their entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x18];
    u8 unk18;
} Node;

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[0x15];
    Node *unk6C;
    u8 pad70[0x18];
} Part;

typedef struct {
    s32 unk0;
    u8 unk4;
} Def;

typedef struct {
    Def *unk0;
    u8 pad4[0xA];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    Part *unk14;
    u8 pad18[0x11C];
    s32 unk134;
} Menu;
#endif

s32 func_80108630_ovl3(void);
void func_801087B8_ovl3(Menu *);
void func_8010895C_ovl3(Menu *);

s32 func_801089B0_ovl3(Menu *arg0, s32 arg1) {
    Part *p = arg0->unk14;
    s32 r = 0;
    s32 i;

    for (i = 0; i < arg0->unk0->unk4; i++, p++) {
        if (p->unk56 != 0) {
            r = 1;
        } else if (p->unk6C != NULL) {
#ifdef TARGET_PC /* PC: the draw node's scene node */
            p->unk6C->node.unk18 |= 0x80;
#else
            p->unk6C->unk18 |= 0x80;
#endif
        }
    }
    if (r != 0) {
        if (arg0->unk134 == 0) {
            if (func_80108630_ovl3() >= arg0->unk0->unk4) {
                func_801087B8_ovl3(arg0);
            }
            r = 0;
        }
        if (arg1 & 0x31) {
            arg0->unkE -= arg0->unk12;
            arg0->unk12--;
            if (arg0->unkE <= 0) {
                arg0->unk12 = 0;
                arg0->unkE = 0;
            }
        } else if (arg0->unkE < 0x88) {
            arg0->unk12++;
            arg0->unkE += arg0->unk12;
        } else {
            arg0->unkE = 0x88;
            arg0->unk12 = 0x10;
        }
    } else if (arg0->unk134 != 0) {
        func_8010895C_ovl3(arg0);
    }
    return r;
}
