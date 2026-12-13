#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h has the records */
typedef struct { s32 x; s32 p; s32 y; s32 z; s32 q; } E14;
typedef struct { s32 a; s32 b; s32 pad[11]; } E34;
#endif
extern s8 D_800484E0[4];
extern s32 D_800484EC;
extern s8 D_80076588[];
extern s8 D_80076590[][4];
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800767E0 and D_800A4050; bcopy is declared below */
extern E14 D_800767E4[][4];
extern E34 D_800A4070[][28];
void bcopy(s32, s32, s32);
#endif

#ifdef TARGET_PC
void *bcopy(const void *, void *, s32);

#endif
void func_80017190(s16 arg0) {
    u32 i;
    if (D_800484EC != 0) {
        for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
            /* PC: D_800A4070 is the address of the first part's texture field, and D_800767E4 of the first copy's
             * size field. All four buffers are addresses, s32 on the N64. */
            ModelPart *part = &D_800A4050[arg0][D_800484E0[i]];
            TexPart *copy = &D_800767E0[arg0][i];

            bcopy(part->tex, copy->tex, copy->texSize);
            bcopy(part->pal, copy->pal, 0x200);
#else
            bcopy(D_800A4070[arg0][D_800484E0[i]].a, D_800767E4[arg0][i].y, D_800767E4[arg0][i].x);
            bcopy(D_800A4070[arg0][D_800484E0[i]].b, D_800767E4[arg0][i].z, 0x200);
#endif
            D_80076588[arg0] = 0;
            D_80076590[arg0][i] = -1;
        }
    }
}
