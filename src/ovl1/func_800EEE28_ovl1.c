#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 pad11[3];
    u16 unk14;
    u16 unk16;
    u8 pad18[0xC];
    u16 unk24;
    u8 pad26[0x96];
    u8 unkBC[10];
} Unk80097EC0;

void func_8000A470(s32);
void func_800EBB68_ovl1(s32);
void func_800EC6B4_ovl1(void);
void func_800EC9EC_ovl1(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800ECC00_ovl1 and func_800ED130_ovl1 */
s32 func_800ECC00_ovl1(u16);
void func_800ED130_ovl1(u16);
#endif
void func_800EE640_ovl1(void);
s32 func_800EEB0C_ovl1(void);
s32 func_800EEBAC_ovl1(void);
s32 func_800EECE0_ovl1(void);
void func_80133FBC_ovl3(void);
extern Unk80097EC0 D_80097EC0;
#ifdef TARGET_PC
/* PC: D_800A10EC is the s32 at +8 of D_800A10E4, the only variable there (docs/port.md, "Names inside other objects").
 */
extern s32 D_800A10E4[];
#define D_800A10EC D_800A10E4[2]
#else
extern s32 D_800A10EC;
#endif

/* func_800EEE28_ovl1 - name: stepRun()
 *
 * One step of the run by D_80097EC0 + 0x16: 0 shows the current match, 4 starts the next one (setupRunMatch and
 * overlay 3's func_80133FBC_ovl3, returning 0x15) or ends, 5 waits for D_800A10EC, 9 records the grid cell of the
 * finished match in +0xBC and moves on. Returns 0x17 to stay, after scrolling the grid and setting the state.
 */
s32 func_800EEE28_ovl1(void) {
    s32 state = D_80097EC0.unk16;
    s32 ret = 0x17;
    s32 t;

    func_800EC9EC_ovl1();
    switch (D_80097EC0.unk16) {
        case 0:
            state = 0;
            func_800ED130_ovl1(D_80097EC0.unk14);
            break;
        case 4:
            D_80097EC0.unk16 = 5;
            if (func_800EEB0C_ovl1() == 0) {
                ret = 0x15;
                func_800EE640_ovl1();
                func_80133FBC_ovl3();
            } else {
                state = func_800EECE0_ovl1();
            }
            break;
        case 5:
            state = 2;
            if (D_800A10EC != 0) {
                state = func_800EECE0_ovl1();
            }
            break;
        case 9:
            if (D_80097EC0.unk24 == 0xFFFF) {
                state = 0xB;
                D_80097EC0.unkBC[D_80097EC0.unk10 - 1] = (func_800ECC00_ovl1(D_80097EC0.unk14) & 0xF) << 4;
                ret = func_800EEBAC_ovl1();
            } else {
                t = func_800ECC00_ovl1(D_80097EC0.unk14);
                D_80097EC0.unkBC[D_80097EC0.unk10 - 1] = ((t & 0xF) << 4) | (func_800ECC00_ovl1(D_80097EC0.unk24) & 0xF);
                state = 2;
                func_800ED130_ovl1(D_80097EC0.unk24);
                D_80097EC0.unk10++;
            }
            break;
    }
    if (ret == 0x17) {
        func_800EC6B4_ovl1();
        func_800EBB68_ovl1(state);
        func_8000A470(6);
    }
    return ret;
}
