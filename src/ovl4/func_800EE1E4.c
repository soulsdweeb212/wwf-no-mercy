#include "common.h"

typedef struct { u8 pad0[2]; u16 w; u8 pad4[6]; u16 w2; u8 padc[0x250]; f32 f; f32 g; u8 pad[0xF4]; } E;
extern u8 D_8016B928;
#ifdef TARGET_PC
/* PC: D_80159A10 is inside the records at D_80159990. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159A10 ((E *)(D_80159990 + 0x80))
#else
extern E D_80159A10[];
#endif
extern s32 D_8009FDEC[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(int);
#endif
void func_8001B08C(int);
void func_8001F1C4(int);
void func_8012DCC0(int);

void func_800EE1E4(u8 *arg0) {
    int i;
    int n;
    u8 t = arg0[0x2FD];
    if (t != 0 && *(s16 *)(arg0 + 0xA4) == t) {
        n = 0;
        if ((*(u16 *)(arg0 + 0x82) & 0x40) && (D_8016B928 & 4)) {
            func_800173C0(0x33);
            func_8001B08C(0);
            D_8016B928 &= 0xFB;
            func_8012DCC0(2);
            n = 1;
            D_8009FDEC[0x7C / 4] |= 0x40;
        }
        if ((*(u16 *)(arg0 + 0x82) & 0x100) && (D_8016B928 & 8)) {
            func_800173C0(0x33);
            func_8001F1C4(0);
            D_8016B928 &= 0xF7;
            func_8012DCC0(3);
            n++;
        }
        if ((*(u16 *)(arg0 + 0x82) & 0x200) && (D_8016B928 & 0x10)) {
            func_800173C0(0x33);
            func_8001F1C4(0);
            D_8016B928 &= 0xEF;
            func_8012DCC0(4);
            n++;
        }
        if (n != 0) {
            for (i = 0; i < 4; i++) {
                if (D_80159A10[i].w & 0x340) {
                    D_80159A10[i].w = 4;
                    D_80159A10[i].w2 |= 0x8000;
                    D_80159A10[i].f = -8.0f;
                    D_80159A10[i].g = -4.0f;
                }
            }
        }
    }
}
