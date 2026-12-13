#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct Model_80010314 {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    s8 unk4;
    s8 unk5;
    u8 unk6;
#ifdef TARGET_PC
    /* PC: the record is a model part (port.h's ModelPart). */
    u8 pad7[offsetof(ModelPart, vtx) - 0x7];
    void *vtx;
    u8 *dl1;
    u8 *dl2;
    u8 pad20[sizeof(ModelPart) - offsetof(ModelPart, tex)];
} Model;
_Static_assert(sizeof(Model) == sizeof(ModelPart) && offsetof(Model, dl2) == offsetof(ModelPart, tri),
               "Model's layout");
#else
    u8 pad7[0x14 - 0x7];
    void *vtx;
    u8 *dl1;
    u8 *dl2;
    u8 pad20[0x34 - 0x20];
} Model;
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4, func_8000C398, func_8000CA58 and func_8000E784 */
Gfx *func_800007D4(s32);
void func_8000C398(Model *, s16);
void func_8000CA58(Model *, s16, s16);
void func_8000E784(Model *, s32);
#endif
u32 func_80034AE0(void *);
extern u16 D_80047EB2;

#ifdef TARGET_PC
/* PC: a word is as wide as a pointer, so a 32-bit command word is cast to u32, and an address goes through DL_ADDR.
 * */
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }
#define GFX_ADDR(pkt, a, p) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = DL_ADDR(p); }
#else
#define GFX(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (a); _g->w1 = (b); }
#endif

#ifdef TARGET_PC
/* PC: port_decls.h declares the arrays void *, because the callers have views of their own. */
Gfx *func_80010314(void *parts, void *meshes, void *textures, s16 count) {
    Model *models = parts;
    s16 *arg1 = meshes;
    u16 *arg2 = textures;
#else
Gfx *func_80010314(Model *models, s16 *arg1, u16 *arg2, s16 count) {
#endif
    Gfx *dl;
    Gfx *gfx;
    Model *m;
    u32 i;
    u16 n;

#ifdef TARGET_PC
    /* PC: room for as many commands, which have 8 bytes on the N64 and 16 here. */
    dl = func_800007D4((count * 2 + 8) * sizeof(Gfx));
#else
    dl = func_800007D4(count * 16 + 0x40);
#endif
    m = models;
    for (i = 0; i < count; i++) {
        func_8000C398(m, arg1[i]);
        n = arg2[i];
        if (n != 0) {
            func_8000CA58(m, n + 1, n);
            func_8000E784(m, 1);
        }
        m++;
    }
    gfx = dl;
    GFX(gfx++, 0xE200001C, 0x0F0A7008);
    if (D_80047EB2 == 0) {
        if (models->unk6 != 0) {
            GFX(gfx++, 0xFC15FE2B, 0xFFFFF3F9);
        } else {
            GFX(gfx++, 0xFC127E24, 0xFFFFF3F9);
        }
        GFX(gfx++, 0xE3000A01, 0);
    } else {
        if (models->unk6 != 0) {
            GFX(gfx++, 0xFC15FEA3, 0xF00FF23F);
        } else {
            GFX(gfx++, 0xFC127EA3, 0xF00FF23F);
        }
        GFX(gfx++, 0xE3000A01, 0x100000);
    }
    m = models;
    for (i = 0; i < count; i++) {
        if (arg2[i] != 0 && m->unk1 > 0) {
            if (m->vtx != NULL) {
#ifdef TARGET_PC
                GFX_ADDR(gfx++, 0x01000000 | ((m->unk2 & 0xFF) << 12) | (((m->unk3 + m->unk2) & 0x7F) << 1),
                         m->vtx);
#else
                GFX(gfx++, 0x01000000 | ((m->unk2 & 0xFF) << 12) | (((m->unk3 + m->unk2) & 0x7F) << 1),
                    func_80034AE0(m->vtx));
#endif
            }
            if (m->dl1 != NULL) {
#ifdef TARGET_PC
                GFX_ADDR(gfx++, 0xDE000000, m->dl1);
#else
                GFX(gfx++, 0xDE000000, (u32)(m->dl1 - 0x80000000));
#endif
            } else if (m->dl2 != NULL) {
#ifdef TARGET_PC
                GFX_ADDR(gfx++, 0xDE000000, m->dl2);
#else
                GFX(gfx++, 0xDE000000, (u32)(m->dl2 - 0x80000000));
#endif
            }
        }
        m++;
    }
    GFX(gfx++, 0xDF000000, 0);
    return dl;
}
