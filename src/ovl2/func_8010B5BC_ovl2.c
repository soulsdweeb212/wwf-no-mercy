#include "common.h"

#ifdef TARGET_PC
/* PC: func_80017C64 with the types of its definition, so that the PC passes the song as an s32, as it reads it. */
void func_80017C64(s32 song, s16 vol, s8 flag);
#else
void func_80017C64(s16, s32, s32);
#endif
s32 func_80108CA8_ovl2(s32);
extern s32 D_8009ED18;
extern s32 D_800A872C;
extern s32 D_801064C0;
extern s32 D_80133B84;
extern s32 D_80133B88;

/* func_8010B5BC_ovl2 - name: chooseScreenMusic()
 *
 * Picks the song for the screen number (func_80108CA8_ovl2 for the match screens, 0x41 or none for others, D_80133B84
 * for 0x23, 0x24 and 0x28) and starts it (func_80017C64), or stops the music for the screens it does not know; then
 * adds D_801064C0 to D_80133B88.
 *
 * Worth knowing:
 *   - Its declaration of func_80017C64 cuts the song to 16 bits before the call (sll, sra 16), though the function
 *     reads an s32 (inferred: the songs are below 0x8000, so the cut changes nothing).
 */
void func_8010B5BC_ovl2(void) {
    s32 n = -1;

    switch (D_800A872C) {
    case 0x2: case 0x8: case 0xE: case 0x14:
        n = (D_8009ED18 >= 2) ? 0x41 : 0;
        break;
    case 0x3: case 0x9: case 0xF: case 0x15:
        n = func_80108CA8_ovl2(D_8009ED18);
        break;
    case 0x4: case 0x5: case 0x6: case 0x7:
    case 0xA: case 0xB: case 0xC: case 0xD:
    case 0x10: case 0x11: case 0x12: case 0x13:
    case 0x16: case 0x17: case 0x18: case 0x19:
        n = func_80108CA8_ovl2(D_8009ED18 + 0x200);
        break;
    case 0x1A: case 0x1B: case 0x1C: case 0x1E:
    case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C:
    case 0x50: case 0x52: case 0x55:
    case 0x61: case 0x62: case 0x63:
        n = 0;
        break;
    case 0x23: case 0x24: case 0x28:
        n = D_80133B84;
        break;
    default:
        func_80017C64(0, 0, 0);
        break;
    case 0x1F: case 0x20: case 0x21: case 0x22:
        break;
    }
    if (n >= 0) {
#ifdef TARGET_PC
        /* PC: the N64 declaration above cuts the song to 16 bits (sll and sra by 16) before the function reads its
         * s32 parameter; the PC does the same. */
        s16 song = n;
        func_80017C64(song, 0x20, 0x50);
#else
        func_80017C64(n, 0x20, 0x50);
#endif
    }
    D_80133B88 += D_801064C0;
}
