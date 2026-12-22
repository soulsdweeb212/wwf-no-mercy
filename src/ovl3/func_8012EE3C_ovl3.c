#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    u8 pad108[2];
    s16 unk10A;
} Game;

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    u8 pad4D[2];
    u8 unk4F;
    u8 pad50[0x12];
    u16 unk62;
    u8 pad64[0x24];
} Part;
#endif

extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: D_8015B1C4 is a place inside the screens D_80158360 (port_decls.h). */
#define D_8015B1C4 (D_80158360[38].unk14)
#else
extern Part *D_8015B1C4;
#endif

void func_80109264_ovl3(void);

s32 func_8012EE3C_ovl3(void) {
    Part *p = D_8015B1C4;
    Part *q;

    q = &p[9];
    func_80109264_ovl3();
    if (D_800A9478.unk104 & 2) {
        p[9].unk62 = 12;
        D_800A9478.unk10A = 4;
    } else {
        p[9].unk62 = 11;
        D_800A9478.unk10A = 2;
    }
    q->unk4A &= 0xFFF0;
    return 0x1A;
}
