#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_801581E8_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_801581E8 D_801581E8_ovl3
#endif

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    Vec3 pos;
    Vec3 rot;
    f32 scale;
} Place;

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Anim;

#ifdef TARGET_PC
/* PC: the entry and its definition are port_decls.h's MenuEntry and MenuEntryDef. */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
#else
typedef struct {
    u8 pad0[0x10];
    Gfx *unk10;
    Anim *unk14;
    u8 unk18;
    u8 pad19[3];
    u8 unk1C[0x40]; /* Mtx */
} Node;

typedef struct {
    u8 pad0[0x14];
    u16 unk14;
} ItemDef;

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[7];
    s16 unk5E;
    u8 pad60[4];
    ItemDef *unk64;
    u8 pad68[4];
    Node *unk6C;
} Part;
#endif

typedef struct {
    u8 pad0[4];
    s8 unk4;
    s8 unk5;
} S800A945C;

extern Gfx *D_80155630;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800F3930 */
extern Gfx D_800F3930[];
#endif
extern s16 D_800457A4;
extern s8 D_801581E8;
extern S800A945C D_800A945C;
extern Vec3 D_80150D44[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_80035D50(void *, f32, f32, f32, f32, f32, f32, f32);
void func_80106B14_ovl3(Gfx **, Part *, s32, s32);

/* func_80107498_ovl3 - name: drawMenuEntryNode(entry, place, flags, x, y)
 *
 * Draws an entry that has a draw node (+0x6C) and is visible (alpha +0x56 not 0): points the node's display list at
 * the menus' list cursor D_80155630, sets its matrix from place (func_80035D50: rotation, scale and position, moved by
 * D_80150D44[1] in game mode 8 on some screens, or by D_80150D44[n % 3] with n = D_800A945C + 5 when that is not
 * negative), turns its animation (+0x24 of the node's +0x14) by the entry's +0x5E, then writes the render modes, the
 * colours (alpha from +0x56) and the entry itself (func_80106B14_ovl3) and an end. An invisible entry's node draws
 * overlay 1's list D_800F3930 and is hidden instead.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   entry      one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *              hides it), +0x60 what it shows.
 *
 * Worth knowing:
 *   - flags bit 1 turns the animation back by 2048 more.
 *   - An entry with alpha 0xFF whose definition lacks flag 0x800 is drawn opaque (the other render mode, inferred).
 */
#ifdef TARGET_PC
/* PC: the entry's draw node is port_decls.h's MenuDrawNode, whose scene node (port.h's SceneNode) names the
 * display list (+0x10) dl, the work block (+0x14) work and the local matrix (+0x1C) local */
void func_80107498_ovl3(Part *part, Place *place, s32 flags, s32 arg3, s32 arg4) {
    f32 scale;

    if (part->unk6C != NULL) {
        if (part->unk56 != 0) {
            part->unk6C->node.dl = D_80155630;
            part->unk6C->node.unk18 &= 0x7F;
            scale = 1.0f;
            if (func_801091F0_ovl3() == 8 && (D_800457A4 == 0x15 || D_800457A4 == 0x16 || D_800457A4 == 0x17 || D_800457A4 == 0x12 || D_800457A4 == 0x14)) {
                func_80035D50(part->unk6C->node.local, place->rot.x, place->rot.y, place->rot.z, place->scale * scale,
                              scale * (place->scale + place->pos.x + D_80150D44[1].x),
                              scale * (place->scale + place->pos.y + D_80150D44[1].y),
                              scale * (place->scale + place->pos.z + D_80150D44[1].z));
            } else if (func_801091F0_ovl3() == 2 && D_801581E8 != 0) {
                func_80035D50(part->unk6C->node.local, place->rot.x, place->rot.y, place->rot.z, place->scale * scale,
                              scale * place->scale + place->pos.x,
                              scale * place->scale + place->pos.y,
                              scale * place->scale + place->pos.z);
            } else if (D_800A945C.unk5 < 0) {
                func_80035D50(part->unk6C->node.local, place->rot.x, place->rot.y, place->rot.z, place->scale * scale,
                              scale * place->scale + place->pos.x,
                              scale * place->scale + place->pos.y,
                              scale * place->scale + place->pos.z);
            } else {
                s8 n = D_800A945C.unk5;

                func_80035D50(part->unk6C->node.local, place->rot.x, place->rot.y, place->rot.z, place->scale * scale,
                              scale * (place->scale + place->pos.x + D_80150D44[n % 3].x),
                              scale * (place->scale + place->pos.y + D_80150D44[n % 3].y),
                              scale * (place->scale + place->pos.z + D_80150D44[n % 3].z));
            }
            part->unk6C->node.work->unk24 = part->unk5E << 10;
            if (flags & 2) {
                part->unk6C->node.work->unk24 -= 2048.0f;
            }
            GW(D_80155630++, 0xE7000000, 0);
            if (part->unk56 == 0xFF && !(part->unk64->unk14 & 0x800)) {
                GW(D_80155630++, 0xE200001C, 0x0F0A4000);
                GW(D_80155630++, 0xE2001E01, 0);
            } else {
                GW(D_80155630++, 0xE200001C, 0x504240);
                GW(D_80155630++, 0xE2001E01, 0);
            }
            GW(D_80155630++, 0xFB000000, 0xFF);
            GW(D_80155630++, 0xFA000000, part->unk56);
            func_80106B14_ovl3(&D_80155630, part, arg3, arg4);
            GW(D_80155630++, 0xDF000000, 0);
        } else {
            part->unk6C->node.dl = D_800F3930;
            part->unk6C->node.unk18 |= 0x80;
        }
    }
}
#else
void func_80107498_ovl3(Part *part, Place *place, s32 flags, s32 arg3, s32 arg4) {
    f32 scale;

    if (part->unk6C != NULL) {
        if (part->unk56 != 0) {
            part->unk6C->unk10 = D_80155630;
            part->unk6C->unk18 &= 0x7F;
            scale = 1.0f;
            if (func_801091F0_ovl3() == 8 && (D_800457A4 == 0x15 || D_800457A4 == 0x16 || D_800457A4 == 0x17 || D_800457A4 == 0x12 || D_800457A4 == 0x14)) {
                func_80035D50(part->unk6C->unk1C, place->rot.x, place->rot.y, place->rot.z, place->scale * scale,
                              scale * (place->scale + place->pos.x + D_80150D44[1].x),
                              scale * (place->scale + place->pos.y + D_80150D44[1].y),
                              scale * (place->scale + place->pos.z + D_80150D44[1].z));
            } else if (func_801091F0_ovl3() == 2 && D_801581E8 != 0) {
                func_80035D50(part->unk6C->unk1C, place->rot.x, place->rot.y, place->rot.z, place->scale * scale,
                              scale * place->scale + place->pos.x,
                              scale * place->scale + place->pos.y,
                              scale * place->scale + place->pos.z);
            } else if (D_800A945C.unk5 < 0) {
                func_80035D50(part->unk6C->unk1C, place->rot.x, place->rot.y, place->rot.z, place->scale * scale,
                              scale * place->scale + place->pos.x,
                              scale * place->scale + place->pos.y,
                              scale * place->scale + place->pos.z);
            } else {
                s8 n = D_800A945C.unk5;

                func_80035D50(part->unk6C->unk1C, place->rot.x, place->rot.y, place->rot.z, place->scale * scale,
                              scale * (place->scale + place->pos.x + D_80150D44[n % 3].x),
                              scale * (place->scale + place->pos.y + D_80150D44[n % 3].y),
                              scale * (place->scale + place->pos.z + D_80150D44[n % 3].z));
            }
            part->unk6C->unk14->unk24 = part->unk5E << 10;
            if (flags & 2) {
                part->unk6C->unk14->unk24 -= 2048.0f;
            }
            GW(D_80155630++, 0xE7000000, 0);
            if (part->unk56 == 0xFF && !(part->unk64->unk14 & 0x800)) {
                GW(D_80155630++, 0xE200001C, 0x0F0A4000);
                GW(D_80155630++, 0xE2001E01, 0);
            } else {
                GW(D_80155630++, 0xE200001C, 0x504240);
                GW(D_80155630++, 0xE2001E01, 0);
            }
            GW(D_80155630++, 0xFB000000, 0xFF);
            GW(D_80155630++, 0xFA000000, part->unk56);
            func_80106B14_ovl3(&D_80155630, part, arg3, arg4);
            GW(D_80155630++, 0xDF000000, 0);
        } else {
            part->unk6C->unk10 = D_800F3930;
            part->unk6C->unk18 |= 0x80;
        }
    }
}
#endif
