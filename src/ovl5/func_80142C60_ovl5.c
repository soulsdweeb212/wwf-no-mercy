#include "common.h"

typedef struct {
    u8 *image;
    u16 *palette;
} Font;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000F944 and func_800007D4 */
void func_8000F944(Font *, s32, s32);
#endif
void func_80010120(Font *);
#ifndef TARGET_PC
void *func_800007D4(s32);
#endif
void bcopy(void *, void *, s32);
void func_80144994_ovl5(Font *, s32, s32);
void func_80144BA4_ovl5(u8 *, s32);
void func_80144CC4_ovl5(Font *);
void func_80144E40_ovl5(void);
void func_80144F14_ovl5(void);
extern u8 *D_8016D7C0[7];
extern u16 *D_8016D7DC;
extern u8 *D_8016D7E0[0x16];
extern u16 *D_8016D838;
extern Font D_8016D83C, D_8016D844, D_8016D84C, D_8016D854, D_8016D85C, D_8016D864;
extern Font D_8016D86C, D_8016D874, D_8016D87C, D_8016D884, D_8016D88C, D_8016D894;

/* Loads the two fonts and the twelve small pictures used between letters. */
void func_80142C60_ovl5(void) {
    Font font;
    s32 i, j;
    u8 *src;

    font.image = NULL;
    font.palette = NULL;
    func_8000F944(&font, 0x4A52, 0x4A51);
    src = font.image + 8;
    func_80144994_ovl5(&font, 0x100, 0x70);
    D_8016D7DC = func_800007D4(0x20);
    bcopy(font.palette, D_8016D7DC, 0x20);
    for (i = 0; i < 7; i++) {
        D_8016D7C0[i] = func_800007D4(0x800);
        bcopy(src, D_8016D7C0[i], 0x800);
        func_80144BA4_ovl5(D_8016D7C0[i], i);
        src += 0x800;
    }
    func_80144E40_ovl5();
    func_80144F14_ovl5();
    func_80010120(&font);

    font.image = NULL;
    font.palette = NULL;
    func_8000F944(&font, 0x4A50, 0x4A4F);
    src = font.image + 8;
    func_80144994_ovl5(&font, 0x100, 0x108);
    D_8016D838 = func_800007D4(0x20);
    bcopy(font.palette, D_8016D838, 0x20);
    func_80144CC4_ovl5(&font);
    for (i = 0; i < 0x16; i++) {
        D_8016D7E0[i] = func_800007D4(0x600);
        for (j = 0; j < 0x18; j++) {
            bcopy(src + i / 2 * 0xC00 + i % 2 * 0x3C + j * 0x80, D_8016D7E0[i] + j * 0x40, 0x3C);
        }
    }
    func_80010120(&font);

    func_8000F944(&D_8016D83C, 0x49E4, 0x49E3);
    func_8000F944(&D_8016D844, 0x49E6, 0x49E5);
    func_8000F944(&D_8016D84C, 0x49E8, 0x49E7);
    func_8000F944(&D_8016D854, 0x49E2, 0x49E1);
    func_8000F944(&D_8016D85C, 0x49EA, 0x49E9);
    func_8000F944(&D_8016D864, 0x49F2, 0x49F1);
    func_8000F944(&D_8016D86C, 0x49F6, 0x49F5);
    func_8000F944(&D_8016D874, 0x49F8, 0x49F7);
    func_8000F944(&D_8016D87C, 0x49FA, 0x49F9);
    func_8000F944(&D_8016D884, 0x4A0A, 0x4A09);
    func_8000F944(&D_8016D88C, 0x49BE, 0x49BD);
    func_8000F944(&D_8016D894, 0x49BC, 0x49BB);
}
