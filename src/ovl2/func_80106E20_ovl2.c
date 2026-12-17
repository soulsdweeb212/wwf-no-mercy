#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Credit;

typedef struct {
    u8 unk0;
    s8 unk1;
} Unk8016CDB8;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
extern Credit D_80124C18[];
extern s32 D_8015C904;
extern s32 D_8015CCE0;
extern s32 D_8015CCE8;
extern Unk8016CDB8 *D_8016CDB8;

/* func_80106E20_ovl2 - name: drawCredits()
 *
 * Draws the credits (D_80124C18, rows of two text codes and a spacing) scrolled up by the frame time
 * (D_8015CCE0 - D_8015CCE8) / 6, only the rows on the screen. Returns -1 when the last row has scrolled off, 1 when
 * it is close, else 0.
 */
s32 func_80106E20_ovl2(void) {
    s32 mark;
    s32 r = 0;
    Credit *p;
    s32 y;
    s32 scroll = (D_8015CCE0 - D_8015CCE8) / 6;
    s32 y2;

    for (p = D_80124C18, y = 0x78; p->unk0 != 0 || p->unk2 != 0; p++) {
        if (p->unk0 == 0xFFFF) {
            mark = y;
        } else {
            y2 = y - scroll;
            if (y2 >= -0x18 && y2 < 0xF0) {
                if (p->unk0 != 0) {
                    func_800DD5A4_ovl1(p->unk0, !(p->unk4 & 0x1000) ? 0xEC : 0xF0, y2, 0x30, (p->unk4 & 0x1000) ? 0x801 : 0x101);
                }
                if (p->unk2 != 0) {
                    func_800DD5A4_ovl1(p->unk2, (p->unk4 & 0x1000) ? 0xF0 : 0xF4, y2, 0x30, (p->unk4 & 0x1000) ? 0x801 : 1);
                }
            }
        }
        y += p->unk4 & 0xFFF;
    }
    if (D_8016CDB8->unk1 == 0) {
        y = mark;
    }
    if (y < scroll + 10) {
        if (y < scroll) {
            if (D_8016CDB8->unk1 != 0) {
                scroll -= mark;
            }
            D_8015C904 += scroll * 6;
            r = -1;
        } else {
            r = 1;
        }
    }
    return r;
}
