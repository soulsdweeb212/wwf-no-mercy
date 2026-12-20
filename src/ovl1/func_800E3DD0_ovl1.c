#include "common.h"

#ifndef TARGET_PC /* on PC, the records are port_decls.h's RunRecord and MatchRules (see below) */
typedef struct S80091C84 { char pad0[4]; s32 unk4; } S80091C84;
typedef struct S80097EC0 { char pad0[8]; s32 unk8; } S80097EC0;
typedef struct S800A9478 {
    char pad0[0x104];
    s32 unk104;
    char pad108[0xA];
    s16 unk112;
} S800A9478;
typedef struct S800A9FD4 { char pad0[0x70]; char unk70[4]; } S800A9FD4;
#endif
typedef struct Saved {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    char unk4[4];
    char unk8[0x30];
    char unk38[4];
} Saved;
typedef struct S800F6134 { char pad0[0x6F90]; Saved unk6F90; } S800F6134;

#ifdef TARGET_PC
/* PC: port_decls.h declares D_80091C84 a TextSlot * (8 bytes here); the s32 that this file reaches at its +4 is the
 * next variable, D_80091C88, which func_800E3960_ovl1 and func_800E3E64_ovl1 name. D_80097EC0 and D_800A9478 are
 * port_decls.h's RunRecord and MatchRules, whose fields at +0x08, +0x104 and +0x112 are the D_80097EC8, D_800A957C
 * and D_800A958A of those two functions, and the fields record at D_800A9FD4 + 0x70 is D_800AA044 (port_decls.h). */
extern s32 D_80091C88;
extern RunRecord D_80097EC0;
extern MatchRules D_800A9478;
#else
extern S80091C84 D_80091C84;
extern S80097EC0 D_80097EC0;
extern S800A9478 D_800A9478;
extern S800A9FD4 D_800A9FD4;
#endif
extern S800F6134 *D_800F6134;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E2838_ovl1 */
void func_800E2838_ovl1(void *, void *);
#endif
void func_800E39EC_ovl1(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E3BC4_ovl1 */
void func_800E3BC4_ovl1(void *);
#endif

/* func_800E3DD0_ovl1 - name: loadBlock6F90()
 *
 * Unpacks the 0x88-byte block at +0x6F90 of the save image: its first four bytes into D_800A957C, D_80097EC8 (-1 for
 * 8 or more), D_80091C88 and D_800A958A (plus 1), its 16 slots (func_800E39EC_ovl1), its 16 entries
 * (func_800E3BC4_ovl1) and its fields record (func_800E2838_ovl1 into D_800AA044, which the code names D_800A9FD4 +
 * 0x70).
 *
 * Worth knowing:
 *   - The N64 C names D_800A957C, D_80097EC8, D_80091C88 and D_800A958A as fields of D_800A9478, D_80097EC0 and
 *     D_80091C84; func_800E3960_ovl1, its twin, uses the plain names.
 */
#ifdef TARGET_PC
/* PC: the same steps; D_80091C84.unk4 is D_80091C88, and D_800A9FD4.unk70 is D_800AA044 (see above). */
void func_800E3DD0_ovl1(void) {
    Saved *saved;

    D_800A9478.unk104 = D_800F6134->unk6F90.unk0;
    D_80091C88 = D_800F6134->unk6F90.unk2;
    D_800A9478.unk112 = D_800F6134->unk6F90.unk3 + 1;
    saved = &D_800F6134->unk6F90;
    if (saved->unk1 >= 8) {
        D_80097EC0.unk8 = -1;
    } else {
        D_80097EC0.unk8 = saved->unk1;
    }
    func_800E39EC_ovl1(saved->unk8);
    func_800E3BC4_ovl1(saved->unk38);
    func_800E2838_ovl1(saved->unk4, D_800AA044);
}
#else
void func_800E3DD0_ovl1(void) {
    Saved *saved;

    D_800A9478.unk104 = D_800F6134->unk6F90.unk0;
    D_80091C84.unk4 = D_800F6134->unk6F90.unk2;
    D_800A9478.unk112 = D_800F6134->unk6F90.unk3 + 1;
    saved = &D_800F6134->unk6F90;
    if (saved->unk1 >= 8) {
        D_80097EC0.unk8 = -1;
    } else {
        D_80097EC0.unk8 = saved->unk1;
    }
    func_800E39EC_ovl1(saved->unk8);
    func_800E3BC4_ovl1(saved->unk38);
    func_800E2838_ovl1(saved->unk4, D_800A9FD4.unk70);
}
#endif
