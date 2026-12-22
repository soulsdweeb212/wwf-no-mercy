#include "common.h"

typedef struct Game {
    char pad0[0x104];
    s32 unk104;
} Game;

extern Game D_800A9478;

#ifdef TARGET_PC
/* PC: the N64 function is void. In a team match it leaves func_8011298C_ovl3's result in v0, otherwise
 * func_8010AC98_ovl3's, which it calls with no argument: its own a0 (index) reaches it unchanged (no instruction on
 * that path writes a0). Its callers read v0 as the text's address. The PC passes index on and returns the address
 * (port_decls.h declares func_8010AC98_ovl3 and func_8010ACD4_ovl3, which return their texts, and
 * func_8011298C_ovl3). */
u8 *func_8010AD64_ovl3(s32 index) {
    if (D_800A9478.unk104 & 2) {
        u8 *firstText = func_8010ACD4_ovl3(index * 2);
        u8 *secondText = func_8010ACD4_ovl3((index * 2) | 1);
        u8 *joinedText = func_8011298C_ovl3(firstText, secondText);
        return joinedText;
    }
    u8 *text = func_8010AC98_ovl3(index);
    return text;
}
#else
void func_8010AC98_ovl3();
s32 func_8010ACD4_ovl3(s32);
u8 *func_8011298C_ovl3(u8 *, u8 *);

void func_8010AD64_ovl3(s32 arg0) {
    if (D_800A9478.unk104 & 2) {
        func_8011298C_ovl3(func_8010ACD4_ovl3(arg0 * 2), func_8010ACD4_ovl3((arg0 * 2) | 1));
        return;
    }
    func_8010AC98_ovl3();
}
#endif
