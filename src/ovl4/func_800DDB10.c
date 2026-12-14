#include "common.h"

#ifdef TARGET_PC /* on PC, port.h's records: their addresses take 8 bytes each */
typedef SceneNode Model;
typedef ModelPart Sprite;
typedef SpritePair Image;
#else
typedef struct Node {
    s32 flags;
} Node;

/* scene object */
typedef struct Model {
    u8 pad0[0x14];
    Node *node;
    u8 pad18[0xDC - 0x18];
} Model;

typedef struct Sprite {
    u8 pad0[0x34];
} Sprite;

typedef struct Image {
    void *picture;
    void *palette;
} Image;
#endif

typedef struct SprParam {
    s16 x;
    s16 y;
    f32 ax;
    f32 ay;
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} SprParam;

typedef struct S800A5FB8 {
    u8 pad0[0x70];
    s32 unk70[4];
} S800A5FB8;

extern u16 D_80047EB0;
extern s32 D_80097EC0;
extern s32 D_800A4038[];
extern S800A5FB8 D_800A5FB8;
extern u16 D_80144B68[4];
extern u16 D_80144B70[4];
extern u16 D_80144B98[20];
extern s8 D_80144BC0[8];
extern s8 D_80144BC8[8];
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Model D_801532E0[5];
#endif
extern Image D_80153730[11];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Model D_80153788;
extern Model D_80153868;
extern Sprite D_80153948[3];
extern Sprite D_801539E8[3];
#endif
extern s16 D_80153A84;
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Model D_80153A88[2];
extern Model D_80153C40[2];
extern Sprite D_80153E00[2][10];
extern Sprite D_80154210[2][10];
#endif
extern s16 D_80154620;
extern s16 D_80154622;
extern s16 D_8015462C;
extern s16 D_8015462E;
extern s16 D_80154630;
extern s16 D_80154632;
extern s16 D_80154634;
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Model D_80154668[4];
#endif
extern Image D_801549D8[4];
extern Image D_801549F8[2];
extern Image D_80154A08[20];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Sprite D_80154AA8[4];
extern Model D_80154B80[4];
#endif
extern Image D_80154EF0;
extern Image D_80154EF8;
extern Image D_80154F00;
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Sprite D_80154F08[4];
extern Sprite D_80154FD8[4];
extern Sprite D_801550A8[4];
#endif
extern Image D_80155178[4];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Model D_80155198[4];
extern Sprite D_80155508[4];
extern Model D_801555D8;
extern Sprite D_801556B8;
extern Model D_801556F0[4];
extern Sprite D_80155A60[4];
#endif
extern Image D_80155B30[4];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Model D_80155B50[4];
extern Sprite D_80155EC0[4];
#endif
extern u8 D_80155F90[];
extern u8 D_80156860[];
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern u8 D_80156880[5][0x410];
#endif
extern Image D_80157CD0[12];
#ifndef TARGET_PC /* on PC, port_decls.h declares them */
extern Model D_80157D30;
extern Sprite D_80157E10;
extern Model D_80157E48;
extern Sprite D_80157F28;
#endif
extern s8 D_80157F5C;
extern s8 D_80157F5D;
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Model D_80157F60[4][3];
#endif
extern s8 D_801589B0[4][3];
extern u16 D_80158E98;
extern s16 D_801594D0;
extern s16 D_801594D4;
extern s32 D_801594D8;
extern s16 D_801594DC;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003C94 and func_8000F944 */
void func_80003C94(s32 *, u16, void *);
void func_8000F944(Image *, s16, s16);
#endif
void func_800DC100(Model *, u32);
void func_800DC260(Sprite *, u16);
void func_800DC3F8(Model *);
void func_800DC6A4(Sprite *, s16, s16, s32);
void func_800DC818(Sprite *, Image *);
void func_800DC85C(Model *, Sprite *, SprParam *);
void func_800DCA68(void);
void func_800DEAB0(void);
void func_800E1830(s16);

void func_800DDB10(u8 men) {
    SprParam p;
#ifndef TARGET_PC /* on PC, func_80003C94 returns its descriptors, which nothing here reads */
    s32 file0[4];
    s32 file1[4];
    s32 file2[4];
    s32 file3[4];
#endif
    u32 i;
    u32 j;
    u16 save = D_80047EB0;
    s16 picture;
    s16 palette;

    D_80047EB0 = 0;
    D_80158E98 = men;
    if (D_80097EC0 & 0x6000) {
        D_80158E98 = 4;
    } else {
        if (D_80097EC0 & 0x28000) {
            D_80158E98 = 3;
        } else if (D_80097EC0 & 0x11000) {
            D_80158E98 = 2;
        }
        if (D_80097EC0 & 0x80000) {
            D_80158E98++;
        }
    }
    if (D_801594D8 == 0) {
        D_801594D4 = 1;
        D_801594DC = 0;
    } else {
        D_801594D4 = 0;
        D_801594DC = 1;
    }
    D_801594D0 = 0;
    D_80153A84 = 0;
    D_80154622 = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            func_800DC100(&D_80157F60[i][j], 0x20);
#ifdef TARGET_PC
            D_80157F60[i][j].work->key |= 0x80;
#else
            D_80157F60[i][j].node->flags |= 0x80;
#endif
            D_801589B0[i][j] = -1;
        }
    }
    for (i = 0; i < 5; i++) {
        func_800DC100(&D_801532E0[i], 0x20);
    }
    for (i = 0; i < 11; i++) {
        func_8000F944(&D_80153730[i], i + 0x2DC, 0x2DB);
    }
    for (i = 0; i < 3; i++) {
        func_800DC260(&D_80153948[i], 2);
        func_800DC6A4(&D_80153948[i], i + 0x2EC, 0x2EB, 0x10);
        func_800DC260(&D_801539E8[i], 2);
        func_800DC6A4(&D_801539E8[i], i + 0x2E8, 0x2E7, 0x10);
    }
    func_800DC3F8(&D_80153868);
    func_800DC3F8(&D_80153788);
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 10; i++) {
            func_800DC260(&D_80153E00[j][i], 2);
            func_800DC6A4(&D_80153E00[j][i], i * 2 + 0x304, i * 2 + 0x303, 0x10);
            func_800DC260(&D_80154210[j][i], 2);
            func_800DC6A4(&D_80154210[j][i], i * 2 + 0x2F0, i * 2 + 0x2EF, 0x10);
        }
        func_800DC3F8(&D_80153C40[j]);
        func_800DC3F8(&D_80153A88[j]);
    }
    D_80154622 = -1;
    D_80154620 = -1;
    D_8015462C = -1;
    D_8015462E = 0;
    D_80154630 = -1;
    D_80154632 = -1;
    D_80154634 = -1;
    for (i = 0; i < 12; i++) {
        func_8000F944(&D_80157CD0[i], i * 2 + 0x442, i * 2 + 0x441);
    }
    func_800DC260(&D_80157F28, 1);
    func_800DC3F8(&D_80157E48);
    func_800DC260(&D_80157E10, 1);
    func_800DC3F8(&D_80157D30);
    D_80157F5C = -1;
    D_80157F5D = 0x6E;
    func_800DC818(&D_80157E10, &D_80157CD0[0]);
    func_800DC818(&D_80157F28, &D_80157CD0[11]);
    for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
        D_801549D8[i].tex = NULL;
        D_801549D8[i].pal = NULL;
#else
        D_801549D8[i].picture = NULL;
        D_801549D8[i].palette = NULL;
#endif
    }
    func_8000F944(&D_801549F8[0], 0x348, 0x33C);
    func_8000F944(&D_801549F8[1], 0x349, 0x33C);
    for (i = 0; i < 20; i++) {
#ifdef TARGET_PC
        D_80154A08[i].tex = NULL;
#else
        D_80154A08[i].picture = NULL;
#endif
        func_8000F944(&D_80154A08[i], 0, D_80144B98[i]);
    }
    func_8000F944(&D_80154EF0, 0x34B, 0x34A);
    func_8000F944(&D_80154EF8, 0x34F, 0x34E);
    func_8000F944(&D_80154F00, 0x351, 0x350);
    if (!(D_80097EC0 & 0x2000000)) {
        for (i = 0; i < 4; i++) {
            func_8000F944(&D_80155178[i], D_80144B68[i] + 1, D_80144B68[i]);
        }
    } else {
        for (i = 0; i < 4; i++) {
            func_8000F944(&D_80155178[i], D_80144B70[i] + 1, D_80144B70[i]);
        }
    }
    func_800DC260(&D_801556B8, 1);
    func_800DC3F8(&D_801555D8);
    func_800DC818(&D_801556B8, &D_80155178[1]);
    p.x = 0x40;
    p.y = 0x18;
    p.ax = 0.0f;
    p.ay = 0.0f;
    p.sx = 2.0f;
    p.sy = 1.0f;
    p.r = 0xFF;
    p.g = 0xFF;
    p.b = 0xFF;
    p.a = 0xFF;
    func_800DC85C(&D_801555D8, &D_801556B8, &p);
    for (i = 0; i < 4; i++) {
        func_800DC260(&D_80154AA8[i], 1);
        picture = 0x348;
        palette = 0x33D;
        if (D_800A4038[i] > 0) {
            if (!(D_80097EC0 & 0x11000)) {
                if (D_80097EC0 & 0xC000) {
                    if (i < 2) {
                        picture = D_80144BC0[D_800A5FB8.unk70[i]] + 0x340;
                    } else {
                        picture = D_80144BC8[D_800A5FB8.unk70[i]] + 0x340;
                    }
                    palette = D_80144B98[D_800A5FB8.unk70[i] * 2];
                } else if (i < 2) {
                    picture = D_80144BC0[D_800A5FB8.unk70[i]] + 0x340;
                    palette = 0x32D;
                } else {
                    picture = D_80144BC8[D_800A5FB8.unk70[i]] + 0x340;
                    palette = 0x331;
                }
            } else if (i == 0) {
                picture = D_80144BC0[D_800A5FB8.unk70[0]] + 0x340;
                palette = 0x32C;
            } else {
                picture = D_80144BC8[D_800A5FB8.unk70[i]] + 0x340;
                palette = 0x330;
            }
        }
        func_8000F944(&D_801549D8[i], picture, palette);
        func_800DC818(&D_80154AA8[i], &D_801549D8[i]);
        func_800DC3F8(&D_80154668[i]);
        func_800DC260(&D_80155A60[i], 1);
        func_800DC3F8(&D_801556F0[i]);
        func_800DC3F8(&D_80154B80[i]);
        func_800DC260(&D_80154F08[i], 0);
        func_800DC818(&D_80154F08[i], &D_80154EF0);
        func_800DC260(&D_80154FD8[i], 0);
        func_800DC818(&D_80154FD8[i], &D_80154EF8);
        func_800DC260(&D_801550A8[i], 0);
        func_800DC818(&D_801550A8[i], &D_80154F00);
        func_800DC3F8(&D_80155198[i]);
        if (!(D_80097EC0 & 0x110000)) {
            func_800DC260(&D_80155508[i], 1);
            if (D_800A4038[i] > 0) {
                func_800DC818(&D_80155508[i], &D_80155178[0]);
            }
        } else {
            func_800DC260(&D_80155508[i], 1);
            func_800DC818(&D_80155508[i], &D_80155178[2]);
        }
    }
#ifdef TARGET_PC
    func_80003C94(0x396, D_80155F90);
    func_80003C94(0x394, D_80156860);
    func_80003C94(0x395, D_80156880[4]);
#else
    func_80003C94(file0, 0x396, D_80155F90);
    func_80003C94(file1, 0x394, D_80156860);
    func_80003C94(file2, 0x395, D_80156880[4]);
#endif
    for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
        func_80003C94(0x395, D_80156880[i]);
#else
        func_80003C94(file3, 0x395, D_80156880[i]);
#endif
#ifdef TARGET_PC
        D_80155B30[i].tex = (u8 *)D_80156880[i];
        D_80155B30[i].pal = (u16 *)D_80156860;
#else
        D_80155B30[i].picture = D_80156880[i];
        D_80155B30[i].palette = D_80156860;
#endif
        func_800DC3F8(&D_80155B50[i]);
        func_800DC260(&D_80155EC0[i], 1);
        func_800DC818(&D_80155EC0[i], &D_80155B30[i]);
    }
    func_800DEAB0();
    func_800DCA68();
    D_80047EB0 = save;
    for (i = 0; i < 4; i++) {
        func_800E1830(i);
    }
}
