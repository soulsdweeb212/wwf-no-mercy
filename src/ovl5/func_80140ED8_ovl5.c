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

void func_80140D48_ovl5(Obj *);
extern Obj *D_8016CA20;
extern Obj *D_8016CA24[2];
extern Obj *D_8016CA2C;
extern Obj *D_8016CA30;

/* Runs the effects of every object. */
void func_80140ED8_ovl5(void) {
    s32 i;

    for (i = 0; i < 0x50; i++) {
        func_80140D48_ovl5(&D_8016CA20[i]);
    }
    for (i = 0; i < 0x41; i++) {
        func_80140D48_ovl5(&D_8016CA24[0][i]);
        func_80140D48_ovl5(&D_8016CA24[1][i]);
    }
    for (i = 0; i < 0x19; i++) {
        func_80140D48_ovl5(&D_8016CA2C[i]);
    }
    for (i = 0; i < 3; i++) {
        func_80140D48_ovl5(&D_8016CA30[i]);
    }
}
