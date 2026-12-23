#include "common.h"

#ifdef TARGET_PC
/* PC: port.h defines Gfx, a 16-byte command; the objects are port_decls.h's LayerObjects. */
typedef LayerObject Obj;
#else
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x10];
    Gfx *unk18;
    u8 *unk1C;
    u8 unk20;
    u8 pad21[0xC3];
    s32 unkE4[8];
    s32 unk104;
    u8 pad108[0x34];
} Obj;
#endif

#define gSPEndDisplayList(pkt) \
    { \
        Gfx *_g = (Gfx *)(pkt); \
        _g->w0 = 0xDF000000; \
        _g->w1 = 0; \
    }

#ifdef TARGET_PC
/* PC: the picture is port.h's SpritePair. */
void func_80140918_ovl5(SpritePair *picture);
#else
void func_80140918_ovl5(s32 *);
#endif
extern Obj *D_8016CA24[2];
extern u8 D_8016CA34;

/* Takes the other set of 0x41 objects and empties it. */
#ifdef TARGET_PC
/* PC: the fields of LayerObject by name. */
void func_80138FF4_ovl5(void) {
    s32 i;
    Obj *p;

    D_8016CA34 ^= 1;
    p = D_8016CA24[D_8016CA34];
    for (i = 0; i < 0x41; p++, i++) {
        p->child = NULL;
        p->next = NULL;
        p->unk104 = 0;
        p->node.unk18 = 0x80;
        gSPEndDisplayList(p->node.dl);
        if (p->node.work != NULL) {
            /* the N64 writes the word 0 at +0x24 of the work block: its float unk24, 0.0 */
            p->node.work->unk24 = 0.0f;
        }
        func_80140918_ovl5(&p->picture);
    }
}
#else
void func_80138FF4_ovl5(void) {
    s32 i;
    Obj *p;

    D_8016CA34 ^= 1;
    p = D_8016CA24[D_8016CA34];
    for (i = 0; i < 0x41; p++, i++) {
        p->unk0 = 0;
        p->unk4 = 0;
        p->unk104 = 0;
        p->unk20 = 0x80;
        gSPEndDisplayList(p->unk18);
        if (p->unk1C != NULL) {
            *(s32 *)(p->unk1C + 0x24) = 0;
        }
        func_80140918_ovl5(p->unkE4);
    }
}
#endif
