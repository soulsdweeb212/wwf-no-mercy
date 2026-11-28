#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 *state;
    u8 pad18[0x20 - 0x18];
    s32 delta;
    s32 first;
} ALResampler;

typedef struct {
    s16 fc;
    u8 pad2[0x28 - 0x2];
    s32 *state;
} ALLowPass;

typedef struct {
    u32 input;
    u32 output;
    s16 ffcoef;
    s16 fbcoef;
    s16 gain;
    f32 rsinc;
    f32 rsval;
    s32 rsdelta;
    f32 rsgain;
    ALLowPass *lp;
    ALResampler *rs;
} ALDelay;

typedef struct {
    u8 pad0[0x14];
    s16 *base;
    s16 *input;
    u32 length;
    ALDelay *delay;
    u8 section_count;
} ALFx;

typedef struct {
    u8 pad0[0x24];
    ALFx *fx;
} ALMainBus;

typedef struct {
    u8 pad0[0x34];
    ALMainBus *mainBus;
    u8 pad38[0x40 - 0x38];
    s32 outputRate;
} ALSynth;

typedef struct {
    ALDelay *delay;
    s16 *buf;
    ALResampler *rs;
    s32 *rsState;
    ALLowPass *lp;
    s32 *lpState;
} FxPool;

void func_800308F0(ALLowPass *);
extern ALSynth *D_800A9958;
extern FxPool D_800A9968;
extern f64 D_80055F50;

void func_8002AA90(s32 *param) {
    u16 i;
    u16 j = 0;
    ALDelay *d;
    ALFx *r = D_800A9958->mainBus->fx;

    r->section_count = param[j++];
    r->length = param[j++];
    r->delay = D_800A9968.delay;
    r->input = r->base = D_800A9968.buf;
    for (i = 0; i < r->length; i++) {
        r->base[i] = 0;
    }
    for (i = 0; i < r->section_count; i++) {
        d = &r->delay[i];
        d->input = param[j++];
        d->output = param[j++];
        d->fbcoef = param[j++];
        d->ffcoef = param[j++];
        d->gain = param[j++];
        if (param[j]) {
            d->rsinc = ((((f32)param[j++]) / 1000) * 2.0) / D_800A9958->outputRate;
            d->rsgain = (((f32)param[j++]) / D_80055F50) * (d->output - d->input);
            d->rsval = 1.0f;
            d->rsdelta = 0;
            d->rs = D_800A9968.rs;
            d->rs->state = D_800A9968.rsState;
            d->rs->delta = 0;
            d->rs->first = 1;
        } else {
            d->rs = 0;
            j++;
            j++;
        }
        if (param[j]) {
            d->lp = D_800A9968.lp;
            d->lp->state = D_800A9968.lpState;
            d->lp->fc = param[j++];
            func_800308F0(d->lp);
        } else {
            d->lp = 0;
            j++;
        }
    }
}
