#include "common.h"

typedef struct Vec_80144098 { f32 x, y, z; } Vec;
typedef struct { s32 f0; u8 pad4[0x18]; u16 f1C; u8 pad1E[0x22]; f32 f3C; f32 f40; u8 pad44[0x6C]; } Ent;
#ifdef TARGET_PC
/* PC: these names are inside the records at D_8016AE10. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through the records. */
extern u8 D_8016AE10[];
#define D_8016AE18 ((Ent *)(D_8016AE10 + 0x8))
#define D_8016AE30 ((Ent *)(D_8016AE10 + 0x20))
#define D_8016AE54 ((Ent *)(D_8016AE10 + 0x44))
#define D_8016AE58 ((Ent *)(D_8016AE10 + 0x48))
#else
extern Ent D_8016AE18[];
extern Ent D_8016AE30[];
extern Ent D_8016AE54[];
extern Ent D_8016AE58[];
#endif
extern f64 D_80151EB0, D_80151EB8;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F050 */
s32 func_8012F050(Vec *, Vec *, void *, s32, s32, s32);
#endif
void func_80143B94(s32, void *);
#ifdef TARGET_PC
s32 func_80144098(void *rec0, f32 arg1) {
    /* PC: port_decls.h declares the record void *, because each caller has a type of its own for it. */
    Vec *arg0 = rec0;
#else
s32 func_80144098(Vec *arg0, f32 arg1) {
#endif
    u8 buf[0x60];
    Vec a, b;
    s32 i;
    f32 t;
    a = *arg0;
    b = *arg0;
    a.y = a.y + D_80151EB0;
    b.y = b.y - D_80151EB8;
    for (i = 0; i < 7; i++) {
        if (D_8016AE18[i].f0 == -1) {
            u16 fl = *(u16 *)&D_8016AE30[i];
            if (fl & 4) {
                if (!(fl & 0x4000)) {
                    func_80143B94(i, buf);
                    if (func_8012F050(&a, &b, buf, 0, 0, 0)) return i;
                    if (func_8012F050(&b, &a, buf, 0, 0, 0)) return i;
                    if (func_8012EA74(arg0, &D_8016AE54[i]) < arg1) {
                        t = *(f32 *)&D_8016AE58[i];
                        if (b.y < t && t < a.y) return i;
                    }
                }
            }
        }
    }
    return -1;
}
