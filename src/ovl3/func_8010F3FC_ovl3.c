#include "common.h"

typedef struct {
    u8 pad0[0x23C];
    s32 unk23C;
} S800A84F0;

#ifdef TARGET_PC /* PC: the s32 at D_800A84F0 + 0x23C is the variable D_800A872C (as func_800E91A0_ovl1) */
extern s32 D_800A872C;
#else
extern S800A84F0 D_800A84F0;
#endif
extern s32 D_80147F40;
extern s16 D_800457A4;
extern s32 D_801581B0;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
s32 func_800EF24C_ovl1(void);
void func_800030F4(void);
#ifdef TARGET_PC
/* PC: the types of its definition (src/main/func_80017C64.c): it reads song as an s32, which the N64 declaration
 * passes as an s16 (the songs here, -1 to 0x12, are the same in both). */
void func_80017C64(s32 song, s16 vol, s8 flag);
#else
void func_80017C64(s16, s32, s32);
#endif

/* func_8010F3FC_ovl3 - name: playMenuMusic()
 *
 * Starts the menus' song for the screen and game mode (0xE on screens 1 to 4, none on screen 0, 0x10, 0xF or 0x11 by
 * mode, overlay 1's func_800EF24C_ovl1 on 0x17, 8 on 0x18; 0xA or 0x12 for two values of D_800A84F0 + 0x23C) with
 * func_80017C64(song, fade, 0x50), fade 4 for songs 0xE and 0x12, else 0x20. Remembers it in D_801581B0.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   screen     one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *              shown.
 *
 * Worth knowing:
 *   - That func_80017C64 plays a song is inferred from its arguments.
 */
void func_8010F3FC_ovl3(void) {
    s32 song = 0xE;
    s32 fade;

#ifdef TARGET_PC /* PC: D_800A872C, as above */
    if (D_800A872C == 0x2A) {
#else
    if (D_800A84F0.unk23C == 0x2A) {
#endif
        song = 0xA;
#ifdef TARGET_PC /* PC: D_800A872C, as above */
    } else if (D_800A872C == 0x70) {
#else
    } else if (D_800A84F0.unk23C == 0x70) {
#endif
        D_80147F40++;
        song = 0x12;
    } else {
        D_80147F40 = 0;
        switch (func_801091F0_ovl3()) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            song = 0x10;
            break;
        case 7:
        case 8:
            song = 0xF;
            break;
        case 10:
            song = 0x11;
            break;
        }
        switch (D_800457A4) {
        case 1:
        case 2:
        case 3:
        case 4:
            song = 0xE;
            break;
        case 0:
            song = -1;
            break;
        case 0x17:
            song = func_800EF24C_ovl1();
            break;
        case 0x18:
            song = 8;
            break;
        }
    }
    if (D_801581B0 != song) {
        D_801581B0 = song;
    }
    fade = 0x20;
    switch (song) {
    case 0xE:
    case 0x12:
        fade = 4;
        break;
    }
    if (D_80147F40 == 1) {
        func_800030F4();
    }
    if (song >= 0) {
        func_80017C64(song, fade, 0x50);
    }
}
