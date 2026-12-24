#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4[8];
} Slot;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[0x112 - 0x108];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0x128 - 0x11A];
    Slot unk128[0x32];
} Unk800A9478;

extern Unk800A9478 D_800A9478;

typedef struct {
    u8 pad0[8];
#ifdef TARGET_PC
    /* PC: the 12 option values (D_800AA044 holds a copy); the variable ends at D_80091CB4. */
    u8 unk8[12];
#else
    u8 unk8[0x20];
#endif
} Unk80091CA0;

#ifdef TARGET_PC
/* PC: the twelve bytes at +0x70 of D_800A9FD4 are port_decls.h's D_800AA044 (u8 [12]), a variable of its own;
 * this view of them keeps the N64 names of the fields (below). */
typedef struct {
    u8 unk70[12];
} S800AA044;
#else
typedef struct {
    u8 pad0[0x70];
    u8 unk70[12];
} Unk800A9FD4;
#endif

extern Unk80091CA0 D_80091CA0;
#ifdef TARGET_PC
/* PC: the view of D_800AA044's twelve bytes (above). */
#define D_800A9FD4 (*(S800AA044 *)D_800AA044)
#else
extern Unk800A9FD4 D_800A9FD4;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_800E3568_ovl1(s32);

/* func_80134140_ovl3 - name: storeFields(save)
 *
 * Copies the 12 fields from D_80091CA0 + 8 back to the current fields record (D_800AA044, named D_800A9FD4 + 0x70);
 * with save, and outside game modes 2 and 3, also stores them as record 0 to 13 by the rule flags
 * (func_800E3568_ovl1).
 *
 * Terms:
 *   game mode   func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   rule flags  the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 */
void func_80134140_ovl3(s32 arg0) {
    s32 i;

    for (i = 0; i < 12; i++) {
        D_800A9FD4.unk70[i] = D_80091CA0.unk8[i];
    }
    if (arg0 != 0) {
        switch (func_801091F0_ovl3()) {
        case 2:
        case 3:
            break;
        default:
            if (D_800A9478.unk104 & 0x40) {
                func_800E3568_ovl1(5);
            } else if (D_800A9478.unk104 & 0x80) {
                if (D_800A9478.unk104 & 1) {
                    func_800E3568_ovl1(6);
                } else if (D_800A9478.unk104 & 4) {
                    func_800E3568_ovl1(7);
                } else if (D_800A9478.unk104 & 8) {
                    func_800E3568_ovl1(8);
                }
            } else if (D_800A9478.unk104 & 0x100) {
                if (D_800A9478.unk104 & 1) {
                    func_800E3568_ovl1(9);
                } else if (D_800A9478.unk104 & 4) {
                    func_800E3568_ovl1(11);
                } else if (D_800A9478.unk104 & 8) {
                    func_800E3568_ovl1(12);
                } else if (D_800A9478.unk104 & 2) {
                    func_800E3568_ovl1(10);
                }
            } else if (D_800A9478.unk104 & 0x200) {
                func_800E3568_ovl1(13);
            } else if (D_800A9478.unk104 & 1) {
                func_800E3568_ovl1(0);
            } else if (D_800A9478.unk104 & 4) {
                func_800E3568_ovl1(2);
            } else if (D_800A9478.unk104 & 8) {
                func_800E3568_ovl1(3);
            } else if (D_800A9478.unk104 & 2) {
                func_800E3568_ovl1(1);
            } else if (D_800A9478.unk104 & 0x10) {
                func_800E3568_ovl1(4);
            }
            break;
        }
    }
}
