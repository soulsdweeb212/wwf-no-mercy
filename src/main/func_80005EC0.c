#include "common.h"

#ifdef TARGET_PC
/* PC: the types of the definitions of func_800067CC and func_80006B40: addresses, s32 here. func_800067CC reads a
 * third one. */
void func_800067CC(void *, u8 *, u16 *);
void func_80006B40(u16 *, u8 *);
#else
void func_800067CC(s32, s32);
void func_80006B40(s32, s32);
#endif
f32 func_800054E0(f32);
extern u8 D_80043650[];
extern u8 D_8006330C[];
extern u16 D_8006331C;

/* func_80005EC0 - name: packCreated(slots, buf, params, out)
 *
 * Packs the moves (func_800067CC) and the settings (func_80006B40) of a created wrestler into bit strings
 * (inferred from the callers in overlay 5).
 *
 * Worth knowing:
 *   - In C it calls func_800067CC with two arguments; params stays in a2 and is read there as its third.
 */
#ifdef TARGET_PC
/* PC: the four parameters are addresses, s32 on the N64. The N64 C calls func_800067CC with two arguments, but c is
 * still in a2 at the jal (nothing writes a2 before it), and func_800067CC reads its third parameter there: the PC
 * passes c. */
void func_80005EC0(void *a, u8 *b, u16 *c, u8 *d) {
    func_800067CC(a, b, c);
    func_80006B40(c, d);
}
#else
void func_80005EC0(s32 a, s32 b, s32 c, s32 d) {
    func_800067CC(a, b);
    func_80006B40(c, d);
}



#endif
