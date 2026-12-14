#include "common.h"

#ifdef TARGET_PC
/* PC: the records are port.h's SceneNode and WorkBlock, whose fields have other names than here. */
typedef SceneNode Obj;
#define sub work
#define pos local[0]
#define flags key
#define f24 unk24
#else
typedef struct {
    s32 flags;
    u8 pad4[0x24 - 0x4];
    f32 f24;
} Sub;

typedef struct Obj {
    struct Obj *parent;
    struct Obj *child;
    struct Obj *next;
    u8 padC[0x14 - 0xC];
    Sub *sub;
    u8 pad18[0x1C - 0x18];
    f32 pos[3];
    u8 pad28[0xDC - 0x28];
} Obj;
#endif

typedef struct {
    u8 b0;
    u8 b1;
    s8 b2;
    s8 b3;
    f32 f4;
    f32 f8;
    f32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} StateA;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800015B4 */
void func_800015B4(Obj *, s32, f32, f32, f32);
#endif
void func_8000161C(Obj *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80010314 and func_80010688 */
s32 func_80010314(void *, void *, void *, s32);
void func_80010688(Obj *, void *, s32, s32);
#endif
void func_80010E50(f32 (*)[4], f32, f32, f32);
void func_80038900(f32 (*)[4], f32 *, f32 *);
#ifdef TARGET_PC
/* PC: D_80052909 is entry 0x19 of the table at D_800528F0, which func_80024F84 reads with numbers up to 0x20. A
 * variable of its own would end the table there, so the PC goes through the table. */
extern u8 D_800528F0[];
#define D_80052909 (D_800528F0 + 0x19)
#else
extern u8 D_80052909[];
#endif
extern s16 D_80052C7C[];
extern u16 D_80052C84[];
extern s16 D_80052CAC[];
extern u16 D_80052CB0[];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80084B58 */
extern Obj D_80084B58[3];
#endif
#ifdef TARGET_PC
/* PC: D_80084E54 is the name of D_80084DF0's entry 25 on the N64 (port_decls.h). */
#define D_80084E54 (D_80084DF0[25])
#else
extern s32 D_80084E54;
#endif
#ifdef TARGET_PC
/* PC: the records are port.h's ModelPart, which is larger than on the N64. */
extern ModelPart D_80085510[4];
#else
extern u8 D_80085510[];
#endif
#ifdef TARGET_PC
/* PC: D_8008826E is inside the object at D_80088268. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_80088268[];
#define D_8008826E (D_80088268 + 0x6)
#else
extern u8 D_8008826E[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80088F18 */
extern Obj D_80088F18;
#endif
#ifdef TARGET_PC
extern ModelPart D_80088FF8[1];
#else
extern u8 D_80088FF8[];
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8008902C */
extern s32 D_8008902C;
#endif
extern s16 D_80089034;
extern u8 D_80089037;
#ifdef TARGET_PC
/* PC: D_800A9FB8 is inside the object at D_800A9C70. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A9C70[];
#define D_800A9FB8 (*(StateA *)(D_800A9C70 + 0x348))
#else
extern StateA D_800A9FB8;
#endif

void func_8002585C(void) {
    f32 mtx[4][4];
    Obj *o;
    Obj *r;
#ifdef TARGET_PC
    ModelPart *data;
#else
    u8 *data;
#endif
#ifdef TARGET_PC
    /* PC: the display list is an address, an s32 on the N64. */
    Gfx **model;
#else
    s32 *model;
#endif

    data = D_80085510;
    model = &D_80084E54;
    *model = func_80010314(data, D_80052C7C, D_80052C84, 4);
    r = D_80084B58;
    func_800015B4(r, 3, 0.0f, 0.0f, 0.0f);
    r->child = r + 1;
    o = r->child;
    r = &D_80088F18;
    func_80010E50(mtx, 0.0f, 0.0f, 0.0f);
    func_800015B4(o, 3, 0.0f, 0.0f, 126.0f);
    func_80010688(o, data, *model, 0);
    func_8000161C(o);
    func_80038900(mtx, o->pos, o->pos);
    o->sub->flags |= 0x80;
    o->sub->f24 = 20.0f;
    o->next = o + 1;
    o->parent = o - 1;
    func_80010E50(mtx, 0.0f, 0.0f, 180.0f);
    func_800015B4(o + 1, 3, 0.0f, 0.0f, 126.0f);
    func_80010688(o + 1, data, *model, 0);
    func_8000161C(o + 1);
    func_80038900(mtx, o[1].pos, o[1].pos);
    o[1].sub->flags |= 0x80;
    o[1].sub->f24 = 20.0f;
    D_80089034 = 0;
    D_80089037 = 0;
    o[1].next = NULL;
    o[1].parent = o - 1;
    D_800A9FB8.b0 = 0;
    D_800A9FB8.b3 = -1;
    D_800A9FB8.b2 = -1;
    D_800A9FB8.f1C = 0;
    D_800A9FB8.f10 = 0;
    D_800A9FB8.f14 = 0;
    D_800A9FB8.f18 = 0;
    D_800A9FB8.f4 = 0.0f;
    D_800A9FB8.f8 = 0.0f;
    D_800A9FB8.fC = 0.0f;
    D_8008826E[0] = 0;
    D_800A9FB8.b1 = D_80052909[0];
    D_8008902C = func_80010314(D_80088FF8, D_80052CAC, D_80052CB0, 1);
    func_800015B4(r, 3, 0.0f, 0.0f, 0.0f);
    func_80010688(r, D_80088FF8, D_8008902C, 0);
    func_8000161C(r);
    r->sub->f24 = 70.0f;
    r->sub->flags |= 0x80;
}
