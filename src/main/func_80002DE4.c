/* func_80002DE4 - name: sendDisplayList(frame, end, last, useRej)
 *
 * Ends the display list being built and hands it to the graphics chips as a graphics task, then switches to the other
 * of the two list buffers. Only caller: func_80002FA4.
 *
 * Terms:
 *   RSP        the N64 chip that runs a small program (the microcode) to turn 3D points into screen triangles.
 *   RDP        the chip that paints the triangles' pixels.
 *   microcode  the RSP's program. This game uses two: F3DEX (normal) and F3DLX.Rej, which is cheaper because it drops
 *              a whole triangle that reaches far off the screen instead of cutting it at the edge.
 *
 *     end: gDPFullSync (E9), gSPEndDisplayList (DF)
 *     task = the OSScTask at +0x2EE0 of the buffer D_8005D8E0[D_80043610]:
 *         OSTask: type 1 (M_GFXTASK), flags 2 (OS_TASK_DP_WAIT), boot code func_80040380 (0xD0 bytes),
 *                 microcode F3DEX xbus 2.08 (code D_800410B0, data D_80054FD0), or F3DLX.Rej xbus 2.08 (D_80042450,
 *                 D_800553F0) when useRej is not 0; sizes 0x1000 and 0x800; DRAM stack D_8005D8F0 (0x400 bytes),
 *                 yield buffer D_8005DCF0 (0xC00), no output buffer; data = the buffer, data_size = its commands * 8
 *         next = 0; flags 3 (needs RSP and RDP), or 0x63 when last (also last task, swap buffer); framebuffer = *frame
 *     osWritebackDCache(&D_8005D8E0[D_80043610], 0x2F58);
 *     func_800005E0(task);                                    to the graphics task thread
 *     D_80043610 = (D_80043610 + 1) % 2;                      the next list goes into the other buffer
 *
 * Worth knowing:
 *   - The graphics task thread func_800010F4 shows the frame buffer (osViSwapBuffer) after a task with flag 0x40.
 *   - In a match a frame's five tasks use F3DEX, F3DLX.Rej, F3DEX, F3DLX.Rej, F3DEX (backstage three: E R E), seen in
 *     Project64. The ropes (func_80021F38) and the near parts of backstage rooms are in the Rej tasks. With clip ratio
 *     2 (func_80002BB4), Rej drops every triangle with a corner more than twice the screen away, so on the N64 a
 *     rope close to the camera has gaps.
 *   - Both microcodes' data start the other settings at EF080CFF 00000000 (+0xC8: point sampling, which segment 1's
 *     list changes); their names ("RSP Gfx ucode F3DEX ...") are at +0x138.
 *   - The cache write-back is given the address of the pointer, not of the buffer. That does no harm: with a length
 *     of 0x2000 or more it writes back the whole data cache (notes/facts_main/hand_h2.md).
 *   - The task's done message (+0x50 and +0x54: the mailbox D_80060AA8 and message 2) was set by func_80001340. */
#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct { u32 w0, w1; } Gfx;
#endif
#ifndef TARGET_PC /* on PC, the records are port.h's GfxBuffer and GfxTask */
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
#endif
extern s16 D_80043610;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8005D8E0 */
extern Buf *D_8005D8E0[];
#endif
extern char D_8005D8F0[], D_8005DCF0[], D_800410B0[], D_80042450[], D_80054FD0[], D_800553F0[];
extern char func_80040380[], func_80040450[];
extern void func_80034440(void *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800005E0 */
extern void func_800005E0(void *);
#endif

#ifdef TARGET_PC
/* PC: port_decls.h declares the frame record void *, because each file reads it through a view of its own. */
void func_80002DE4(void *frame, Gfx *arg1, s16 arg2, s16 arg3) {
    FrameRecord *arg0 = frame;
    GfxBuffer *buf;
    GfxTask *m;
    __typeof__(m->task) *t;
    void *hold;
#else
void func_80002DE4(s32 *arg0, Gfx *arg1, s16 arg2, s16 arg3) {
    Buf *buf;
    Msg *m;
    Task *t;
    s32 hold;
#endif

    buf = D_8005D8E0[D_80043610];
#ifdef TARGET_PC
    hold = arg0->buffer;
#else
    hold = *arg0;
#endif
    { Gfx *_g = arg1++; _g->w0 = 0xE9000000; _g->w1 = 0; }
    { Gfx *_g = arg1++; _g->w0 = 0xDF000000; _g->w1 = 0; }
#ifdef TARGET_PC
    m = &buf->task;
#else
    m = &buf->m;
#endif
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
#ifdef TARGET_PC
    m->next = NULL;
    m->flags = (arg2 != 0) ? 0x63 : 3;
    m->framebuffer = hold;
#else
    m->f0 = 0;
    m->f8 = (arg2 != 0) ? 0x63 : 3;
    m->fC = hold;
#endif
#ifdef TARGET_PC
    func_80034440(&D_8005D8E0[D_80043610], sizeof(GfxBuffer));
#else
    func_80034440(&D_8005D8E0[D_80043610], 0x2F58);
#endif
    func_800005E0(m);
    D_80043610 = (s16)(D_80043610 + 1) % 2;
}
