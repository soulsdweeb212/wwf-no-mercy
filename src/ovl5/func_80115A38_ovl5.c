#include "common.h"

#ifdef TARGET_PC
/* PC: a place is port_decls.h's Ovl5Place, the record of D_801477D0's table. */
typedef Ovl5Place Place;
#else
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 angle;
} Place;
#endif

typedef struct { s8 b[0x3F]; } Parts;

typedef struct {
    char pad0[0x254];
    Place unk254;
    char pad264[0x4B];
    Parts parts;
} Man;

#ifdef TARGET_PC
/* PC: a page row of the scene is port_decls.h's Ovl5Page. */
typedef Ovl5Page Entry;
#else
typedef struct {
    s32 unk0;
    s32 unk4;
} Entry;
#endif

#ifdef TARGET_PC
/* PC: the fields of the scene (port_decls.h's Ovl5Scene) that this file uses, where Ovl5Scene has them:
 * its page rows and pointers are larger on the PC. */
typedef struct {
    char pad0[0x18];    /* N64 +0x000 */
    Entry *unk18;       /* N64 +0x018 */
    char pad1C[0x4CE];  /* N64 +0x01C */
    Parts unk2B6;       /* N64 +0x2B6 */
    char pad2F5[0x1CB]; /* N64 +0x2F5 */
    Man *unk4BC;        /* N64 +0x4BC */
    s32 *unk4C0;        /* N64 +0x4C0 */
    s32 unk4C4;         /* N64 +0x4C4 */
} Scene;
_Static_assert(offsetof(Scene, unk18) == OVL5_SCENE_PC_OFFSET(0x18) &&
                   offsetof(Scene, unk2B6) == OVL5_SCENE_PC_OFFSET(0x2B6) &&
                   offsetof(Scene, unk4BC) == OVL5_SCENE_PC_OFFSET(0x4BC) &&
                   offsetof(Scene, unk4C0) == OVL5_SCENE_PC_OFFSET(0x4C0) &&
                   offsetof(Scene, unk4C4) == OVL5_SCENE_PC_OFFSET(0x4C4),
               "Scene follows Ovl5Scene");
#else
typedef struct {
    char pad0[0x18];
    Entry *unk18;
    char pad1C[0x29A];
    Parts unk2B6;
    char pad2F5[0x1C7];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4;
} Scene;
#endif

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
typedef struct { s32 v[23]; } PartMap;
typedef struct { char *v[23]; } Names;
typedef struct { u32 v[4]; } Colors;

s32 func_80036AD0(char *, char *, ...);
void func_8011D1A4_ovl5(s32, s32, s32, s32);
void func_8011BE74_ovl5(s32, s32, u8 *);
void func_801159A8_ovl5(s32 *, s32 *);
u8 func_8011CB7C_ovl5(Scene *, s32, s32, s32, s32, s32);
void func_8011C858_ovl5(s32, s32, s32, u8);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013B0D8_ovl5 */
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
#endif
void func_8013BB54_ovl5(s32, s32, s32, s32, s32, s32, u32 *, s32, s32);
void func_8013E30C_ovl5(s32, s32, s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5();
#endif
extern u8 *D_801472C8[];
extern u8 *D_80147378[];
extern u8 *D_8014741C[];
extern s32 D_8014748C[][5];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_801477D0, an Ovl5PlaceTable */
extern Place D_801477D0[];
#endif
extern char D_8014BDC4[];      /* "%s" */
extern char D_8014C4F0[];      /* "Decision" */
extern Names D_8014C74C;       /* "Body", "Head", "Face" .. */
extern PartMap D_8014C7A8;     /* part number of each setting */
extern Colors D_8014C804;      /* four times 0x00FFFFFF */
extern char D_8014C814[];      /* "Brightness" */
extern s32 D_80150310;
extern s32 D_80150314;
extern s32 D_80150318;
extern s32 D_8015031C;
extern s32 D_8015041C;
extern s32 D_80150420;
extern s32 D_80150424;
extern s32 D_8015042C[2];
extern s32 D_80150434[2];
extern u8 D_8015043C;
extern s32 D_80150440;
extern s32 D_80150444;
extern u8 D_80150449;
extern u8 *D_8015044C;
extern u8 *D_80150450;
extern u8 *D_80150454;
extern s32 D_8016DA2C;

void func_80115A38_ovl5(Scene *arg0) {
    Arg a;
    u8 item[0x20];
    char text[0x20];
    Names names = D_8014C74C;
    PartMap map = D_8014C7A8;
    Colors colors = D_8014C804;
    s32 x;
    s32 y;
    s32 i;
    s32 n;
    s32 kind;
    s32 part;

    arg0->unk2B6 = arg0->unk4BC->parts;
    func_8011D1A4_ovl5(0, 50, 320, 157);
    func_8011BE74_ovl5(12, arg0->unk4BC->parts.b[6], item);
    D_8015044C = D_801472C8[item[2] & 0xF];
    func_8011BE74_ovl5(11, arg0->unk4BC->parts.b[3], item);
    D_80150450 = D_80147378[item[2] & 0xF];
    func_8011BE74_ovl5(19, arg0->unk4BC->parts.b[9], item);
    D_80150454 = D_8014741C[item[2] & 0xF];
    func_8011BE74_ovl5(4, arg0->unk4BC->parts.b[0], item);
    D_8015041C = item[1];
    D_80150420 = D_8015031C - 4;
    func_801409D4_ovl5(1, D_80150420, 0x10, 2, 0, 1);
    a.n = 5;
    a.x = 80.0f;
    a.y = 70.0f;
#ifdef TARGET_PC
    /* PC: func_801409D4_ovl5 takes its two values as pointer-wide integers (port_decls.h), so
     * the addresses pass whole. */
    func_801409D4_ovl5(1, D_80150420, 0xB, (intptr_t)&a, 0, 0);
#else
    func_801409D4_ovl5(1, D_80150420, 0xB, &a, 0, 0);
#endif
    D_80150310 = 0x12;
    D_80150314 = 0x11;
    D_8015042C[0] = -1;
    D_8015042C[1] = -1;
    D_80150434[0] = -1;
    D_80150434[1] = -1;
    D_80150440 = -1;
    D_80150444 = -1;
    x = 80;
    y = 85;
    n = 0;
    for (i = 0; i < 5; i++) {
        kind = D_8014748C[D_80150420][i];
        switch (kind) {
        case -1:
            break;
        case 0x1E:
#ifdef TARGET_PC
            /* PC: func_8013B0D8_ovl5 takes the text as a u8 * (port_decls.h); these are chars. */
            func_8013B0D8_ovl5(1, i + 0x12, x - 18, y, 10, 12, (u8 *)D_8014C4F0, 5, 0, 0, 64, 16, 0x4A24, 0x4A23, -1, -1);
#else
            func_8013B0D8_ovl5(1, i + 0x12, x - 18, y, 10, 12, D_8014C4F0, 5, 0, 0, 64, 16, 0x4A24, 0x4A23, -1, -1);
#endif
            func_801409D4_ovl5(1, i + 0x12, 0x10, 10, 0, 0);
            D_80150314++;
            break;
        case 0x1B:
            func_801390A8_ovl5(1, i + 0x12, x, y, 100, 16, 0x4A14, 0x4A13, -1, -1, 0);
            func_8013E30C_ovl5(1, 0x1C, x, y, 8, i + 0x12, -1);
            D_80150440 = i + 0x12;
            D_80150314++;
            break;
        case 0x1C:
            func_801390A8_ovl5(1, i + 0x12, x, y, 100, 16, 0x4A14, 0x4A13, -1, -1, 0);
            func_8013E30C_ovl5(1, 0x1C, x, y, 12, i + 0x12, -1);
            D_80150440 = i + 0x12;
            D_80150314++;
            break;
        case 0x1D:
            func_801390A8_ovl5(1, i + 0x12, x, y, 100, 16, 0x4A14, 0x4A13, -1, -1, 0);
            func_8013E30C_ovl5(1, 0x1D, x, y, 12, i + 0x12, -1);
            D_80150444 = i + 0x12;
            D_80150314++;
            break;
        default:
#ifdef TARGET_PC
            /* PC: the text as a u8 *, as above. */
            func_8013B0D8_ovl5(1, i + 0x12, x - 10, y, 8, 12, (u8 *)names.v[kind - 4], 5, 0, 1, 80, 10, 0x4A12, 0x4A11, -1, -1);
#else
            func_8013B0D8_ovl5(1, i + 0x12, x - 10, y, 8, 12, names.v[kind - 4], 5, 0, 1, 80, 10, 0x4A12, 0x4A11, -1, -1);
#endif
            func_801409D4_ovl5(1, i + 0x12, 0x10, 10, 0, 0);
            part = arg0->unk4BC->parts.b[map.v[kind - 4] * 3];
            switch (kind) {
            case 4:
            case 21:
                D_8015042C[0] = arg0->unk4BC->parts.b[map.v[kind - 4] * 3 + 1];
                break;
            case 10:
            case 14:
            case 15:
            case 23:
            case 25:
                D_8015042C[0] = arg0->unk4BC->parts.b[map.v[kind - 4] * 3 + 1];
                func_801159A8_ovl5(&D_8015042C[0], &D_80150434[0]);
                break;
            case 24:
            case 26:
                D_8015042C[1] = arg0->unk4BC->parts.b[map.v[kind - 4] * 3 + 1];
                func_801159A8_ovl5(&D_8015042C[1], &D_80150434[1]);
                break;
            case 11:
            case 12:
            case 18:
            case 19:
                D_8015042C[0] = arg0->unk4BC->parts.b[map.v[kind - 4] * 3 + 1];
                D_8015042C[1] = arg0->unk4BC->parts.b[map.v[kind - 4] * 3 + 2];
                func_801159A8_ovl5(&D_8015042C[0], &D_80150434[0]);
                func_801159A8_ovl5(&D_8015042C[1], &D_80150434[1]);
                break;
            }
            func_8011BE74_ovl5(kind, part, item);
            func_80036AD0(text, D_8014BDC4, item + 3);
#ifdef TARGET_PC
            /* PC: the text as a u8 *, as above. */
            func_8013B0D8_ovl5(1, n + 0x17, x + 80, y, 10, 12, (u8 *)text, 5, 0, 1, 80, 10, 0x4A10, 0x4A0F, i + 0x12, -1);
#else
            func_8013B0D8_ovl5(1, n + 0x17, x + 80, y, 10, 12, text, 5, 0, 1, 80, 10, 0x4A10, 0x4A0F, i + 0x12, -1);
#endif
            func_801409D4_ovl5(1, n + 0x17, 0x10, 10, 0, 0);
            n++;
            D_80150314++;
            break;
        }
        y += 20;
    }
    D_80150318 = D_80150314 - D_80150310 + 1;
    func_8013BB54_ovl5(1, 0x1E, 0, 0, 9, 13, colors.v, -1, -1);
    func_8013BB54_ovl5(1, 0x1F, 0, 0, 9, 13, colors.v, -1, -1);
    D_8015043C = func_8011CB7C_ovl5(arg0, D_8015031C, D_80150434[0], D_80150434[1], D_80150440, D_80150444);
    func_8011C858_ovl5(D_8015031C, D_8015042C[0], D_8015042C[1], D_8015043C);
    a.x = 70.0f;
    a.y = 85.0f;
    func_801390A8_ovl5(0, 0xA, a.x, a.y, 120, 26, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 0xA, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 5, 100, 0);
    func_801390A8_ovl5(1, 0x20, 240, 218, 16, 16, 0x49E8, 0x49E7, -1, -1, 0);
    func_801409D4_ovl5(1, 0x20, 5, 270, 0, 0);
    func_801390A8_ovl5(1, 0x22, 220, 218, 16, 16, 0x49E8, 0x49E7, -1, -1, 0);
    func_801390A8_ovl5(1, 0x23, 237, 217, 16, 16, 0x49E8, 0x49E7, -1, -1, 0);
    func_801409D4_ovl5(1, 0x23, 5, 180, 0, 0);
    func_8013AB54_ovl5(1, 0x24, 275, 218, 8, 16, D_8014C814, 5, -1, -1);
    arg0->unk18->unk0 = 0;
    n = arg0->unk18->unk0;
    do {
        part = D_8014748C[D_80150420][n];
        n--;
    } while (part == 0x1B || part == 0x1C || part == 0x1D);
    if (part != 0x1E) {
#ifdef TARGET_PC
        /* PC: the places are the first field of D_801477D0's table. */
        arg0->unk4BC->unk254 = D_801477D0.places[part - 4];
#else
        arg0->unk4BC->unk254 = D_801477D0[part - 4];
#endif
    }
    arg0->unk4C4 = 4;
    D_80150424 = 0;
    D_8016DA2C = 10;
    D_80150449 = 0;
}
