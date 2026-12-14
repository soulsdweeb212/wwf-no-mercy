#include "common.h"

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

#ifdef TARGET_PC /* on PC, port.h's record, whose address takes 8 bytes */
typedef FrameRecord View;
#else
typedef struct View {
    s32 unk0;
    s32 unk4;
} View;
#endif

#ifdef TARGET_PC /* on PC, port.h's record: D_80091CC0 has a row of 28 */
typedef SceneNode Part1810;
#else
typedef struct Part1810 {
    u8 pad0[0x1810];
} Part1810;
#endif

typedef struct ManPos {
    f32 unk0;
    u8 pad4[0xB24 - 4];
} ManPos;

#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Part1810 D_80091CC0[];
#endif
#ifdef TARGET_PC
/* PC: D_800A1144 is inside the object at D_800A1130. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1144 ((ManPos *)(D_800A1130 + 0x14))
#else
extern ManPos D_800A1144[];
#endif
extern s8 D_800A98C0;
extern u8 D_80144CA6;
extern u8 D_80144CA7;
extern s32 D_80144CA8;
extern u32 D_80144CAC;
extern View D_80158EB0[];
extern s16 D_80158F10;
extern Vec3 D_80158FF4; /* camera eye */
extern Vec3 D_80159000; /* camera target */
extern f32 D_8015900C[];
extern f32 D_8015901C;
extern u16 D_801594D0;
extern s16 D_8016B920[];

void func_80001AA4(Part1810 *, f32 *, u8, u8);
void func_800022D8(void);
void func_80002400(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003050 */
void func_80003050(View *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000E4BC */
void func_8000E4BC(View *, f32, f32, f32, f32, f32, f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80014494 */
void func_80014494(s32, f32, f32);
#endif
void func_80014F5C(s32);
void func_80015B68(void);
void func_80016D2C(void);
void func_80018338(s16);
void func_8001B320(void);
void func_800231A4(void);
void func_80025F40(void);
void func_800DBD40(void);
void func_800DE58C(s16);
void func_800E2344(s16);
f32 func_8011E128(s32);
s32 func_80131BA0(void);
s32 func_80131BB4(void);

void func_800E1E60(s16 arg0) {
    u32 i;
    s32 n;
    s32 m;
    f32 y;

    D_800A98C0 = func_80131BA0();
    func_800E2344(arg0);
    func_8000E4BC(&D_80158EB0[D_80144CA8], D_8015901C * 0.017453292519943295, D_80158FF4.x, D_80158FF4.y,
                  D_80158FF4.z, D_80159000.x, D_80159000.y, D_80159000.z);
    func_800231A4();
    if (arg0 == 0) {
        func_8001B320();
    }
    for (n = 0, i = 0; i < 4; i++) {
        if (D_8016B920[i] >= 0) {
            m = (s16) i;
            func_80014F5C(m);
            y = 0.0f;
            if (D_800A1144[i].unk0 > 800.0f) {
                y = func_8011E128(i);
            }
            func_80014494(m, 90.0f, y);
            if (D_80144CAC % D_80158F10 == n) {
#ifdef TARGET_PC
                func_80001AA4(D_80091CC0[i], D_8015900C, D_80144CA6, D_80144CA7);
#else
                func_80001AA4(&D_80091CC0[i], D_8015900C, D_80144CA6, D_80144CA7);
#endif
            }
            n++;
        }
    }
    if (arg0 == 0 && (!D_800A98C0 || func_80131BB4())) {
        func_80025F40();
    }
    func_80018338(arg0 | D_801594D0);
    func_800022D8();
    func_80002400(1);
    func_800DE58C(arg0);
    func_800DBD40();
    func_80016D2C();
    func_80015B68();
    func_80003050(&D_80158EB0[D_80144CA8]);
    D_80144CA8 ^= 1;
    D_80144CAC++;
}
