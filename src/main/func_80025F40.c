#include "common.h"

typedef struct Vec3f { f32 x, y, z; } Vec3f;
typedef struct Item {
    s8 unk0, count, owner, kind;
    Vec3f pos;
    s32 rx, ry, rz, rw;
    Vec3f mid;
    Vec3f pts[8];
} Item; /* 0x8C */
#ifdef TARGET_PC
/* PC: the records are port.h's SceneNode and WorkBlock, whose fields have other names than here. */
typedef SceneNode Obj;
#define sub work
#define pal unk18
#define mtx local
#define flags key
#else
typedef struct Sub { s32 flags; } Sub;
typedef struct Obj {
    char pad0[0x14];
    Sub *sub;
    u8 pal;
    char pad19[3];
    f32 mtx[4][4];
    f32 world[4][4];
    char pad9C[0xDC - 0x9C];
} Obj; /* 0xDC */
typedef struct Wrestler { Obj part[28]; } Wrestler; /* 0x1810 */
#endif
typedef struct Motion { char pad0[0x58]; Vec3f pos; char pad64[0xB24 - 0x64]; } Motion;
typedef struct Hold { s8 who, part; } Hold;
typedef struct Flash { u8 frame; s8 on; } Flash;

extern s8 D_80052914[][8], D_800529E4[][8], D_80052AB4[][8];
#ifndef TARGET_PC /* on PC, port_decls.h declares these */
extern Obj D_80084630[], D_80088278[], D_80088748[], D_80088F18;
#endif
extern Hold D_8008826F[];
#ifdef TARGET_PC
/* PC: D_80088AD0 holds two display lists, whose commands have 8 bytes on the N64 and 16 here. */
extern Gfx D_80088AD0[2][0x40];
extern u8 D_80088ED0[];
#else
extern u8 D_80088AD0[], D_80088ED0[];
#endif
extern Flash D_80088F10[];
extern u8 D_80089037;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0 */
extern Wrestler D_80091CC0[];
#endif
extern s32 D_80097EC0;
extern s16 D_800A8968;
#ifdef TARGET_PC
/* PC: D_800A11A8 is inside the object at D_800A1130. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A11A8 ((Motion *)(D_800A1130 + 0x78))
#else
extern Motion D_800A11A8[];
#endif
extern Item D_800A9C70[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80001E08 */
void func_80001E08(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
#endif
void func_80002268(void *);
f32 func_8000567C(f32);
void func_8000E670(f32 *, f32 *, f32 *);
void func_80010E50(f32 (*)[4], f32, f32, f32);
void func_80010FC4(void *, f32, f32, f32);
void func_80010FD4(void *, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001195C */
s32 func_8001195C(s16);
#endif
s16 func_800147DC(f32, f32);
s16 func_8001EB04(void);
s32 func_80023234(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80023598 */
void func_80023598(void *, void *, void *, s32);
#endif
void func_8002365C(s16);
void func_800256D8(void);
void func_80025EA4(s16, s16);
void func_80034B50(f32 (*)[4], f32, f32, f32, f32);
void func_80038A00(void *, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
#endif

void func_80025F40(void) {
    f32 rot[4][4];
    f32 ang[4][4];
    f32 x, y, z;
    u32 i, j;
    Obj *o;
    f32 *t;
    s16 side;

    func_8000E670(&x, &y, &z);
    for (i = 0; i < 7; i++) {
        if (D_800A9C70[i].kind != -1) {
            o = &D_80084630[i];
            if (D_800A9C70[i].kind < 0x1F) {
                func_80010E50(ang, D_800A9C70[i].rx * (360.0 / 4096), D_800A9C70[i].ry * (360.0 / 4096),
                              D_800A9C70[i].rz * (360.0 / 4096));
                func_80010FD4(rot, D_800A9C70[i].rw * (360.0 / 4096));
                func_80001E08(ang, rot, o->mtx);
                func_80010FC4(o->mtx, D_800A9C70[i].pos.x, D_800A9C70[i].pos.y, D_800A9C70[i].pos.z);
            } else {
                func_8002365C(i);
                func_80034B50(o->mtx, 0.0f, D_800A9C70[i].pos.x - x, D_800A9C70[i].pos.y - y, D_800A9C70[i].pos.z - z);
                func_80010FC4(o->mtx, D_800A9C70[i].pos.x, D_800A9C70[i].pos.y, D_800A9C70[i].pos.z);
            }
            if (i == 6 && D_80089037 != 0) {
                func_800256D8();
            }
            func_80002268(o);
            if (D_800A9C70[i].kind != -1) {
                for (j = 0; j < D_800A9C70[i].count; j++) {
                    t = &D_800A9C70[i].pts[j].x;
                    func_80038B20(o->world, D_80052914[D_800A9C70[i].kind][j], D_800529E4[D_800A9C70[i].kind][j],
                                  D_80052AB4[D_800A9C70[i].kind][j], t, t + 1, t + 2);
                }
            }
            t = &D_800A9C70[i].mid.x;
            func_80038B20(o->world, 0.0f, 0.0f, 0.0f, t, t + 1, t + 2);
            if (D_800A9C70[i].owner >= 0) {
#ifdef TARGET_PC
                o->unk18 = D_80091CC0[D_800A9C70[i].owner][17].unk18;
#else
                o->pal = D_80091CC0[D_800A9C70[i].owner].part[17].pal;
#endif
            } else {
                x = t[0];
                y = t[1];
                z = t[2];
                if (D_800A8968 >= 10 || (y >= 90.0 && func_8000567C(x) < 230.0f && func_8000567C(z) < 230.0f)) {
                    o->pal = 4;
                } else {
                    side = 0;
                    if (x + z < 0.0) side = 2;
                    side |= x - z < 0.0;
                    if (y >= 90.0 && func_800147DC(x, z) != 0) {
                        if (func_80023234(side) == 0) {
                            o->pal = 1;
                        } else {
                            o->pal = 2;
                        }
                    } else {
                        o->pal = func_80023234(side);
                    }
                }
            }
            if (i == 6) {
                o[1].pal = o->pal;
                o[2].pal = o->pal;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_8008826F[i].who != -1) {
            o = &D_80088278[i];
#ifdef TARGET_PC
            o->unk18 = D_80091CC0[D_8008826F[i].who][D_8008826F[i].part].unk18;
#else
            o->pal = D_80091CC0[D_8008826F[i].who].part[D_8008826F[i].part].pal;
#endif
            func_80002268(o);
        }
    }
    func_8000E670(&x, &y, &z);
    for (i = 0; i < 4; i++) {
        if (func_8001195C(i) == 0x4406) {
            func_80025EA4(i, 0);
        } else {
            func_80025EA4(i, -1);
        }
        if (D_80088F10[i].on != -1) {
            o = &D_80088748[i];
#ifdef TARGET_PC
            o->unk18 = D_80091CC0[i][1].unk18;
#else
            o->pal = D_80091CC0[i].part[1].pal;
#endif
#ifdef TARGET_PC
            func_80023598(o, D_80088ED0, D_80088AD0[(D_80088F10[i].frame >> 1) & 1], 4);
#else
            func_80023598(o, D_80088ED0, &D_80088AD0[(D_80088F10[i].frame << 8) & 0x200], 4);
#endif
            func_80034B50(o->mtx, 0.0f, -D_800A11A8[i].pos.x - x, D_800A11A8[i].pos.y - y, D_800A11A8[i].pos.z - z);
            func_80010FC4(o->mtx, -D_800A11A8[i].pos.x, D_800A11A8[i].pos.y, D_800A11A8[i].pos.z);
            func_80002268(o);
            D_80088F10[i].frame++;
        }
    }
    if (D_80097EC0 & 0x100000) {
        if (func_8001EB04() != 0) {
            func_80038A00(D_80088F18.mtx, 1.25f, 1.0f, 1.25f);
            func_80010FC4(D_80088F18.mtx, D_800A9C70[3].pos.x, 90.0f, D_800A9C70[3].pos.z);
            D_80088F18.sub->flags &= ~0x80;
        } else {
            D_80088F18.sub->flags |= 0x80;
        }
        func_80002268(&D_80088F18);
    }
}
