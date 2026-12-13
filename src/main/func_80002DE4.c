#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct { u32 w0, w1; } Gfx;
#endif
typedef struct {
    u32 type, flags;
    u32 *ucode_boot; u32 ucode_boot_size;
    u32 *ucode; u32 ucode_size;
    u32 *ucode_data; u32 ucode_data_size;
    u32 *dram_stack; u32 dram_stack_size;
    u32 *output_buff; u32 *output_buff_size;
    void *data_ptr; u32 data_size;
    void *yield_data_ptr; u32 yield_data_size;
} Task;
typedef struct {
    s32 f0, f4, f8; s32 fC;
    Task task;
} Msg;
typedef struct {
    char pad[0x2EE0];
    Msg m;
} Buf;
extern s16 D_80043610;
extern Buf *D_8005D8E0[];
extern char D_8005D8F0[], D_8005DCF0[], D_800410B0[], D_80042450[], D_80054FD0[], D_800553F0[];
extern char func_80040380[], func_80040450[];
extern void func_80034440(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800005E0 */
extern void func_800005E0(void *);
#endif

void func_80002DE4(s32 *arg0, Gfx *arg1, s16 arg2, s16 arg3) {
    Buf *buf;
    Msg *m;
    Task *t;
    s32 hold;

    buf = D_8005D8E0[D_80043610];
    hold = *arg0;
    { Gfx *_g = arg1++; _g->w0 = 0xE9000000; _g->w1 = 0; }
    { Gfx *_g = arg1++; _g->w0 = 0xDF000000; _g->w1 = 0; }
    m = &buf->m;
    t = &m->task;
    t->type = 1;
    t->flags = 2;
    t->ucode_boot = (u32 *)func_80040380;
    t->ucode_boot_size = func_80040450 - func_80040380;
    t->yield_data_ptr = D_8005DCF0;
    t->output_buff = 0;
    t->output_buff_size = 0;
    t->yield_data_size = 0xC00;
    if (arg3 == 0) {
        t->ucode = (u32 *)D_800410B0;
        t->ucode_data = (u32 *)D_80054FD0;
    } else {
        t->ucode = (u32 *)D_80042450;
        t->ucode_data = (u32 *)D_800553F0;
    }
    t->ucode_size = 0x1000;
    t->ucode_data_size = 0x800;
    t->dram_stack = (u32 *)D_8005D8F0;
    t->dram_stack_size = 0x400;
    t->data_ptr = D_8005D8E0[D_80043610];
    t->data_size = (s16)(arg1 - (Gfx *)D_8005D8E0[D_80043610]) * sizeof(Gfx);
    m->f0 = 0;
    m->f8 = (arg2 != 0) ? 0x63 : 3;
    m->fC = hold;
    func_80034440(&D_8005D8E0[D_80043610], 0x2F58);
    func_800005E0(m);
    D_80043610 = (s16)(D_80043610 + 1) % 2;
}
