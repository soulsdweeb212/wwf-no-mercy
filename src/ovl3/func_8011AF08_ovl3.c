#include "common.h"

typedef struct {
    u8 pad0[0x260];
    s32 unk260;
    u8 pad264[0xB4];
} Man;

extern Man *D_80106128;
extern s32 D_80104CD0;
#ifdef TARGET_PC
/* PC: D_80105B1E is +6 of the first of the three rows of D_80105B18 (0x10 bytes each: the current x, y, z, w, then the
 * next four, as func_800E99D0_ovl1 declares them); D_80105B1E[i * 8] is row i's current w. */
typedef struct {
    s16 x; /* N64 +0x0 */
    s16 y; /* +0x2 */
    s16 z; /* +0x4 */
    s16 w; /* +0x6 */
} Quad;
typedef struct {
    Quad cur;  /* N64 +0x0 */
    Quad next; /* +0x8 */
} Corner;
extern Corner D_80105B18[3];
#else
extern s16 D_80105B1E[];
#endif

void func_8011AF08_ovl3(s32 arg0) {
    Man *man = &D_80106128[arg0];

#ifdef TARGET_PC
    /* PC: row arg0's current w, as above. */
    man->unk260 = D_80104CD0 + D_80105B18[arg0].cur.w;
#else
    man->unk260 = D_80104CD0 + D_80105B1E[arg0 * 8];
#endif
}
