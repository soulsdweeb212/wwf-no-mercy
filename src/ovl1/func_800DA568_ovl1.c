#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk801059E0;

#ifdef TARGET_PC
/* PC: func_80002268 takes the first node of a list (port.h's SceneNode), as overlay 1's other files declare it;
 * port_decls.h declares overlay 1's root node D_80105900. */
void func_80002268(void *first);
#else
void func_80002268(u8 *);
#endif
void func_800022D8(void);
void func_80002400(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80003050 */
void func_80003050(Unk801059E0 *);
#endif
void func_80016D2C(void);
void func_8001B320(void);
void func_800231A4(void);
void func_80025F40(void);
s32 func_800DA3F4_ovl1(void);
s32 func_800DA4DC_ovl1(void);
void func_800DEA70_ovl1(void);
void func_800DEC8C_ovl1(s32, s16);
void func_800DF744_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E2388_ovl1 */
void func_800E2388_ovl1(Unk801059E0 *);
#endif
void func_800E6274_ovl1(s32, s32);
void func_800E6EBC_ovl1(void);
extern u8 D_80097FD8;
#ifdef TARGET_PC
/* PC: D_800A9580 is the field at +0x108 of D_800A9478 (port_decls.h's MatchRules) (docs/port.md, "Names inside other
 * objects"). */
extern MatchRules D_800A9478;
#define D_800A9580 D_800A9478.unk108
#else
extern s16 D_800A9580;
#endif
extern s32 D_800F2950;
extern s32 D_800F2974;
extern s32 D_800F2978;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80105900 (a SceneNode) and D_801059E0 */
extern u8 D_80105900[];
extern Unk801059E0 D_801059E0[];
#endif
extern s32 D_801064C0;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8010651C */
extern s32 D_8010651C;
#endif

/* func_800DA568_ovl1 - name: frontEndDraw()
 *
 * Draws a frame: the camera (func_800E2388_ovl1), the scene, the pages, loads what the cache claimed
 * (func_800DF744_ovl1), hands the frame record to the drawing thread (func_80003050) and keeps its buffer's address
 * in D_8010651C for the next frame.
 */
void func_800DA568_ovl1(void) {
    s32 i;

    if (D_80097FD8 != 2) {
        func_800E2388_ovl1(&D_801059E0[D_800F2974]);
    }
#ifdef TARGET_PC
    /* PC: D_80105900 is a SceneNode; the N64 file declares it as bytes and passes their address. */
    func_80002268(&D_80105900);
#else
    func_80002268(D_80105900);
#endif
    if (D_80097FD8 != 2) {
        func_800DEA70_ovl1();
    }
    func_800231A4();
    for (i = 0; i < 4; i++) {
        func_800E6274_ovl1(i, D_800F2950);
    }
    func_80025F40();
    if (D_80097FD8 != 0) {
        func_8001B320();
    }
    func_800022D8();
    func_80002400(1);
    if (D_80097FD8 != 2) {
        func_800DEC8C_ovl1(func_800DA3F4_ovl1(), D_800A9580);
    }
    D_801064C0 = func_800DA4DC_ovl1();
    func_800E6EBC_ovl1();
    func_800DF744_ovl1();
    func_80016D2C();
    func_80003050(&D_801059E0[D_800F2974]);
#ifdef TARGET_PC
    /* PC: the frame record is port.h's FrameRecord; its first field is the frame buffer's address. */
    D_8010651C = D_801059E0[D_800F2974].buffer;
#else
    D_8010651C = D_801059E0[D_800F2974].unk0;
#endif
    D_800F2974 ^= 1;
    D_800F2978++;
}
