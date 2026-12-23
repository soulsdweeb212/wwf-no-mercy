#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#ifdef TARGET_PC
/* PC: the objects are port_decls.h's LayerObjects, and their pictures port.h's SpritePairs. */
typedef SpritePair Image;
typedef LayerObject Obj;
#else
typedef struct {
    s32 unk0;
    s32 unk4;
} Image;

/* A 2D object (0x13C bytes) of the menus' scene. */
typedef struct Obj {
    struct Obj *unk0;
    struct Obj *unk4;
    u8 unk8[0xC];
    Vtx *unk14;
    Gfx *unk18;
    u8 *unk1C;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    s8 unk23;
    u8 pad24[0x80];
    f32 unkA4[4][4];
    Image unkE4;
    f32 unkEC;
    f32 unkF0;
    f32 unkF4;
    f32 unkF8;
    f32 unkFC;
    f32 unk100;
    s32 unk104;
    u8 pad108[0x30];
    u8 unk138;
    u8 pad139[3];
} Obj;
#endif

#define GW(pkt, a, b) \
    { \
        Gfx *_g = (Gfx *)(pkt); \
        _g->w0 = (u32)(a); \
        _g->w1 = (u32)(b); \
    }
#define gDPPipeSync(pkt) GW(pkt, 0xE7000000, 0)
#define gSPEndDisplayList(pkt) GW(pkt, 0xDF000000, 0)

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
void *func_800007D4(s32);
#endif
u32 func_80034AE0(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#endif
void func_80141E98_ovl5(f32 (*)[4], f32, f32, f32, f32, f32);
extern f32 D_8016CA38[4][4];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8016CA78 */
extern Obj D_8016CA78;
#endif

#ifdef TARGET_PC
/* PC: a whole version: the object is a LayerObject (port_decls.h), its fields by name, and the vertices' command
 * takes their address whole (port.h's port_dl_write_addr). */
void func_801404F4_ovl5(void) {
    f32 m[4][4];
    s32 i;
    Gfx *dl;
    Vtx *corners;
    Obj *object = &D_8016CA78;

    object->node.unk18 = 0x80;
    dl = object->node.dl;
    gSPEndDisplayList(dl++);
    object->node.unk1B = 3;
    object->node.vtx = func_800007D4(0x30);
    object->node.unk19 = 1;
    object->x = -10.0f;
    object->y = -10.0f;
    object->angle = 0.0f;
    object->scaleX = 1.0f;
    object->scaleY = 1.0f;
    func_80141E98_ovl5(m, object->x, object->y, object->angle, object->scaleX, object->scaleY);
    func_80001E08(m, D_8016CA38, object->node.unk9C);
    corners = object->node.vtx;
    for (i = 0; i < 3; i++) {
        corners[i].x = 0;
        corners[i].y = 0;
        corners[i].z = 0;
        corners[i].flag = 0;
        corners[i].s = 0;
        corners[i].t = 0;
        corners[i].r = 0;
        corners[i].g = 0;
        corners[i].b = 0;
        corners[i].a = 0;
    }
    dl = object->node.dl;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFCFFFFFF, 0xFFFE793C);
    GW(dl++, 0xE200001C, 0x00504240);
    port_dl_write_addr(dl++, 0x01003006, corners); /* G_VTX: the three vertices */
    GW(dl++, 0x05000204, 0);
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
    object->node.unk18 = 0;
}
#else
/* Sets up the single object D_8016CA78 at (-10, -10): one triangle with all vertices zero. */
void func_801404F4_ovl5(void) {
    f32 m[4][4];
    s32 i;
    Gfx *dl;
    Obj *p = &D_8016CA78;

    p->unk20 = 0x80;
    dl = p->unk18;
    gSPEndDisplayList(dl++);
    p->unk23 = 3;
    p->unk14 = func_800007D4(0x30);
    p->unk21 = 1;
    p->unkEC = -10.0f;
    p->unkF0 = -10.0f;
    p->unkF4 = 0.0f;
    p->unkF8 = 1.0f;
    p->unkFC = 1.0f;
    func_80141E98_ovl5(m, p->unkEC, p->unkF0, p->unkF4, p->unkF8, p->unkFC);
    func_80001E08(m, D_8016CA38, p->unkA4);
    for (i = 0; i < 3; i++) {
        p->unk14[i].x = 0;
        p->unk14[i].y = 0;
        p->unk14[i].z = 0;
        p->unk14[i].flag = 0;
        p->unk14[i].s = 0;
        p->unk14[i].t = 0;
        p->unk14[i].r = 0;
        p->unk14[i].g = 0;
        p->unk14[i].b = 0;
        p->unk14[i].a = 0;
    }
    dl = p->unk18;
    GW(dl++, 0xE3000A01, 0);
    GW(dl++, 0xFCFFFFFF, 0xFFFE793C);
    GW(dl++, 0xE200001C, 0x00504240);
    GW(dl++, 0x01003006, func_80034AE0(p->unk14));
    GW(dl++, 0x05000204, 0);
    gDPPipeSync(dl++);
    gSPEndDisplayList(dl++);
    p->unk20 = 0;
}
#endif
