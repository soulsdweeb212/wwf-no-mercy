#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
void func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
s32 func_8013AB54_ovl5(s32, s32, s32, s32, s32, s32, char *, u32, s32, s32);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
void func_8013EC90_ovl5(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_800030F4(void);
s32 func_800054C0(void);
extern u8 D_80147AAC;
extern s32 D_801507FC;
extern u8 D_80150800;
extern u8 D_80150801;
extern u8 D_80150802;

/* Opens (arg0 = number of the message, arg1 = its group) or closes (arg0 = -1) the message window. */
void func_80136C7C_ovl5(s32 arg0, u8 arg1) {
    s32 i;
    s32 n;

    if (arg0 == -1) {
        D_80147AAC = 0;
        func_801409D4_ovl5(0, 0x3F, 0xF, 5, 0, 0);
        for (i = 0; i < (D_80150800 & 0xF); i++) {
            func_801409D4_ovl5(0, i + 0x40, 0xF, 5, 0, 0);
        }
        if (D_80150800 & 0x10) {
            func_801409D4_ovl5(0, 0x46, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x48, 0xF, 5, 0, 0);
        }
        if (D_80150800 & 0x20) {
            func_801409D4_ovl5(0, 0x46, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x47, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x48, 0xF, 5, 0, 0);
            func_801409D4_ovl5(0, 0x49, 0xF, 5, 0, 0);
        }
        return;
    }
    if (arg0 == 0 || D_80147AAC != 0) {
        return;
    }
    D_80147AAC = 1;
    func_800030F4();
    D_80150802 = 0;
    if (arg1 == 0) {
        switch (arg0) {
        case 1:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x6E, 0xA, 0xA, "No Controller Pak detected.", 5, -1, -1);
            D_80150800 = 0x11;
            break;
        case 5:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x5A, 0xA, 0xA, "Controller Pak detected.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x5A, 0xA, 0xA, "No 'No Mercy' note found.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x64, 0xA, 0xA, "'No Mercy' requires 35 pages", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x6E, 0xA, 0xA, "and 1 note to save.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x43, 0xA0, 0x78, 0xA, 0xA, "Do you wish to create", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x44, 0xA0, 0x82, 0xA, 0xA, "a new note now?", 5, -1, -1);
            D_80150802 = 1;
            D_80150800 = 0x25;
            break;
        case 11:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x55, 0xA, 0xA, "Controller Pak is ", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x5F, 0xA, 0xA, "physically damaged or", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x69, 0xA, 0xA, "an unsupported device", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x43, 0xA0, 0x73, 0xA, 0xA, "is attached.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x44, 0xA0, 0x7D, 0xA, 0xA, "Would you like to repair?", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x45, 0xA0, 0x87, 0xA, 0xA, "(data may be lost)", 5, -1, -1);
            D_80150800 = 0x26;
            D_80150802 = 1;
            break;
        case 7:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x5F, 0xA, 0xA, "Not enough pages on the", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x69, 0xA, 0xA, "Controller Pak to save.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x73, 0xA, 0xA, "'No Mercy' requires 35 pages", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x43, 0xA0, 0x7D, 0xA, 0xA, "and 1 note to save.", 5, -1, -1);
            D_80150800 = 0x14;
            break;
        case 8:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x5F, 0xA, 0xA, "Controller Pak is Full.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x69, 0xA, 0xA, "Game cannot be saved.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x73, 0xA, 0xA, "'No Mercy' requires 35 pages", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x43, 0xA0, 0x7D, 0xA, 0xA, "and 1 note to save.", 5, -1, -1);
            D_80150800 = 0x14;
            break;
        case 10:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x64, 0xA, 0xA, "Controller Pak is corrupt.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x6E, 0xA, 0xA, "Would you like to repair?", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x78, 0xA, 0xA, "(data may be lost)", 5, -1, -1);
            D_80150802 = 1;
            D_80150800 = 0x23;
            break;
        case 0x40:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x5F, 0xA, 0xA, "Rumble Pak detected.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x69, 0xA, 0xA, "Game cannot be saved.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x73, 0xA, 0xA, "Please insert a Controller Pak", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x43, 0xA0, 0x7D, 0xA, 0xA, "to save.", 5, -1, -1);
            D_80150800 = 0x14;
            break;
        default:
            D_80147AAC = 0;
            return;
        }
        D_801507FC = arg0;
    }
    if (arg1 == 1) {
        n = func_800054C0();
        switch (arg0) {
        case 8:
            switch (n) {
            case 1:
                func_8013AB54_ovl5(0, 0x40, 0xA0, 0x69, 0xA, 0xA, "Please insert the Transfer Pak", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x41, 0xA0, 0x73, 0xA, 0xA, "into the controller.", 5, -1, -1);
                D_80150800 = 0x12;
                break;
            case 11:
                func_8013AB54_ovl5(0, 0x40, 0xA0, 0x5A, 0xA, 0xA, "There is something other than", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x41, 0xA0, 0x64, 0xA, 0xA, "the Transfer Pak inserted", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x42, 0xA0, 0x6E, 0xA, 0xA, "into the controller.", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x43, 0xA0, 0x78, 0xA, 0xA, "Please insert the Transfer Pak", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x44, 0xA0, 0x82, 0xA, 0xA, "into the controller.", 5, -1, -1);
                D_80150800 = 0x15;
                break;
            case 4:
                func_8013AB54_ovl5(0, 0x40, 0xA0, 0x5F, 0xA, 0xA, "The Transfer Pak in not", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x41, 0xA0, 0x69, 0xA, 0xA, "inserted properly.", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x42, 0xA0, 0x73, 0xA, 0xA, "Please re-insert the", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x43, 0xA0, 0x7D, 0xA, 0xA, "Transfer Pak", 5, -1, -1);
                D_80150800 = 0x14;
                break;
            case 12:
                func_8013AB54_ovl5(0, 0x40, 0xA0, 0x5F, 0xA, 0xA, "The Gameboy cartridge was", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x41, 0xA0, 0x69, 0xA, 0xA, "removed during access.", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x42, 0xA0, 0x73, 0xA, 0xA, "Please re-insert the cartridge", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x43, 0xA0, 0x7D, 0xA, 0xA, "and try again.", 5, -1, -1);
                D_80150800 = 0x14;
                break;
            case 13:
                func_8013AB54_ovl5(0, 0x40, 0xA0, 0x64, 0xA, 0xA, "The Gameboy cartridge was", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x41, 0xA0, 0x6E, 0xA, 0xA, "inserted again.", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x42, 0xA0, 0x78, 0xA, 0xA, "Accessing again.", 5, -1, -1);
                D_80150800 = 0x13;
                break;
            default:
                D_80147AAC = 0;
                return;
            }
            D_801507FC = n;
            break;
        case 1:
        case 2:
            switch (n) {
            case 1:
                func_8013AB54_ovl5(0, 0x40, 0xA0, 0x69, 0xA, 0xA, "Please insert the Transfer Pak", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x41, 0xA0, 0x73, 0xA, 0xA, "into the controller.", 5, -1, -1);
                D_80150800 = 0x12;
                break;
            case 11:
                func_8013AB54_ovl5(0, 0x40, 0xA0, 0x64, 0xA, 0xA, "There is something other than", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x42, 0xA0, 0x6E, 0xA, 0xA, "the Transfer Pak inserted", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x41, 0xA0, 0x78, 0xA, 0xA, "into the controller.", 5, -1, -1);
                D_80150800 = 0x13;
                break;
            case 4:
                func_8013AB54_ovl5(0, 0x40, 0xA0, 0x5A, 0xA, 0xA, "The connection of the Gameboy", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x41, 0xA0, 0x64, 0xA, 0xA, "cartridge is abnormal.", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x42, 0xA0, 0x6E, 0xA, 0xA, "Please insert the Gameboy", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x43, 0xA0, 0x78, 0xA, 0xA, "version of [No Mercy GBC]", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x43, 0xA0, 0x82, 0xA, 0xA, "into the Transfer Pak.", 5, -1, -1);
                D_80150800 = 0x15;
                break;
            case 12:
                func_8013AB54_ovl5(0, 0x40, 0xA0, 0x64, 0xA, 0xA, "Please insert the Gameboy", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x41, 0xA0, 0x6E, 0xA, 0xA, "versionof [No Mercy GBC]", 5, -1, -1);
                func_8013AB54_ovl5(0, 0x42, 0xA0, 0x78, 0xA, 0xA, "into the Transfer Pak.", 5, -1, -1);
                D_80150800 = 0x13;
                break;
            default:
                D_80147AAC = 0;
                return;
            }
            D_801507FC = n;
            break;
        case 4:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x55, 0xA, 0xA, "The Gameboy version of", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x5F, 0xA, 0xA, "[No Mercy GBC] is not plugged", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x69, 0xA, 0xA, "into the Transfer Pak.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x43, 0xA0, 0x73, 0xA, 0xA, "Please insert the Gameboy", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x44, 0xA0, 0x7D, 0xA, 0xA, "version of [No Mercy GBC]", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x45, 0xA0, 0x87, 0xA, 0xA, "into the Transfer Pak.", 5, -1, -1);
            D_80150800 = 0x16;
            D_801507FC = arg0;
            break;
        case 16:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x5F, 0xA, 0xA, "Due to possibility of the", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x69, 0xA, 0xA, "controller/Transfer Pak being", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x73, 0xA, 0xA, "disconnected during access", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x43, 0xA0, 0x7D, 0xA, 0xA, "accessing again", 5, -1, -1);
            D_80150800 = 0x14;
            D_801507FC = arg0;
            break;
        default:
            D_80147AAC = 0;
            return;
        }
    }
    if (arg1 == 2) {
        switch (arg0) {
        case 1:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x69, 0xA, 0xA, "Are you sure", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x73, 0xA, 0xA, "you want to delete the file?", 5, -1, -1);
            D_80150800 = 0x22;
            break;
        case 2:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x55, 0xA, 0xA, "Controller Pak is ", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x5F, 0xA, 0xA, "physically damaged or", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x69, 0xA, 0xA, "an unsupported device", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x43, 0xA0, 0x73, 0xA, 0xA, "is attached.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x44, 0xA0, 0x7D, 0xA, 0xA, "Would you like to repair?", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x45, 0xA0, 0x87, 0xA, 0xA, "(data may be lost)", 5, -1, -1);
            D_80150800 = 0x26;
            break;
        case 3:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x55, 0xA, 0xA, "This superstar is being used", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x5F, 0xA, 0xA, "in a championship mode.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x69, 0xA, 0xA, "So it can not be overwrote.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x43, 0xA0, 0x73, 0xA, 0xA, "If you want to overwrite it,", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x44, 0xA0, 0x7D, 0xA, 0xA, "please finish your GBC course", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x45, 0xA0, 0x87, 0xA, 0xA, "or start another cource.", 5, -1, -1);
            D_80150800 = 0x16;
            break;
        case 4:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x64, 0xA, 0xA, "Repair Failed.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x6E, 0xA, 0xA, "1P Controller Pak is damaged.", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x78, 0xA, 0xA, "Game cannot be saved.", 5, -1, -1);
            D_80150800 = 0x13;
            break;
        case 5:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x69, 0xA, 0xA, "Do you want to overwrite", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x73, 0xA, 0xA, "the existing file?", 5, -1, -1);
            D_80150800 = 0x22;
            break;
        case 6:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x6E, 0xA, 0xA, "Repair successful.", 5, -1, -1);
            D_80150800 = 0x11;
            break;
        case 7:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x55, 0xA, 0xA, "The deffer Gameboy version of", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x41, 0xA0, 0x5F, 0xA, 0xA, "[No Mercy GBC] is plugged", 5, -1, -1);
            func_8013AB54_ovl5(0, 0x42, 0xA0, 0x69, 0xA, 0xA, "into the Transfer Pak.", 5, -1, -1);
            D_80150800 = 0x13;
            break;
        case 8:
            func_8013AB54_ovl5(0, 0x40, 0xA0, 0x6E, 0xA, 0xA, "Overwrite this Superstar?", 5, -1, -1);
            D_80150800 = 0x21;
            break;
        default:
            D_80147AAC = 0;
            return;
        }
        D_801507FC = -arg0;
    }
    func_8013EC90_ovl5(0, 0x3F, 0xA0, 0x78, 0xC8, 0x64, -1, -1, 0);
    func_801409D4_ovl5(0, 0x3F, 0xA, -5000, 0, 0);
    func_801409D4_ovl5(0, 0x3F, 0x11, 3, 0, 0);
    for (i = 0; i < (D_80150800 & 0xF); i++) {
        func_801409D4_ovl5(0, i + 0x40, 0x11, 3, 0, 0);
        func_801409D4_ovl5(0, i + 0x40, 0xA, -10000, 0, 0);
    }
    if (D_80150800 & 0x10) {
        func_8013AB54_ovl5(0, 0x46, 0xA0, 0x98, 0xE, 0xC, "OK", 5, -1, -1);
        func_801390A8_ovl5(0, 0x48, 0xA0, 0x98, 0x40, 0x10, 0x4A24, 0x4A23, -1, -1, 0);
        func_801409D4_ovl5(0, 0x46, 0xA, -7000, 0, 0);
        func_801409D4_ovl5(0, 0x48, 0xA, -6000, 0, 0);
        func_801409D4_ovl5(0, 0x46, 0x11, 3, 0, 0);
        func_801409D4_ovl5(0, 0x48, 0x11, 3, 0, 0);
        func_801409D4_ovl5(0, 0x48, 0x24, 1, 0, 0);
    }
    if (D_80150800 & 0x20) {
        func_8013AB54_ovl5(0, 0x46, 0x78, 0x98, 0xE, 0xC, "Yes", 5, -1, -1);
        func_801390A8_ovl5(0, 0x48, 0x78, 0x98, 0x40, 0x10, 0x4A24, 0x4A23, -1, -1, 0);
        func_801409D4_ovl5(0, 0x46, 0xA, -7000, 0, 0);
        func_801409D4_ovl5(0, 0x48, 0xA, -6000, 0, 0);
        func_801409D4_ovl5(0, 0x46, 0x11, 3, 0, 0);
        func_801409D4_ovl5(0, 0x48, 0x11, 3, 0, 0);
        func_801409D4_ovl5(0, 0x47, 0x11, 3, 0, 0);
        func_801409D4_ovl5(0, 0x49, 0x11, 3, 0, 0);
        func_801409D4_ovl5(0, 0x48, 0x24, 0, 0, 0);
        func_801409D4_ovl5(0, 0x49, 0x24, 1, 0, 0);
        D_80150801 = 1;
    }
}
