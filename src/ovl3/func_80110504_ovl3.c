#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the records are port_decls.h's MenuEntry and MenuEntryDef; D_801595B2, D_80159F72 are places inside other
 * objects (docs/port.md, "Names inside other objects"). */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
#define D_801595B2 (D_80158360[15].unkA)
#define D_80159F72 (D_80158360[23].unkA)
#else
typedef struct {
    u8 pad0[0x12];
    s16 unk12;
} ItemDef;

typedef struct {
    u8 pad0[0x5A];
    u16 unk5A;
    u8 pad5C[8];
    ItemDef *unk64;
} Part;
#endif

extern s16 D_800457A4;
#ifndef TARGET_PC /* on PC, a place inside another object (above) */
extern u16 D_801595B2;
extern u16 D_80159F72;
#endif
extern u16 D_80106644;
extern s8 D_80158168;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_801104A0_ovl3(s32, s32, s32);
void func_801450E4_ovl3(Part *, s32, s32);

/* func_80110504_ovl3 - name: entryHint(entry)
 *
 * Shows the hint that fits the selected menu entry and the screen. An entry with a value at +0x5A first shows hint
 * 0xF0CF; when Z is pressed there it calls func_801450E4_ovl3 for the entry and returns 0. An entry whose action
 * (+0x64's +0x12) is 0x41F shows 0xF0D0 (not in game mode 0xC). Otherwise the screen (D_800457A4) picks 0xF0D1, 0xF0D2
 * or 0xF0D3 by its own tests (D_801595B2, D_80106644, D_80158168, D_80159F72, the game mode). Returns -1 in those
 * cases.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   screen     one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *              shown.
 *   entry      one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *              hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - func_80111158_ovl3 stops its frame when this returns 0 (inferred: the entry has taken the press).
 *   - Screens 5 and 9 fall through to the hint of 6, 7 and 12 unless the game mode is 2.
 */
s32 func_80110504_ovl3(Part *part) {
    s32 up;

    if (part->unk5A != 0) {
        if (func_801104A0_ovl3(0xF0CF, 0, 0) < 0) {
#ifdef TARGET_PC /* PC: the N64 loads +0x5A unsigned here (lhu); MenuEntry's unk5A is signed */
            func_801450E4_ovl3(part, (u16)part->unk5A, 0);
#else
            func_801450E4_ovl3(part, part->unk5A, 0);
#endif
            return 0;
        }
    }
    up = 0;
    if (part->unk64->unk12 == 0x41F) {
        if (func_801091F0_ovl3() != 0xC) {
#ifdef TARGET_PC /* PC: the N64 loads +0x5A unsigned here (lhu); MenuEntry's unk5A is signed */
            func_801104A0_ovl3(0xF0D0, 0, (u16)part->unk5A);
#else
            func_801104A0_ovl3(0xF0D0, 0, part->unk5A);
#endif
        }
        return -1;
    }
    switch (D_800457A4) {
        case 15:
            if (D_801595B2 == 2 && D_80106644 != 0x101 && D_80106644 != 0x102) {
                func_801104A0_ovl3(0xF0D1, 0, up);
            }
            break;
        case 10:
            if (D_80106644 >= 0x85 && D_80106644 <= 0x87) {
                func_801104A0_ovl3(0xF0D1, 0, -1);
            }
            break;
        case 18:
            if (func_801091F0_ovl3() == 10) {
                func_801104A0_ovl3(0xF0D2, 0, up);
            }
            break;
        case 21:
            if (D_80158168 == 0) {
                func_801104A0_ovl3(0xF0D3, 0, up);
            } else if (func_801091F0_ovl3() != 2 || D_801595B2 == 1) {
                func_801104A0_ovl3(0xF0D2, 0, up);
            }
            break;
        case 5:
        case 9:
            if (func_801091F0_ovl3() == 2) {
                break;
            }
        case 6:
        case 7:
        case 12:
            func_801104A0_ovl3(0xF0D2, 0, up);
            break;
        case 23:
            if (D_80159F72 == 1) {
                func_801104A0_ovl3(0xF0D1, 0, up);
            }
            break;
    }
    return -1;
}
