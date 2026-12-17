#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
void func_800DD634_ovl1(s32, s32, s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E514C_ovl1 (it returns the address of a name) */
s32 func_800E514C_ovl1(s32);
#endif
s32 func_800E518C_ovl1(s32);
s32 func_800E51C8_ovl1(void);
s32 func_800E51D4_ovl1(void);
s32 func_800E51E0_ovl1(void);
void func_800E883C_ovl1(s32);
extern s32 D_8009ED18;
extern s32 D_800A93C4;
extern s32 D_80104BF4;
extern s32 D_80104BF8;

/* func_800E91D0_ovl1 - name: drawPakFileList(cursorStep)
 *
 * Draws the list of the Controller Pak's files: up to 8 rows from first (scrolled to keep D_800A93C4 in view), each
 * with its number, its name (func_800E514C_ovl1) and its size in pages (func_800E518C_ovl1 / 256), the free pages
 * (func_800E51E0_ovl1 / 256), the files left (func_800E51D4_ovl1 - func_800E51C8_ovl1), the title D_80104BF8 +
 * 0xF5CA, the cursor 0xF15B, or a message when there are none.
 *
 * Worth knowing:
 *   - That the files are the Controller Pak's is inferred from func_800E4F80_ovl1's PakFile records.
 */
void func_800E91D0_ovl1(s32 arg0) {
    s32 n = func_800E51C8_ovl1();
    s32 first;
    s32 i;
    s32 j;
    s32 y;
    s32 k;
    s32 cnt;
    s32 id;
    s32 left;

    if (D_800A93C4 < 0) {
        first = 0;
        if (n >= 8) {
            first = n - 8;
        }
        if (arg0 != 0) {
            if (D_800A93C4 == -1) {
                func_800DD5A4_ovl1(0xF15B, 0x78 - arg0, 0xB8, 0x30, 0x101);
            } else {
                func_800DD5A4_ovl1(0xF15B, 0x78 - (D_8009ED18 & 7), 0xC8, 0x30, 0x101);
            }
        }
    } else {
        first = 0;
        if (D_800A93C4 >= 8) {
            first = D_800A93C4 - 7;
        }
        if (arg0 != 0) {
            func_800DD5A4_ovl1(0xF15B, 0x40 - arg0, (D_800A93C4 - first) * 16 + 0x38, 0x30, 0x101);
        }
    }
    func_800DD5A4_ovl1(D_80104BF8 + 0xF5CA, 0xF0, 0x18, 0x30, 0xC01);
    if (n == 0) {
        if ((D_80104BF4 == 0) | (D_80104BF4 == 5)) {
            id = 0xF5C4;
        } else {
            id = D_80104BF4 == 0x40 ? 0xF5CF : 0xF5CE;
        }
        func_800DD5A4_ovl1(id, 0x60, 0x28, 0x30, 1);
    } else {
        func_800E883C_ovl1(0xD);
        cnt = n;
        if (cnt >= 8) {
            cnt = 8;
        }
        for (i = 0, k = first; i < cnt; i = j, k++) {
            j = i + 1;
            y = j * 16 + 0x28;
            id = j << 26;
            id++;
            func_800DD634_ovl1(k + id, 0x58, y, 0x30, 0x101);
#ifdef TARGET_PC
            /* PC: the name's address is a pointer, which the key holds whole (port_decls.h, MenuKey). */
            func_800DD5A4_ovl1(menu_key_text(func_800E514C_ovl1(k)), 0x60, y, 0x30, 1);
#else
            func_800DD5A4_ovl1(func_800E514C_ovl1(k), 0x60, y, 0x30, 1);
#endif
            func_800DD634_ovl1(func_800E518C_ovl1(k) / 256 + (j << 22), 0x17C, y, 0x30, 0x101);
        }
        func_800DD634_ovl1(func_800E51E0_ovl1() / 256, 0x154, 0xB8, 0x30, 0x101);
        left = func_800E51D4_ovl1() - func_800E51C8_ovl1();
        if (left != 0) {
            func_800E883C_ovl1(0xE);
            func_800DD634_ovl1(left, 0x104, 0xB8, 0x30, 0x101);
        }
    }
    func_800E883C_ovl1(0xF);
}
