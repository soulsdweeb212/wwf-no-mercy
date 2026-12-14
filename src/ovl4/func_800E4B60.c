#include "common.h"

typedef struct {
    f32 x, y, z;
    f32 rot;
    s32 unk10;
} View;

typedef struct {
    f32 eyeX, eyeY, eyeZ;
    f32 atX, atY, atZ;
} Camera;

f32 func_8000567C(f32);
f32 sqrtf(f32);
s16 func_800147DC(f32, f32);
s32 func_80036110(void);
f32 func_800055D8(f32, f32);
f32 func_80036460(f32);
f32 func_80034EF0(f32);
f32 func_800E284C(f32);
void func_800E27C0(f32 *, f32 *);
void func_800E2284(Camera *);

extern s32 D_80097EC0;
#ifdef TARGET_PC
/* PC: these names are inside the object at D_800A1130. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1140 ((f32 (*)[713])(D_800A1130 + 0x10))
#define D_800A11A8 ((f32 (*)[713])(D_800A1130 + 0x78))
#else
extern f32 D_800A1140[][713];
extern f32 D_800A11A8[][713];
#endif
extern s16 D_800A8968;
extern s8 D_800A98C0;
#ifdef TARGET_PC
/* PC: D_80144C38 names an address before the 17 numbers at 0x80144C60, which the code reads with 0x14 to 0x24. They lie
 * in the object at D_80144C5C, so the PC counts from that object. */
#define D_80144C38 ((s16 *)((uptr)D_80144C5C - 0x24))
#else
extern s16 D_80144C38[];
#endif
extern s16 D_80144C5C[];
extern f32 D_80144CB8[];
extern f32 D_80144CC8[];
extern u8 D_80144CD8[];
extern s16 D_80144CDC;
extern s16 D_80144CDE;
extern s16 D_80144CE0;
extern u16 D_80144CE2;
extern f32 D_80158EA8;
extern View D_80158EC0[];
extern f32 D_80159018;
extern f32 D_80159024;
extern f32 D_80159028;
extern f32 D_8015902C;
extern f32 D_80159030;
extern f32 D_80159034;
extern f32 D_80159038;
extern f32 D_8015903C;
extern f32 D_80159040;
extern f32 D_80159044;
extern f32 D_80159048;
extern f32 D_8015904C;
extern f32 D_80159050;
extern Camera D_80159058;
extern s16 D_801594D0;

void func_800E4B60(s16 arg0, u16 *ids) {
    s32 kind;
    s32 p;
    f32 x, y, z;
    f32 dist;
    f32 height;
    f32 ang;
    f32 df;
    f32 ex, ez;

    p = (arg0 >> 8) - 1;
    kind = arg0 & 0x3F;
    if (p >= 0 && p < 4) {
        x = D_80158EC0[p].x;
        y = D_80158EC0[p].y;
        z = -D_80158EC0[p].z;
    } else {
        z = x = y = 0.0f;
    }
    if (D_801594D0 == 0 && kind < 0x20) {
        dist = sqrtf((D_80158EC0[ids[0]].x - D_80158EC0[ids[1]].x) * (D_80158EC0[ids[0]].x - D_80158EC0[ids[1]].x) +
                     (D_80158EC0[ids[0]].z - D_80158EC0[ids[1]].z) * (D_80158EC0[ids[0]].z - D_80158EC0[ids[1]].z));
        if (dist > 200.0f) {
            dist = 200.0f;
        }
        dist *= 0.005;
        x = x * (1.0 - dist) + (D_80158EC0[ids[0]].x + D_80158EC0[ids[1]].x) * (dist * 0.5);
        y = y * (1.0 - dist) + (D_80158EC0[ids[0]].y + D_80158EC0[ids[1]].y) * (dist * 0.5);
        z = z * (1.0 - dist) + -(D_80158EC0[ids[0]].z + D_80158EC0[ids[1]].z) * (dist * 0.5);
    }
    ang = func_800E284C(func_800055D8(D_80159024 - D_80159030, D_8015902C - D_80159038));
    if (D_80144CDC != kind || (arg0 & 0x40)) {
        D_80144CDC = kind;
        D_80144CDE = kind;
        if (D_80144CDE == 0x1A || D_80144CDE == 0x1E) {
            D_80144CDE = func_80036110() % 6 + 0x14;
        }
        if (D_80144CDE == 0x14 || D_80144CDE == 0x17) {
            if (func_80036110() % 5 == 0) {
                D_80144CDE = 0x1A;
            }
        }
        if (D_80144CDE != 0x1F && D_80144CDE != 0x20) {
            f32 yaw = D_800A11A8[p][0]; /* read before the table */

            D_80158EA8 = func_800E284C((D_80144CD8[D_80144CE2] * 90 - yaw) * 0.017453292519943295);
            D_80144CE2 = (D_80144CE2 + 1) & 3;
            if (D_800A8968 >= 10) {
                D_80144CE2 = 2;
                D_80158EA8 = 0.0f;
            }
            if (D_801594D0 == 0 && D_800A98C0 == 0) {
                D_80159018 = D_80144CC8[func_80036110() % 3];
            }
        } else {
            D_80158EA8 = ang;
            if (func_8000567C(D_80158EC0[ids[0]].y - D_80158EC0[ids[1]].y) > 100.0f &&
                func_800147DC(D_80158EC0[p].x, D_80158EC0[p].z) != 0) {
                D_80144CE0 = 1;
            } else {
                D_80144CE0 = 0;
            }
        }
    }
    dist = D_80144C38[D_80144CDE];
    height = D_80144C5C[D_80144CDE];
    switch (D_80144CDE) {
    case 0x16:
    case 0x19:
        if (func_8000567C(height - y) < 50.0) {
            height += 50.0;
        }
        break;
    case 0x1F:
        if (D_80144CE0 != 0) {
            dist -= 200.0f;
            y += 50.0f;
            height = 100.0f;
        }
        /* fall through */
    case 0x20:
        y += 20.0f;
        D_80158EA8 = func_800E284C(D_80158EA8 + 0.017453292519943295);
        break;
    case 0x22:
        y += 40.0f;
        D_80158EA8 = func_800E284C((-D_800A11A8[p][0] + 30.0) * 0.017453292519943295);
        break;
    case 0x21:
        D_80158EA8 = func_800E284C(-D_800A11A8[p][0] * 0.017453292519943295);
        y += 20.0f;
        height += D_800A1140[p][0];
        break;
    case 0x23:
        D_80158EA8 = func_800E284C(-D_800A11A8[p][0] * 0.017453292519943295);
        break;
    case 0x24:
        D_80158EA8 = 0.0f;
        y = 200.0f;
        z = -1250.0f;
        x = 0.0f;
        break;
    }
    if (!(arg0 & 0x80)) {
        df = D_80158EA8 - ang;
        if (df > 3.141592653589793) {
            df -= 6.283185307179586;
        } else if (df < -3.141592653589793) {
            df += 6.283185307179586;
        }
        ang += df * 0.5;
    } else {
        ang = D_80158EA8;
    }
    if (kind < 0x20) {
        if (func_800147DC(D_80158EC0[ids[0]].x, D_80158EC0[ids[0]].z) == 0 ||
            func_800147DC(D_80158EC0[ids[1]].x, D_80158EC0[ids[1]].z) == 0) {
            if (height < 120.0) {
                height += 250.0;
            }
        }
        if ((D_800A1140[ids[0]][0] == 0.0f && D_80158EC0[ids[0]].z >= 280.0) ||
            (D_800A1140[ids[1]][0] == 0.0f && D_80158EC0[ids[1]].z >= 280.0)) {
            ang = D_80144CB8[D_80144CE2];
        }
    } else {
        if (D_800A1140[p][0] == 0.0f && D_80158EC0[p].z >= 280.0) {
            ang = 0.0f;
        }
        if (D_80097EC0 & 0x10000) {
            ang = 0.0f;
        }
    }
    ex = x + dist * func_80036460(ang);
    ez = z + dist * func_80034EF0(ang);
    D_8015903C = ex;
    D_80159040 = height;
    D_80159044 = ez;
    D_80159048 = x;
    D_8015904C = y;
    D_80159050 = z;
    if (!(arg0 & 0x80)) {
        func_800E27C0(&D_8015903C, &D_80159024);
        func_800E27C0(&D_80159040, &D_80159028);
        func_800E27C0(&D_80159044, &D_8015902C);
        func_800E27C0(&D_80159048, &D_80159030);
        func_800E27C0(&D_8015904C, &D_80159034);
        func_800E27C0(&D_80159050, &D_80159038);
    } else {
        D_80159024 = D_8015903C;
        D_80159028 = D_80159040;
        D_8015902C = D_80159044;
        D_80159030 = D_80159048;
        D_80159034 = D_8015904C;
        D_80159038 = D_80159050;
    }
    D_80159058.eyeX = D_80159024;
    D_80159058.eyeY = D_80159028;
    D_80159058.eyeZ = D_8015902C;
    D_80159058.atX = D_80159030;
    D_80159058.atY = D_80159034;
    D_80159058.atZ = D_80159038;
    func_800E2284(&D_80159058);
}
