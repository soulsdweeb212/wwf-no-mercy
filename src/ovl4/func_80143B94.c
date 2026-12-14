#include "common.h"

typedef struct V6 { s16 x, y, z; } V6;
typedef struct E8C { f32 v[8][3]; char pad[0x2C]; } E8C;
typedef struct T8C { s8 type; char pad[0x8B]; } T8C;
#ifdef TARGET_PC
/* PC: these names are inside the object at D_800A9C70. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A9C70[];
#define D_800A9C71 ((T8C *)(D_800A9C70 + 0x1))
#define D_800A9C9C ((E8C *)(D_800A9C70 + 0x2C))
#else
extern T8C D_800A9C71[];
extern E8C D_800A9C9C[];
#endif
extern f64 D_80151EA8;
void bzero();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 and func_8012EA9C */
f32 func_8012EA74();
s32 func_8012EA9C();
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EC5C */
s32 func_8012EC5C();
#endif
void func_8012E374();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EF94 */
void func_8012EF94();
#endif

void func_80143B94(s32 arg0, u8 *buf) {
    f32 sp10[4][3];
    f32 sp40[2][3];
    f32 sp58[3];
    V6 tmp;
    s32 i;
    V6 *v;
    f32 f;
    f64 h;
    s32 m;

    bzero(buf, 0x30);
    bzero(buf + 1, 0x30);
    switch (D_800A9C71[arg0].type) {
    case 2:
        for (i = 0; i < 2; i++) {
            sp40[i][0] = -(s16)D_800A9C9C[arg0].v[i][0];
            sp40[i][1] = (s16)D_800A9C9C[arg0].v[i][1];
            sp40[i][2] = (s16)D_800A9C9C[arg0].v[i][2];
        }
        h = D_80151EA8;
        sp58[0] = (sp40[0][0] + sp40[1][0]) * h;
        sp58[2] = (sp40[0][2] + sp40[1][2]) * h;
        m = func_8012EA9C(sp40[0], sp40[1]);
        f = func_8012EA74(sp40[0], sp40[1]) * h;
        sp10[0][0] = -15.0f; sp10[0][1] = sp40[0][1]; sp10[0][2] = f;
        sp10[1][0] = 15.0f; sp10[1][1] = sp40[0][1]; sp10[1][2] = f;
        sp10[2][0] = 15.0f; sp10[2][1] = sp40[1][1]; sp10[2][2] = -f;
        sp10[3][0] = -15.0f; sp10[3][1] = sp40[1][1]; sp10[3][2] = -f;
        v = (V6 *)buf;
        for (i = 0; i < 4; i++) {
            func_8012E374(sp58, sp10[i], m, sp10[i]);
            v[i].x = sp10[i][0];
            v[i].y = sp10[i][1];
            v[i].z = sp10[i][2];
        }
        func_8012EF94(func_8012EC5C(buf, sp10[0]), func_8012EC5C(buf + 6, sp10[1]), func_8012EC5C(buf + 0xC, sp10[2]), buf + 0x18);
        break;
    case 4:
        v = (V6 *)buf;
        for (i = 0; i < 4; i++) {
            v[i].x = -(s32)D_800A9C9C[arg0].v[i][0];
            v[i].y = D_800A9C9C[arg0].v[i][1];
            v[i].z = D_800A9C9C[arg0].v[i][2];
        }
        tmp = ((V6 *)buf)[2];
        ((V6 *)buf)[2] = ((V6 *)buf)[3];
        ((V6 *)buf)[3] = tmp;
        func_8012EF94(func_8012EC5C(buf, sp10[0]), func_8012EC5C(buf + 6, sp10[1]), func_8012EC5C(buf + 0xC, sp10[2]), buf + 0x18);
        break;
    case 8:
        v = (V6 *)buf;
        for (i = 0; i < 4; i++) {
            v[i].x = -(s32)D_800A9C9C[arg0].v[i][0];
            v[i].y = D_800A9C9C[arg0].v[i][1];
            v[i].z = D_800A9C9C[arg0].v[i][2];
        }
        func_8012EF94(func_8012EC5C(buf, sp10[0]), func_8012EC5C(buf + 6, sp10[1]), func_8012EC5C(buf + 0xC, sp10[2]), buf + 0x18);
        buf += 0x30;
        v = (V6 *)buf;
        for (i = 0; i < 4; i++) {
            v[i].x = -(s32)D_800A9C9C[arg0].v[i + 4][0];
            v[i].y = D_800A9C9C[arg0].v[i + 4][1];
            v[i].z = D_800A9C9C[arg0].v[i + 4][2];
        }
        func_8012EF94(func_8012EC5C(buf + 6, sp10[1]), func_8012EC5C(buf, sp10[0]), func_8012EC5C(buf + 0xC, sp10[2]), buf + 0x18);
        break;
    }
}
