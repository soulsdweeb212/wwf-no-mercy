#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015832C_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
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
extern s16 D_801590CC;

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
