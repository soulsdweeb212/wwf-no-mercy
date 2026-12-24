#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    s8 unk0[2];
    s8 unk2;
    s8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[4];
} Row;

typedef struct {
    u8 unk0[0x31];
    u8 unk31[0x17];
    s16 unk48;
    u8 unk4A[4];
} Info;

#ifdef TARGET_PC
/* PC: an entry of a menu screen is port_decls.h's MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x3B];
} Part;
#endif

void bzero(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8001AC44 */
void func_8001AC44(u8 *, s8 *);
#endif
s8 func_80141AA0_ovl3(s32);
s32 func_80141B58_ovl3(s32, s8 *);
#ifdef TARGET_PC
/* PC: D_8015ABAC is no variable of its own: it is the entries (+0x14) of screen 33 of D_80158360. */
#define D_8015ABAC (D_80158360[33].unk14)
#else
extern Part *D_8015ABAC;
#endif
extern s8 D_80105A00[];
extern s8 D_801064E0[];
extern s8 *D_8015B898;
extern Info *D_80106510;
#ifdef TARGET_PC
/* PC: D_8014F7B0 is no variable of its own: it is the table D_8014F7AC (20 rows of 10 bytes in overlay 3's data) seen
 * from its 5th byte, so this file's row i, fields unk2 to unk5, is bytes 6 to 9 of the table's row i. Overlay 4 uses
 * 0x8014F7B0 for a variable of its own, so on the PC this file reaches the table through D_8014F7AC (pc_rules 3.8 and
 * 3.9). Row's fields are all single bytes, so the table's bytes can be read as Rows from any place. */
extern u8 D_8014F7AC[20 * 10];
#define D_8014F7B0 ((Row *)&D_8014F7AC[4])
#else
extern Row D_8014F7B0[];
#endif

/* func_801420F0_ovl3 - name: readLooksIntoEditor()
 *
 * Unpacks the current costume's looks (D_80106510 +0x31, func_8001AC44) and fills the editor's choices D_80105A00 and
 * colours D_801064E0 for the 13 parts (func_80141AA0_ovl3, func_80141B58_ovl3), then the extra parts 0xD to 0x13 or,
 * when D_801064E0[0x1B] is set, a fixed set (inferred: a mask).
 */
void func_801420F0_ovl3(void) {
    Part *p = D_8015ABAC;
    s32 i;
    s32 n;

    bzero(D_80105A00, 0x15);
    bzero(D_801064E0, 0x30);
    func_8001AC44(D_80106510->unk31, D_8015B898);
    for (i = 0; i < 0xD; i++) {
        D_80105A00[i] = func_80141AA0_ovl3(i);
        if (D_8014F7B0[i].unk3 != 0) {
            func_80141B58_ovl3(i, &D_801064E0[D_8014F7B0[i].unk2]);
        }
    }
    func_80141B58_ovl3(0xD, &D_801064E0[0x1A]);
    if (D_801064E0[0x1B] != 0) {
        D_80105A00[0xD] = 1;
        D_80105A00[0xE] = 0x5B;
        D_80105A00[0xF] = 2;
        D_80105A00[0x10] = 0xD;
    } else {
        for (i = 0, n = 0xD; i < 7; i++, n++) {
            D_80105A00[n] = func_80141AA0_ovl3(n);
            if (D_8014F7B0[n].unk3 != 0) {
                func_80141B58_ovl3(n, &D_801064E0[D_8014F7B0[n].unk2]);
            }
        }
        p[11].unk4C = 0;
    }
}
