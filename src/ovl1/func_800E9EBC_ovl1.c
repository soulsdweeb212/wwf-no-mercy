#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} E80104C08;

typedef struct {
    u8 pad0[0x112];
    s16 unk112;
} S800A9478;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
extern s32 D_800A93C4;
extern u32 D_800A9418;
extern S800A9478 D_800A9478;
extern E80104C08 D_80104C08[];

#define CHOSEN(p, i) ((D_800A93C4 == -1 && (p)->unk0 == 1) || (D_800A93C4 == -2 && (p)->unk0 == 2) || \
    (D_800A93C4 >= 0 && (((D_800A9418 >> 1) & 1 & ((i) < 2)) || (((D_800A9418 >> 1) ^ 1) & 1 & ((i) == 0)))))

/* func_800E9EBC_ovl1 - name: drawChosenList(frame, line1, line2)
 *
 * Draws the D_800A9478 + 0x112 entries of D_80104C08 one after another as frame grows (one every 8 frames); from
 * frame 0x80 only the chosen ones stay and slide together over 32 frames. Draws the lines line1 and line2 (texts; 0
 * for none) at the top, nearer together when 10 or more are chosen.
 *
 * Terms:
 *   chosen   an entry that passes the CHOSEN test of the file (D_800A93C4 and D_800A9418).
 */
void func_800E9EBC_ovl1(s32 arg0, s32 arg1, s32 arg2) {
    E80104C08 *p;
    s32 n;
    s32 i;
    s32 y;
    s32 y2;
    s32 yy;
    s32 attr;

    for (p = D_80104C08, n = 0, i = 0; i < D_800A9478.unk112; i++, p++) {
        if (CHOSEN(p, i)) {
            n++;
        }
    }
    if (((arg0 >= 0x80) & (n >= 10)) && ((arg1 != 0) & (arg2 != 0))) {
        func_800DD5A4_ovl1(arg1, 0xF0, 0x19, 0x30, 0xC22);
        func_800DD5A4_ovl1(arg2, 0xF0, 0x27, 0x30, 0xC22);
    } else {
        if (arg1 != 0) {
            func_800DD5A4_ovl1(arg1, 0xF0, 0x20, 0x8030, 0xC22);
        }
        if (arg2 != 0) {
            func_800DD5A4_ovl1(arg2, 0xF0, 0x38, 0x8030, 0xC22);
        }
    }
    y2 = (12 - n) * 7 + 0x30;
    y = (12 - D_800A9478.unk112) * 7 + 0x30;
    for (i = 0, p = D_80104C08; i < D_800A9478.unk112; i++, p++, y += 14) {
        attr = i << 16;
        if (arg0 >= i * 8) {
            yy = y;
            if (arg0 >= 0x80) {
                if (CHOSEN(p, i)) {
                    attr += i << 16;
                    attr |= 0x400;
                    if (arg0 < 0xA0) {
                        yy = y + (y2 - y) * (arg0 - 0x80) / 32;
                    } else {
                        yy = y2;
                    }
                    y2 += 14;
                } else {
                    continue;
                }
            }
            func_800DD5A4_ovl1(p->unk1 | 0x1500, 0x96, yy, 0x30, 0x22);
            func_800DD5A4_ovl1((p->unk0 | (p->unk1 << 4)) + 0x1300, 0x96, yy, attr | 0x30, 0x22);
        }
    }
}
