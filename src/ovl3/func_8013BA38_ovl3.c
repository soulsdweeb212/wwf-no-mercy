#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_80158360_ovl3 and D_8015832C_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_80158360 D_80158360_ovl3
#define D_8015832C D_8015832C_ovl3
#endif

typedef struct Entry { char pad0[0x34]; } Entry;            /* 0x34 */
typedef struct S800A3E48 {
    char pad0[0x68];
    Entry unk68[1];
} S800A3E48;
typedef struct S800AA050 {
    char pad0[0x34];
    s32 unk34;
} S800AA050;

extern S800A3E48 D_800A3E48;
extern S800AA050 D_800AA050;
extern s16 D_8015832C;
#ifdef TARGET_PC
/* PC: D_801590CC is no variable of its own: it is +0x4 of screen 11 of D_80158360. */
#define D_801590CC (D_80158360[11].unk4)
#else
extern s16 D_801590CC;
#endif

void bzero(void *, s32);
void func_800E37D4_ovl1(void);
void func_8013B57C_ovl3(void);
s32 func_8013BABC_ovl3(s32);

void func_8013BA38_ovl3(void) {
    bzero(&D_800A3E48.unk68[D_800AA050.unk34], sizeof(Entry));
    func_8013BABC_ovl3(0xD);
    func_8013B57C_ovl3();
    func_800E37D4_ovl1();
    D_801590CC = 8;
    if (D_8015832C > 0) {
        D_8015832C--;
    }
}
