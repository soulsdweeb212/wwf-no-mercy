/* func_800DAF18: draws and runs the pause menu for one frame. arg0 is the controller that has paused the match, from 1,
 * or 0 when nobody has. Suggested name: updatePauseMenu(controller).
 *
 * Returns 0 while the menu is closed, 1 while it is on the screen, and once the player's choice: 2 go on, 3 start the match
 * again, 4 leave it, 5 give up (the second line when D_80097EC0 bit 0x400000 is set). 3 to 5 are asked again before they
 * count. func_800D9990, the only caller, acts on the choice.
 *
 * Items 0 to 5 (D_80151FEA): go on, start again (or give up), leave, then three on/off switches (D_800A945C +0xD,
 * D_80151FF8 through func_800E4B48, D_800A945C +0xE). Items whose D_80151FEC entry is below 0 are skipped. D-up and
 * d-down move, A chooses. "start again" and "leave" ask once more with "no" first (D_80151FE8 = 2): d-up or d-down
 * switches between yes and no, A confirms. Checked on the PC with a script: Start at frame 600, d-down 660, A 700, d-up
 * 740, A 780; the default match starts again at frame 874. */
#include "common.h"

#ifdef TARGET_PC /* on PC, port.h's command and scene node: their addresses take 8 bytes each */
typedef Gfx G;
typedef SceneNode Model;
#else
typedef struct G {
    u32 w0, w1;
} G;

typedef struct Node {
    s32 flags;
} Node;

typedef struct Model {
    u8 pad0[0x10];
    G *dl;
    Node *node;
    u8 pad18[0xDC - 0x18];
} Model;
#endif

typedef struct Pad {
    u8 pad0[6];
    u16 pressed;
    u8 pad8[4];
} Pad;

typedef struct S800A945C {
    u8 pad0[0xD];
    u8 unkD;
    u8 unkE;
} S800A945C;

typedef struct S800A10E4 {
    u8 pad0[8];
    s32 unk8;
} S800A10E4;

extern Pad D_8009EDA0[];
extern S800A945C D_800A945C;
extern S800A10E4 D_800A10E4;
extern s32 D_80097EC0;
extern s8 D_80144731;
extern s8 D_80144732;
extern s8 D_80144733;
#ifndef TARGET_PC /* on PC, port_decls.h declares it */
extern Model D_80151F00;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80151FDC */
extern G *D_80151FDC[3];
#endif
extern s16 D_80151FE8;
extern s16 D_80151FEA;
extern s8 D_80151FEC[6];
extern s16 D_80151FF6;
extern s16 D_80151FF8;

void func_800039BC(s16);
s32 func_800173C0(s32);
void func_800176E8(s32);
s16 func_800181F4(void);
void func_80027A50(s32, s32);
s16 func_800DA310(G **, s32);
void func_800DA720(G **, s32);
void func_800E4B48(s16);
void func_80116328(void);

s16 func_800DAF18(s16 arg0) {
    G *g;
    s16 close = 0;
    s16 ret = 0;

#ifdef TARGET_PC
    g = (Gfx *)D_80151FDC[D_80144731];
#else
    g = D_80151FDC[D_80144731];
#endif
    if (arg0 != 0) {
        D_80151FF6 = arg0 - 1;
        if (func_800DA310(&g, 1) == 0) {
            D_80151FE8 = 0;
            D_80151FEA = 0;
        } else {
            if (D_80151FE8 == 0) {
                if (D_8009EDA0[arg0 - 1].pressed & 0x800) {
                    do {
                        if (--D_80151FEA < 0) {
                            D_80151FEA = 5;
                        }
                    } while (D_80151FEC[D_80151FEA] < 0);
                    func_80027A50(func_800173C0(0x406), 0);
                }
                if (D_8009EDA0[arg0 - 1].pressed & 0x400) {
                    do {
                        if (++D_80151FEA >= 6) {
                            D_80151FEA = 0;
                        }
                    } while (D_80151FEC[D_80151FEA] < 0);
                    func_80027A50(func_800173C0(0x406), 0);
                }
                if (D_8009EDA0[arg0 - 1].pressed & 0x8000) {
                    switch (D_80151FEA) {
                    case 0:
                        ret = 2;
                        break;
                    case 3:
                        D_800A945C.unkD ^= 1;
                        break;
                    case 4:
                        D_80151FF8 ^= 1;
                        func_800E4B48(D_80151FF8);
                        break;
                    case 5:
                        D_800A945C.unkE ^= 1;
                        break;
                    default:
                        D_80151FE8 = 2;
                        break;
                    }
                    func_80027A50(func_800173C0(0x405), 0);
                }
            } else {
                if (D_8009EDA0[arg0 - 1].pressed & 0xC00) {
                    D_80151FE8 = ((D_80151FE8 - 1) ^ 1) + 1;
                    func_80027A50(func_800173C0(0x406), 0);
                }
                if (D_8009EDA0[arg0 - 1].pressed & 0x8000) {
                    if (D_80151FE8 == 1) {
                        if (D_80151FEA == 1 && (D_80097EC0 & 0x400000)) {
                            ret = 5;
                        } else {
                            ret = D_80151FEA + 2;
                            func_80116328();
                            D_800A10E4.unk8 = 0;
                        }
                        func_800039BC(func_800181F4());
                    } else {
                        D_80151FE8 = 0;
                    }
                    func_80027A50(func_800173C0(0x405), 0);
                }
            }
            func_800DA720(&g, 1);
        }
    } else if (D_80144732 != 0) {
        close = func_800DA310(&g, 0);
    } else {
        func_800DA310(&g, 1);
    }
    g->w0 = 0xDF000000;
    g->w1 = 0;
    g++;
#ifdef TARGET_PC
    D_80151F00.dl = (Gfx *)D_80151FDC[D_80144731++];
#else
    D_80151F00.dl = D_80151FDC[D_80144731++];
#endif
    D_80144731 %= 3;
    if (close) {
#ifdef TARGET_PC
        if (!(D_80151F00.work->key & 0x80)) {
#else
        if (!(D_80151F00.node->flags & 0x80)) {
#endif
            func_800039BC(func_800181F4());
            D_80144733 = 3;
        }
#ifdef TARGET_PC
        D_80151F00.work->key |= 0x80;
#else
        D_80151F00.node->flags |= 0x80;
#endif
    } else {
        if (D_80144733 >= 0) {
            func_800176E8(0);
            if (--D_80144733 < 0) {
                func_80027A50(func_800173C0(0x40C), 0);
            }
        } else {
            func_800039BC(0);
        }
#ifdef TARGET_PC
        D_80151F00.work->key &= ~0x80;
#else
        D_80151F00.node->flags &= ~0x80;
#endif
        if (ret == 0) {
            ret = 1;
        }
    }
    return ret;
}
