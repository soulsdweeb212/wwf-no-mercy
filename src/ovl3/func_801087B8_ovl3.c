#include "common.h"

#ifdef TARGET_PC
/* PC: the draw nodes, the entries, their definitions and looks, and the screens are port_decls.h's MenuDrawNode,
 * MenuEntry, MenuEntryDef, MenuEntryStyle and MenuScreen. */
typedef MenuDrawNode Node;
typedef MenuEntryDef ItemDef;
typedef MenuEntryStyle Sub;
typedef MenuEntry Part;
typedef MenuScreenDef Def;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Xform;

typedef struct Node {
    struct Node **unk0;
    struct Node *unk4;
    struct Node *unk8;
    void *unkC;
    void *unk10;
    Xform *unk14;
    u8 unk18;
    u8 pad19[0xC7];
    u8 unkE0[0x40];
    struct Part *unk120;
    s32 unk124;
} Node;

typedef struct {
    u8 pad0[0x14];
    u16 unk14;
} ItemDef;

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
} Sub;

typedef struct Part {
    u8 pad0[0x64];
    ItemDef *unk64;
    Sub *unk68;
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
    u8 pad18[0x40];
    Node *unk58;
    Node *unk5C;
    u8 pad60[0xD4];
    Node *unk134;
} Menu;

extern s32 D_800F3930;
#endif
Node *func_80108664_ovl3(void);
void func_8010869C_ovl3(Part *, Node *);
void func_80001684(Node *, s32);

#ifdef TARGET_PC
/* PC: a draw node's scene node (port.h's SceneNode) names the fields +0x0, +0x8, +0xC, +0x10, +0x14 and
 * +0x18 parent, next, vtx, dl, work and unk18. The screen's node is its unk58; its first child (+0x5C, the N64's
 * unk5C) and MenuScreen's unk134 both get the first entry's draw node */
void func_801087B8_ovl3(Menu *arg0) {
    Part *p = arg0->unk14;
    Node *node;
    s32 i;

    for (i = 0; i < arg0->unk0->unk4; i++, p++) {
        node = func_80108664_ovl3();
        node->unk120 = p;
        p->unk6C = node;
        func_8010869C_ovl3(p, node);
        p->unk6C->node.vtx = node->unkE0;
        p->unk6C->node.dl = D_800F3930;
        func_80001684(p->unk6C, 4);
        p->unk6C->node.unk18 |= 0x80;
        p->unk6C->node.work->unk24 = p->unk68->unkA << 10;
        if (p->unk64->unk14 & 0x400) {
            p->unk6C->node.work->unk24 -= 3192.0f;
        }
        p->unk6C->node.parent = &arg0->unk58;
        p->unk6C->node.next = NULL;
    }
    arg0->unk58.child = &arg0->unk14->unk6C->node;
    arg0->unk134 = arg0->unk14->unk6C;
    for (i = 0, p = arg0->unk14; i < arg0->unk0->unk4 - 1; i++, p++) {
        p[0].unk6C->node.next = &p[1].unk6C->node;
    }
}
#else
void func_801087B8_ovl3(Menu *arg0) {
    Part *p = arg0->unk14;
    Node *node;
    s32 i;

    for (i = 0; i < arg0->unk0->unk4; i++, p++) {
        node = func_80108664_ovl3();
        node->unk120 = p;
        p->unk6C = node;
        func_8010869C_ovl3(p, node);
        p->unk6C->unkC = node->unkE0;
        p->unk6C->unk10 = &D_800F3930;
        func_80001684(p->unk6C, 4);
        p->unk6C->unk18 |= 0x80;
        p->unk6C->unk14->unk24 = p->unk68->unkA << 10;
        if (p->unk64->unk14 & 0x400) {
            p->unk6C->unk14->unk24 -= 3192.0f;
        }
        p->unk6C->unk0 = &arg0->unk58;
        p->unk6C->unk8 = NULL;
    }
    arg0->unk134 = arg0->unk5C = arg0->unk14->unk6C;
    for (i = 0, p = arg0->unk14; i < arg0->unk0->unk4 - 1; i++, p++) {
        p[0].unk6C->unk8 = p[1].unk6C;
    }
}
#endif
