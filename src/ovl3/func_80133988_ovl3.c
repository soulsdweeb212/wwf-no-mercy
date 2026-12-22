#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 4 uses 0x8014FC18 for a variable of its own; overlay 3's is D_8014FC18_ovl3. Overlay 1's files name the
 * menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own); overlay 3 uses the same name. */
#define D_8014FC18 D_8014FC18_ovl3
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    u8 pad4F[0x50 - 0x4F];
    s16 unk50;
    u8 pad52[0x56 - 0x52];
    u8 unk56;
    u8 pad57[0x5A - 0x57];
    u16 unk5A;
    s16 unk5C;
    u8 pad5E[0x60 - 0x5E];
    u16 unk60;
    u16 unk62;
    void *unk64;
    void *unk68;
    u8 pad6C[0x74 - 0x6C];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    u8 pad7C[0x88 - 0x7C];
} Part;
#endif

typedef struct {
    u8 pad0[8];
#ifdef TARGET_PC
    /* PC: the 12 option values (D_800AA044 holds a copy); the variable ends at D_80091CB4. */
    u8 unk8[12];
#else
    u8 unk8[0x20];
#endif
} Unk80091CA0;

extern u16 *D_8014FC18[];
#ifdef TARGET_PC
/* PC: D_80159D0C is a place inside the screens D_80158360 (port_decls.h). */
#define D_80159D0C (D_80158360[21].unk14)
#else
extern Part *D_80159D0C;
#endif
extern Unk80091CA0 D_80091CA0;
s32 func_80133308_ovl3(void);
#ifdef TARGET_PC
/* PC: func_80133434_ovl3 returns a u16, as its definition does. */
u16 func_80133434_ovl3(Part *, s32);
#else
s32 func_80133434_ovl3(Part *, s32);
#endif
s16 func_80107968_ovl3(Part *, s32);

s32 func_80133988_ovl3(s32 arg0) {
    s32 n = func_80133308_ovl3();
    u16 *list = D_8014FC18[((u32)n >> 8) & 0xFF];
    Part *p;
    s32 i;
    s32 j;
    s32 r;

    n &= 0xFF;
    p = D_80159D0C;
    j = 0;
    for (i = 0; i < n; i++, list++) {
        p->unk4C = p->unk4D = p->unk4E = D_80091CA0.unk8[func_80133434_ovl3(p, *list)];
        p->unk50 = func_80107968_ovl3(p, p->unk4E);
        if (arg0 != 0) {
            p->unk56 = 0xFF;
        }
        p->unk4A &= 0xFFF0;
        p++;
        j++;
    }
    r = j;
    for (; j < 12; j++, p++) {
        p->unk60 = 0xFFFF;
        p->unk4A |= 1;
    }
    return r;
}
