#include "common.h"

#ifdef TARGET_PC
typedef SceneNode A; /* PC: port.h's record, which is larger than on the N64 */
#else
typedef struct { char pad[0xDC]; } A;
#endif
typedef struct { char pad[0x7C]; } B;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80091CC0 */
extern A D_80091CC0[][28];
#endif
extern B D_800A1130[][23];
#ifdef TARGET_PC
/* PC: these names are inside the object at D_800A1130. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
#define D_800A1164 ((float *)((u8 *)D_800A1130 + 0x34))
#define D_800A1178 ((float *)((u8 *)D_800A1130 + 0x48))
#define D_800A1180 ((float *)((u8 *)D_800A1130 + 0x50))
#define D_800A1190 ((float *)((u8 *)D_800A1130 + 0x60))
#define D_800A1194 ((float *)((u8 *)D_800A1130 + 0x64))
#define D_800A1198 ((float *)((u8 *)D_800A1130 + 0x68))
#else
extern float D_800A1164[], D_800A1178[], D_800A1180[], D_800A1190[], D_800A1194[], D_800A1198[];
#endif
void func_80011554(void *, void *, void *, void *);
void func_80011FB8(s16 arg0) {
    u32 i;
    int off;
    for (i = 1; i < 0x17U; i++) {
        if ((u32)(i - 0x14) >= 2U) {
            A *q = &D_80091CC0[arg0][i];
            char *p = (char *)&D_800A1130[arg0][i];
            off = arg0 * 0xB24 + i * 0x7C;
            func_80011554(q, p + 0x48, p + 0x30, p + 0x3C);
            *(float *)((char *)D_800A1190 + off) = *(float *)((char *)D_800A1178 + off);
            *(float *)((char *)D_800A1194 + off) = *(float *)((char *)D_800A1164 + off);
            *(float *)((char *)D_800A1198 + off) = *(float *)((char *)D_800A1180 + off);
        }
    }
}
