#include "common.h"

typedef struct P8 { s32 a, b; } P8;
typedef struct O2 { u32 f0; u8 p[0x20]; f32 f24; } O2;
typedef struct Ob { u8 p[0x14]; O2 *f14; u8 q[0xC4]; } Ob;
typedef struct Q8C { s32 fm4; u8 f0, p1; s8 f2, f3; s32 f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28; u8 pad[0x5C]; } Q8C;
typedef struct B608 { u8 f0; u8 p[0x607]; } B608;
typedef struct V16 { u8 p[16]; } V16;
extern u8 D_80052B84[], D_80052B88[], D_80052B8C[], D_80052B90[], D_80052B94[], D_80052B98[], D_80052B9C[], D_80052BA0[], D_80052BA4[];
extern u8 D_80052BA8[], D_80052BAC[], D_80052BB0[], D_80052BB4[], D_80052BB8[], D_80052BBC[], D_80052BC0[], D_80052BC4[], D_80052BC8[];
extern u8 D_80052BCC[], D_80052BD0[], D_80052BD4[], D_80052BD8[], D_80052BDC[], D_80052BE0[], D_80052BE4[], D_80052BE8[], D_80052BEC[];
extern u8 D_80052BF0[], D_80052BF4[], D_80052BF8[], D_80052BFC[], D_80052C00[], D_80052C04[], D_80052C08[], D_80052C0C[], D_80052C10[];
extern u8 D_80052C14[], D_80052C18[], D_80052C1C[], D_80052C20[], D_80052C24[], D_80052C28[], D_80052C2C[], D_80052C30[], D_80052C34[];
extern u8 D_80052C38[], D_80052C3C[], D_80052C40[], D_80052C44[], D_80052C48[], D_80052C4C[], D_80052C50[], D_80052C54[], D_80052C58[];
extern u8 D_80052C5C[], D_80052C60[], D_80052C64[], D_80052C68[], D_80052C6C[], D_80052C70[], D_80052C74[], D_80052C78[];
extern u8 D_80052C8C[], D_80052C90[], D_80052C94[], D_80052C98[], D_80052C9C[], D_80052CA0[], D_80052CA4[], D_80052CA8[];
extern s32 D_80084DF0, D_80084DF4, D_80084DF8, D_80084DFC, D_80084E00, D_80084E04, D_80084E08, D_80084E0C, D_80084E10, D_80084E14;
extern s32 D_80084E18, D_80084E1C, D_80084E20, D_80084E24, D_80084E28, D_80084E2C, D_80084E30, D_80084E34, D_80084E38, D_80084E3C;
extern s32 D_80084E40, D_80084E44, D_80084E48, D_80084E4C, D_80084E50, D_80084E58, D_80084E5C, D_80084E60, D_80084E64;
extern u8 D_80084E78[], D_80084EE0[], D_80084F48[], D_80084F80[], D_80084FE8[], D_80085020[], D_80085058[], D_80085090[], D_800850C8[];
extern u8 D_80085100[], D_80085138[], D_80085170[], D_800851A8[], D_80085210[], D_80085248[], D_80085280[], D_800852B8[], D_800852F0[];
extern u8 D_80085328[], D_80085360[], D_80085398[], D_800853D0[], D_80085408[], D_80085440[], D_800854A8[], D_800855E0[], D_80085618[];
extern u8 D_80085680[], D_800856B8[];
extern B608 D_80085D20[];
extern u8 D_80088268[], D_800885E8[], D_80088678[], D_800886B8[], D_80088708[], D_80088AB8[], D_80088AD0[];
extern V16 D_80088158[], D_80088ED0[];
extern P8 D_80088198[];
extern s8 D_8008826F[], D_80088F11[];
extern Ob D_80084630[], D_80088278[], D_80088748[];
extern u8 D_80097FD8;
extern u16 D_8009EDB0;
extern Q8C D_800A9C6C[];
void func_800015B4(void *, s32, f32, f32, f32);
void func_8000161C(void *);
void func_8000D514(void *, void *, s32);
void func_8000D688(void *, s32, s32);
void func_8000DDA4(void *);
void func_8000F944(void *, s16, s16);
s32 func_80010314(void *, void *, void *, s32);
void func_80010688(void *, void *, s32, s32);
void func_8001072C(void *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80010800(s32, s32);
void func_8001089C(void *, s32, s32);
void func_80023598(void *, void *, void *, s32);
void func_80023AC4(void *, void *, void *);

/* func_80023E9C - name: setUpEffects()
 *
 * Gets the effects ready before a scene with wrestlers is drawn: the small 3D models and the animated flat pictures
 * that the game draws over the scene (inferred: hit flashes, sparks and the like). It loads and builds; it draws
 * nothing. func_80024AE4 frees what it makes. Callers: overlay 4's match set-up func_800E1980, and overlay 1's
 * func_800DA2EC_ovl1 (the front-end scenes of overlays 2, 3 and 5).
 *
 * Terms:
 *   display list  a list of commands for the graphics chip (draw these triangles, use this texture). The game builds
 *                 them ahead of time and calls them each frame.
 *   model part    a 0x34-byte record of one small mesh: its vertices, its lists and its texture (func_8000C398.c).
 *   object        a 0xDC-byte scene node (initSceneNode, func_800015B4) with a position and matrices; its work block
 *                 (+0x14) is the mesh that the renderer draws.
 *   effect slot   one of 7 records at D_800A9C70 that play one effect sprite's frames (func_8002365C).
 *   D_80097FD8    which part of the game runs: 0 menus, 1 match, 2 create-a-wrestler, 3 opening (func_80026888).
 *
 * In order:
 *   1. Builds the effect models: 25 calls of loadModelGroup (func_80010314), 29 in create-a-wrestler and the opening
 *      (D_80097FD8 2 or 3). Each gives one display list for a group of one or two model parts, kept in the table
 *      D_80084DF0 to D_80084E64. In a match with bit 0x1000 of D_8009EDB0 set, 12 of them take their meshes from a
 *      second list (the same textures); what that bit means is not known.
 *   2. Makes the four corners D_80088158 of the effect sprites' square (setFlatVertex, func_8001072C): 80 units wide
 *      around the origin, texture coordinates from about 0.5 to 31.5 texels, colour black and opaque.
 *   3. Loads the 26 effect pictures D_80088198 (loadTexturePair, func_8000F944): picture i is the texture 0x10AF + i
 *      with the palette 0x10A2 + i, and from picture 12 on all share the palette 0x10AE. Each palette becomes an IA16
 *      palette made from its green channel (paletteToIA16, func_80010800), so that a picture can be given any colour
 *      when it is drawn.
 *   4. Makes 6 objects D_80084630 that draw the first effect model (D_80084DF0) and puts them on the draw list. Then
 *      clears the 7 effect slots (D_800A9C6C[i], which starts 4 bytes before D_800A9C70), the frame counter of each
 *      slot's display lists (D_80085D20[i], +0x600 of D_80085720[i]) and D_80088268[i].
 *   5. Four times (inferred: one per wrestler): a vertex ring D_800885E8 (makeVertexRing, func_8000DDA4), a pool
 *      D_80088708 of 36 vertices and 22 commands (makeModelPool, func_8001089C), the mesh 0x1C from that pool into
 *      D_80088678 (loadPooledMesh, func_8000D514), and the texture 0x28 with the palette 0x27 as the material
 *      D_800886B8 (makeTextureMaterial, func_8000D688).
 *   6. Makes 4 objects D_80088278 that draw the effect model D_80084E48 and puts them on the draw list;
 *      D_8008826F[2 * i] gets -1.
 *   7. Makes a second square D_80088ED0 (56 by 52 units), loads two more pictures into D_80088AB8 (textures 0x10E9 and
 *      0x10EB, palettes 0x10E8 and 0x10EA) and writes a display list for each, D_80088AD0 and 0x200 bytes on
 *      (writeSpriteSquareList, func_80023AC4).
 *   8. Makes 4 objects D_80088748 that draw that square with the first of those lists (attachVertexList,
 *      func_80023598) and puts them on the draw list; their work block's +0x24 gets -2000.0 (what it means is not
 *      worked out), and D_80088F11[2 * i] gets -1.
 *
 * Worth knowing:
 *   - Every object here gets bit 7 of its work block's key (+0x00). The renderer draws meshes that share a key
 *     together (func_800028B4), so this likely keeps the effects in a group of their own (inferred).
 *   - The test before step 4's objects changes nothing: the limit is 6, or 0x1E in the opening, and index 6 is
 *     skipped either way, so objects 0 to 5 are made in every part of the game.
 *   - The table slot D_80084E54 is not filled here; func_80025B4C uses it.
 */
void func_80023E9C(void) {
    u32 i;
    u32 lim;
    s32 k;
    V16 *p, *base;
    Ob *o;

    if ((D_8009EDB0 & 0x1000) && D_80097FD8 == 1) {
        D_80084DF0 = func_80010314(D_80084E78, D_80052B88, D_80052B8C, 2);
        D_80084DF4 = func_80010314(D_80084EE0, D_80052B94, D_80052B98, 2);
        D_80084DF8 = func_80010314(D_80084F48, D_80052BA0, D_80052BA4, 1);
        D_80084DFC = func_80010314(D_80084F80, D_80052BAC, D_80052BB0, 2);
        D_80084E00 = func_80010314(D_80084FE8, D_80052BB8, D_80052BBC, 1);
        D_80084E04 = func_80010314(D_80085020, D_80052BC4, D_80052BC8, 1);
        D_80084E08 = func_80010314(D_80085058, D_80052BD0, D_80052BD4, 1);
        D_80084E0C = func_80010314(D_80085090, D_80052BDC, D_80052BE0, 1);
        D_80084E10 = func_80010314(D_800850C8, D_80052BE8, D_80052BEC, 1);
        D_80084E14 = func_80010314(D_80085100, D_80052BF4, D_80052BF8, 1);
        D_80084E18 = func_80010314(D_80085138, D_80052C00, D_80052C04, 1);
        D_80084E44 = func_80010314(D_80085398, D_80052C5C, D_80052C60, 1);
    } else {
        D_80084DF0 = func_80010314(D_80084E78, D_80052B84, D_80052B8C, 2);
        D_80084DF4 = func_80010314(D_80084EE0, D_80052B90, D_80052B98, 2);
        D_80084DF8 = func_80010314(D_80084F48, D_80052B9C, D_80052BA4, 1);
        D_80084DFC = func_80010314(D_80084F80, D_80052BA8, D_80052BB0, 2);
        D_80084E00 = func_80010314(D_80084FE8, D_80052BB4, D_80052BBC, 1);
        D_80084E04 = func_80010314(D_80085020, D_80052BC0, D_80052BC8, 1);
        D_80084E08 = func_80010314(D_80085058, D_80052BCC, D_80052BD4, 1);
        D_80084E0C = func_80010314(D_80085090, D_80052BD8, D_80052BE0, 1);
        D_80084E10 = func_80010314(D_800850C8, D_80052BE4, D_80052BEC, 1);
        D_80084E14 = func_80010314(D_80085100, D_80052BF0, D_80052BF8, 1);
        D_80084E18 = func_80010314(D_80085138, D_80052BFC, D_80052C04, 1);
        D_80084E44 = func_80010314(D_80085398, D_80052C58, D_80052C60, 1);
    }
    D_80084E1C = func_80010314(D_80085170, D_80052C08, D_80052C0C, 1);
    D_80084E20 = func_80010314(D_800851A8, D_80052C10, D_80052C14, 2);
    D_80084E24 = func_80010314(D_80085210, D_80052C18, D_80052C1C, 1);
    D_80084E2C = func_80010314(D_80085280, D_80052C28, D_80052C2C, 1);
    D_80084E30 = func_80010314(D_800852B8, D_80052C30, D_80052C34, 1);
    D_80084E34 = func_80010314(D_800852F0, D_80052C38, D_80052C3C, 1);
    D_80084E38 = func_80010314(D_80085328, D_80052C40, D_80052C44, 1);
    D_80084E3C = func_80010314(D_800853D0, D_80052C48, D_80052C4C, 1);
    D_80084E40 = func_80010314(D_80085360, D_80052C50, D_80052C54, 1);
    D_80084E28 = func_80010314(D_80085248, D_80052C20, D_80052C24, 1);
    D_80084E48 = func_80010314(D_80085408, D_80052C64, D_80052C68, 1);
    D_80084E50 = func_80010314(D_800854A8, D_80052C74, D_80052C78, 2);
    D_80084E4C = func_80010314(D_80085440, D_80052C6C, D_80052C70, 2);
    if ((u32)(D_80097FD8 - 2) < 2) {
        D_80084E58 = func_80010314(D_800855E0, D_80052C8C, D_80052C90, 1);
        D_80084E5C = func_80010314(D_80085618, D_80052C94, D_80052C98, 2);
        D_80084E60 = func_80010314(D_80085680, D_80052C9C, D_80052CA0, 1);
        D_80084E64 = func_80010314(D_800856B8, D_80052CA4, D_80052CA8, 2);
    }
    p = D_80088158;
    func_8001072C(p++, -0x28, -0x28, 0x10, 0x3F0, 0, 0, 0, 0xFF);
    func_8001072C(p++, 0x28, -0x28, 0x3EF, 0x3F0, 0, 0, 0, 0xFF);
    func_8001072C(p++, -0x28, 0x28, 0x10, 0xF, 0, 0, 0, 0xFF);
    func_8001072C(p, 0x28, 0x28, 0x3EF, 0xF, 0, 0, 0, 0xFF);
    for (i = 0; i < 0x1A; i++) {
        if (i < 0xC) func_8000F944(&D_80088198[i], 0x10AF + i, 0x10A2 + i);
        else func_8000F944(&D_80088198[i], 0x10AF + i, 0x10AE);
        func_80010800(D_80088198[i].b, 1);
    }
    lim = ((D_80097FD8 == 3) ? 0x1E : 0) | 6;
    for (i = 0; i < 7; i++) {
        if (i < lim) {
            if (i != 6) {
                o = &D_80084630[i];
                func_800015B4(o, 3, 0.0f, 0.0f, 0.0f);
                func_80010688(o, D_80084E78, D_80084DF0, 0);
                func_8000161C(o);
                o->f14->f0 |= 0x80;
            }
        }
        D_800A9C6C[i].f0 = 0;
        D_800A9C6C[i].f3 = -1;
        D_800A9C6C[i].f2 = -1;
        D_800A9C6C[i].f10 = 0;
        D_800A9C6C[i].f14 = 0;
        D_800A9C6C[i].f18 = 0;
        D_800A9C6C[i].f4 = 0;
        D_800A9C6C[i].f8 = 0;
        D_800A9C6C[i].fC = 0;
        D_800A9C6C[i].f20 = 0;
        D_800A9C6C[i].f24 = 0;
        D_800A9C6C[i].f28 = 0;
        D_80085D20[i].f0 = 0;
        D_80088268[i] = 0;
    }
    for (i = 0; i < 4; i++) func_8000DDA4(D_800885E8 + i * 0x24);
    for (i = 0; i < 4; i++) {
        func_8001089C(D_80088708 + i * 0x10, 0x24, 0x16);
        func_8000D514(D_80088678 + i * 0x10, D_80088708 + i * 0x10, 0x1C);
    }
    for (i = 0; i < 4; i++) func_8000D688(D_800886B8 + i * 0x14, 0x28, 0x27);
    for (i = 0; i < 4; i++) {
        o = &D_80088278[i];
        func_800015B4(o, 3, 0.0f, 0.0f, 0.0f);
        func_80010688(o, D_80085408, D_80084E48, 0);
        func_8000161C(o);
        o->f14->f0 |= 0x80;
        k = i * 2;
        D_8008826F[k] = -1;
    }
    p = D_80088ED0;
    base = p;
    func_8001072C(p++, -0x1C, -0x1A, 7, 0x1E7, 0, 0, 0, 0xFF);
    func_8001072C(p++, 0x1C, -0x1A, 0x1E7, 0x1E7, 0, 0, 0, 0xFF);
    func_8001072C(p++, -0x1C, 0x1A, 7, 7, 0, 0, 0, 0xFF);
    func_8001072C(p, 0x1C, 0x1A, 0x1E7, 7, 0, 0, 0, 0xFF);
    func_8000F944(D_80088AB8, 0x10E9, 0x10E8);
    func_8000F944(D_80088AB8 + 8, 0x10EB, 0x10EA);
    func_80023AC4(D_80088AB8, D_80088AD0, base);
    func_80023AC4(D_80088AB8 + 8, D_80088AD0 + 0x200, base);
    for (i = 0; i < 4; i++) {
        o = &D_80088748[i];
        func_800015B4(o, 3, 0.0f, 0.0f, 0.0f);
        func_80023598(o, D_80088ED0, D_80088AD0, 4);
        func_8000161C(o);
        o->f14->f0 |= 0x80;
        o->f14->f24 = -2000.0f;
        k = i * 2;
        D_80088F11[k] = -1;
    }
}
