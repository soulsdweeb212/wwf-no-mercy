#include "common.h"

typedef struct {
    char name[0x15];
    char shortName[0xB];
    char alias[0x11];
    u8 parts[0x17]; /* packed */
    u16 weight;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
} Profile; /* 0x4E bytes */

typedef struct {
    u8 moves[0xB8]; /* packed */
    u8 params[0x20]; /* packed */
} Data; /* 0xD8 bytes */

typedef struct { s8 x, y, z; } Size;

typedef struct {
    s8 b[0x3C];
    Size size;
} Parts; /* 0x3F bytes */

typedef struct {
    s16 value;
    s8 unk2;
    s8 unk3;
    s8 unk4;
} Slot; /* 6 bytes */

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E[4];
    s16 unk46[4];
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    s16 unk54[13];
} Params; /* 0x6E bytes */

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800007D4, func_8000093C, func_8001AC44, func_80005EFC, and func_8000B530 and
 * func_8000B5E8, which return the records' addresses as u8 *. */
void func_8001A9A0(Parts *, u8 *);
#else
void *func_800007D4(s32);
void func_8000093C(void *);
Profile *func_8000B530(s32, s32);
Data *func_8000B5E8(s32);
void func_8001AC44(u8 *, Parts *);
void func_8001A9A0(Parts *, u8 *);
void func_80005EFC(u8 *, Slot *, u8 *, Params *);
#endif
void func_80005EC0(Slot *, u8 *, Params *, u8 *);
void bcopy(void *, void *, s32);
s32 func_8003D7C0(char *);

#define copystr(src, dst) bcopy(src, dst, func_8003D7C0(src) + 1)

void func_801256FC_ovl5(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s8 *arg4) {
    Parts fromParts;
    Parts parts;
    Size size;
    Slot *fromSlots = func_800007D4(0x124 * sizeof(Slot));
    Slot *slots = func_800007D4(0x124 * sizeof(Slot));
    Params *fromParams = func_800007D4(sizeof(Params));
    Params *params = func_800007D4(sizeof(Params));
#ifdef TARGET_PC
    /* PC: func_8000B530 returns the bytes of the wrestler's record, which this file reads as a Profile. */
    Profile *from = (Profile *)func_8000B530(arg2, arg3);
    Profile *to = (Profile *)func_8000B530(arg0, arg1);
#else
    Profile *from = func_8000B530(arg2, arg3);
    Profile *to = func_8000B530(arg0, arg1);
#endif
    Data *data;
    s32 i;

    func_8001AC44(from->parts, &fromParts);
    func_8001AC44(to->parts, &parts);
#ifdef TARGET_PC
    /* PC: as above, func_8000B5E8's bytes are a Data; func_80005EFC writes the settings as the s16 of a Params. */
    data = (Data *)func_8000B5E8(arg2);
    func_80005EFC(data->moves, fromSlots, data->params, (s16 *)fromParams);
    data = (Data *)func_8000B5E8(arg0);
    func_80005EFC(data->moves, slots, data->params, (s16 *)params);
#else
    data = func_8000B5E8(arg2);
    func_80005EFC(data->moves, fromSlots, data->params, fromParams);
    data = func_8000B5E8(arg0);
    func_80005EFC(data->moves, slots, data->params, params);
#endif
    if (arg4[0] == 1) {
        copystr(from->name, to->name);
        copystr(from->shortName, to->shortName);
        copystr(from->alias, to->alias);
        to->weight = from->weight;
        to->unk4A = from->unk4A;
        to->unk4B = from->unk4B;
        to->unk4C = from->unk4C;
        parts.size = fromParts.size;
    }
    if (arg4[1] == 1) {
        size = parts.size;
        parts = fromParts;
        parts.size = size;
    }
    if (arg4[2] == 1) {
        bcopy(fromSlots, slots, 0x124 * sizeof(Slot));
    }
    if (arg4[3] == 1) {
        params->unk2 = fromParams->unk2;
        params->unk10 = fromParams->unk10;
        params->unk6 = fromParams->unk6;
        params->unkE = fromParams->unkE;
        params->unk16 = fromParams->unk16;
        params->unk18 = fromParams->unk18;
        params->unk1A = fromParams->unk1A;
        params->unk1C = fromParams->unk1C;
        params->unk1E = fromParams->unk1E;
        params->unk20 = fromParams->unk20;
        params->unk22 = fromParams->unk22;
        params->unk26 = fromParams->unk26;
        params->unk12 = fromParams->unk12;
        params->unk8 = fromParams->unk8;
        params->unk4 = fromParams->unk4;
        params->unk50 = fromParams->unk50;
    }
    if (arg4[4] == 1) {
        params->unk2A = fromParams->unk2A;
        params->unk2C = fromParams->unk2C;
        params->unk2E = fromParams->unk2E;
        params->unk30 = fromParams->unk30;
        params->unk32 = fromParams->unk32;
        params->unk34 = fromParams->unk34;
        params->unk36 = fromParams->unk36;
        params->unk38 = fromParams->unk38;
        params->unk3A = fromParams->unk3A;
        params->unk3C = fromParams->unk3C;
    }
    if (arg4[5] == 1) {
        for (i = 0; i < 4; i++) {
            params->unk3E[i] = fromParams->unk3E[i];
            params->unk46[i] = fromParams->unk46[i];
        }
    }
    if (arg0 != arg2) {
        params->unk52 = 0;
    }
    func_8001A9A0(&parts, to->parts);
#ifdef TARGET_PC
    /* PC: as above. */
    data = (Data *)func_8000B5E8(arg0);
#else
    data = func_8000B5E8(arg0);
#endif
    func_80005EC0(slots, data->moves, params, data->params);
    if (fromSlots != NULL) {
        func_8000093C(fromSlots);
    }
    if (slots != NULL) {
        func_8000093C(slots);
    }
    if (fromParams != NULL) {
        func_8000093C(fromParams);
    }
    if (params != NULL) {
        func_8000093C(params);
    }
}
