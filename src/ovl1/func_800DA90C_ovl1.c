#include "common.h"

typedef struct {
    u8 pad0[3];
    u8 unk3;
} Pad;

typedef struct {
    Pad *unk0;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
} E8009EDA0;

void bcopy(void *, void *, s32);
void func_80005818(s32);
void func_800DA7A4_ovl1(s32);
extern E8009EDA0 D_8009EDA0[];
extern s32 D_800F2954;
extern s32 D_80104CFC;
extern s32 D_801059F4;
extern u8 D_80106328[4][16];
extern s16 D_80106498;
extern E8009EDA0 D_80106638;
extern u16 D_80106640;
extern u16 D_80106646[];

/* func_800DA90C_ovl1 - name: readMenuPad()
 *
 * Once a frame: reads the controllers (func_80005818), counts the players whose controllers answer from port 0 on
 * (D_800F2954), and works out for each port the buttons that count as pressed this frame (D_80106646[port]): a newly
 * pressed button at once, one held down 6 frames later and then every 3 frames. Then copies the record of the port
 * that drives the menus (D_80104CFC) into D_80106638, with those buttons at +8, or, for D_80104CFC of 4 or more,
 * merges several (mergeMenuPads, func_800DA7A4_ovl1). Clears D_80106498.
 *
 * Worth knowing:
 *   - Each button has a counter byte in D_80106328[port]: 4 when pressed, 1 after each repeat, counted down each frame
 *     it is held; it repeats when the counter had bit 7 set. When D_80104CFC has changed, all counters start again
 *     from 0.
 *   - A controller answers when the error byte (+3) of its status record, which D_8009EDA0[port]'s first word points
 *     to (func_800056C0), is 0.
 */
void func_800DA90C_ovl1(void) {
    s32 i;
    s32 j;
    s32 n;

    func_80005818(1);
    n = D_80104CFC;
    if (n != D_801059F4) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 16; j++) {
                D_80106328[i][j] = 0;
            }
        }
        D_801059F4 = n;
    }
    for (i = 0, D_800F2954 = 0; i < 4; i++) {
        if (D_8009EDA0[i].unk0->unk3 == 0 && D_800F2954 == i) {
            D_800F2954 = i + 1;
        }
        D_80106646[i] = 0;
        for (j = 0; j < 16; j++) {
            if ((D_8009EDA0[i].unk6 >> j) & 1) {
                D_80106646[i] |= 1 << j;
                D_80106328[i][j] = 4;
            } else if ((D_8009EDA0[i].unk4 >> j) & 1) {
                if (D_80106328[i][j]-- & 0x80) {
                    D_80106646[i] |= 1 << j;
                    D_80106328[i][j] = 1;
                }
            }
        }
    }
    if (n >= 4) {
        func_800DA7A4_ovl1(n);
    } else {
        bcopy(&D_8009EDA0[n], &D_80106638, 0xC);
        D_80106640 = D_80106646[n];
    }
    D_80106498 = 0;
}
