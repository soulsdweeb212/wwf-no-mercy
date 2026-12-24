#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u16 unk4A;
    u8 pad4C[0x14];
    u16 unk60;
    u8 pad62[0x26];
} Part;
#endif

#ifdef TARGET_PC
/* PC: D_8015898C is a place inside the screens D_80158360 (port_decls.h). */
#define D_8015898C (D_80158360[5].unk14)
#else
extern Part *D_8015898C;
#endif
#ifdef TARGET_PC
/* PC: D_80158156 is byte 2 of D_80158154 (s8 [6], port_decls.h; a name inside another object). */
#define D_80158156 (D_80158154[2])
#else
extern s8 D_80158156;
#endif
#ifdef TARGET_PC
/* PC: D_800A946F is the second byte of D_800A946E (u8 [3], as the main program's and overlay 1's files name it). */
extern u8 D_800A946E[3];
#define D_800A946F D_800A946E[1]
#else
extern u8 D_800A946F;
#endif
#ifdef TARGET_PC
/* PC: D_8015897C is a place inside the screens D_80158360 (port_decls.h). */
#define D_8015897C (D_80158360[5].unk4)
#else
extern s16 D_8015897C;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800D9AB0_ovl1 */
u8 func_800D9AB0_ovl1(s32, s16, s16);
#endif

/* func_8012D614_ovl3 - name: fillOpenItemsOfKind7()
 *
 * Fills the entries of the menu at D_8015898C with the open items of kind 7: entry n shows 0x6500 + i for the n-th
 * item i (0 to 9) that func_800D9AB0_ovl1(7, i, 0) answers non-zero for; the rest are hidden. Then sets D_8015897C to
 * D_80158156, or to D_800A946F when D_80158156 is negative, less 1 when that is 9 and item 8 of kind 7 is not open.
 *
 * Terms:
 *   menu   one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry the
 *          cursor is on, +0x14 the address of its entries.
 *   entry  one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0 hides
 *          it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - func_800D9AB0_ovl1 (unlockState) answers 0, 1 or 2, so this file's u8 view of the answer loses nothing.
 */
void func_8012D614_ovl3(void) {
    Part *p = D_8015898C;
    s32 n = 0;
    s32 i;

    for (i = 0; i < 10; i++) {
        if (func_800D9AB0_ovl1(7, i, 0)) {
            p->unk60 = i + 0x6500;
            p->unk4A &= 0xFFF0;
            p++;
            n++;
        }
    }
    if (n < 10) {
        for (i = n; i < 10; i++, p++) {
            p->unk4A |= 1;
        }
    }
    i = (D_80158156 < 0) ? D_800A946F : D_80158156;
    if (i == 9) {
        i -= (func_800D9AB0_ovl1(7, 8, 0) == 0);
    }
    D_8015897C = i;
}
