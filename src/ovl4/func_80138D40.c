#include "common.h"

typedef struct { s32 a; s32 b; s32 c; s32 d; u8 pad[0x358-0x10]; } E;
#ifdef TARGET_PC
/* PC: D_80159998 is inside the records at D_80159990. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_80159990[];
#define D_80159998 ((E *)(D_80159990 + 0x8))
#else
extern E D_80159998[];
#endif
typedef struct { u8 pad[8]; s32 f8; s32 idx; u8 pad2[0x8E]; s16 f9E; } S;
void func_80138D40(S *s) {
    if (s->f9E != s->idx) {
        switch (D_80159998[s->idx].d) {
        case 68: case 72: case 74: case 127: case 129:
            s->f8 = D_80159998[D_80159998[s->idx].a].b;
            break;
        case 69: case 73: case 75: case 128: case 130:
            s->f8 = D_80159998[s->idx].a;
            break;
        }
    }
}
