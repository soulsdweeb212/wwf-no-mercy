#include "common.h"

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Sub;

typedef struct {
    u8 pad0[0x14];
    Sub *unk14;
    u8 unk18;
    u8 pad19[3];
    f32 unk1C[4][4];
    u8 pad5C[0x80];
} Obj;

typedef struct {
    u8 pad0[0x34];
} Model;

#ifndef TARGET_PC /* on PC, port_decls.h declares these: the scene nodes, the model parts and their display lists */
extern Obj D_80156C60;
extern Obj D_80156F70;
extern Obj D_80158028;
extern Model D_80158108;
extern Model D_80157050[0x4E];
extern Model D_80156D68[10];
extern s32 *D_8015704C;
extern s32 *D_80156D40[10];
#endif
extern s16 D_80150820[];
extern u16 D_801508BC[];
extern s16 D_80150958[];
extern u16 *D_80150984[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047EB2 */
extern s16 D_80047EB2;
#endif
extern u16 D_8015813C;
extern s32 D_80158144;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010314, func_800015B4 and func_80010FD4 */
s32 *func_80010314(Model *, s16 *, u16 *, s16);
void func_800015B4(Obj *, s32, f32, f32, f32);
void func_80010FD4(f32 (*)[4], f32);
#endif
void func_80038900(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#ifdef TARGET_PC
/* PC: port_decls.h declares func_8001062C, func_8000C548, func_8000C58C, func_8000CA18 and func_8000C4FC; these two
 * have the types of their definitions. */
void func_8000161C(void *arg0);
void func_80002268(SceneNode *first);
#else
void func_8001062C(Obj *, Model *, s32 *, s16);
void func_8000161C(Obj *);
void func_8000C548(Obj *, Model *, s32, f32, f32, f32);
void func_8000C58C(Obj *, Model *, s32, s16, Obj *, s32, s32);
void func_8000CA18(Model *, s16, s16);
void func_8000C4FC(Model *);
void func_80002268(Obj *);
#endif

/* func_80146180_ovl3 - name: setupMenuModels()
 *
 * Builds overlay 3's two small model scenes: loads the 0x4E parts of D_80157050 under node D_80156F70, the part
 * D_80158108 under D_80158028 (texture 0x2D96, palette 0x2D95), and ten versions of D_80156D68 (D_80156D40) of which
 * the first goes under D_80156C60; places and turns the nodes and updates their matrices (func_80002268).
 */
#ifdef TARGET_PC
/* PC: the nodes are port.h's SceneNode (this file's Obj: +0x14 the first work block, +0x1C the matrix against the
 * parent), the models its ModelPart, and the display lists that func_80010314 returns Gfx pointers, s32 * on the
 * N64. */
void func_80146180_ovl3(void) {
    f32 mtx[4][4];
    SceneNode *o;
    u32 i;

    o = &D_80156F70;
    D_8015704C = func_80010314(D_80157050, D_80150820, D_801508BC, 0x4E);
    func_800015B4(o, 0, 150.0f, -200.0f, 1200.0f);
    func_80010FD4(mtx, 110.0f);
    func_80038900(mtx, o->local, o->local);
    func_8001062C(o, D_80157050, D_8015704C, 0);
    func_8000161C(o);
    o->work->unk24 = 1000.0f;
    o = &D_80158028;
    func_8000C548(o, &D_80158108, 0, 570.0f, 0.0f, -700.0f);
    func_8000C58C(o, &D_80158108, 0, 0x2D40, &D_80156F70, 0, 0);
    func_8000CA18(&D_80158108, 0x2D96, 0x2D95);
    D_80047EB2 = 0;
    for (i = 0; i < 10; i++) {
        func_8000C4FC(&D_80156D68[i]);
        D_80156D40[i] = func_80010314(&D_80156D68[i], D_80150958, D_80150984[i], 1);
    }
    o = &D_80156C60;
    func_800015B4(o, 0, 150.0f, -200.0f, 1200.0f);
    func_80010FD4(mtx, 110.0f);
    func_80038900(mtx, o->local, o->local);
    func_8001062C(o, D_80156D68, D_80156D40[0], 0);
    func_8000161C(o);
    D_80047EB2 = 1;
    o->work->unk24 = 0.0f;
    func_80002268(&D_80156F70);
    func_80002268(o);
    func_80002268(&D_80158028);
    D_8015813C = 0;
    D_80158144 = 0;
}
#else
void func_80146180_ovl3(void) {
    f32 mtx[4][4];
    Obj *o;
    u32 i;

    o = &D_80156F70;
    D_8015704C = func_80010314(D_80157050, D_80150820, D_801508BC, 0x4E);
    func_800015B4(o, 0, 150.0f, -200.0f, 1200.0f);
    func_80010FD4(mtx, 110.0f);
    func_80038900(mtx, o->unk1C, o->unk1C);
    func_8001062C(o, D_80157050, D_8015704C, 0);
    func_8000161C(o);
    o->unk14->unk24 = 1000.0f;
    o = &D_80158028;
    func_8000C548(o, &D_80158108, 0, 570.0f, 0.0f, -700.0f);
    func_8000C58C(o, &D_80158108, 0, 0x2D40, &D_80156F70, 0, 0);
    func_8000CA18(&D_80158108, 0x2D96, 0x2D95);
    D_80047EB2 = 0;
    for (i = 0; i < 10; i++) {
        func_8000C4FC(&D_80156D68[i]);
        D_80156D40[i] = func_80010314(&D_80156D68[i], D_80150958, D_80150984[i], 1);
    }
    o = &D_80156C60;
    func_800015B4(o, 0, 150.0f, -200.0f, 1200.0f);
    func_80010FD4(mtx, 110.0f);
    func_80038900(mtx, o->unk1C, o->unk1C);
    func_8001062C(o, D_80156D68, D_80156D40[0], 0);
    func_8000161C(o);
    D_80047EB2 = 1;
    o->unk14->unk24 = 0.0f;
    func_80002268(&D_80156F70);
    func_80002268(o);
    func_80002268(&D_80158028);
    D_8015813C = 0;
    D_80158144 = 0;
}
#endif
