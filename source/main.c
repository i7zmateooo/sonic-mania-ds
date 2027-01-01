#include <nds.h>
#include <stdio.h>

/* Diagnostic build: draws a solid red OBJ sprite to test DS sprite hardware. */
static u32 testGfx[512]; /* 64x64 pixels, 4bpp = 2048 bytes */

static void draw_status(bool allocated) {
    consoleClear();
    iprintf("\x1b[2;3HSonic Mania DS - diagnostic");
    iprintf("\x1b[5;2HVRAM B: MAIN SPRITE");
    if (allocated) {
        iprintf("\x1b[7;2HOBJ allocation: OK");
        iprintf("\x1b[9;2HLook for a RED square");
    } else {
        iprintf("\x1b[7;2HOBJ allocation: FAILED");
    }
    iprintf("\x1b[13;2HSTART/A: return to title");
}

int main(void) {
    videoSetMode(MODE_0_2D);
    vramSetBankA(VRAM_A_MAIN_BG);
    vramSetBankB(VRAM_B_MAIN_SPRITE);
    consoleDemoInit();

    oamInit(&oamMain, SpriteMapping_1D_32, false);

    /* Palette index 0 is transparent; index 1 is solid red. */
    SPRITE_PALETTE[0] = RGB15(0, 0, 0);
    SPRITE_PALETTE[1] = RGB15(31, 0, 0);

    for (int i = 0; i < 512; i++) testGfx[i] = 0x11111111;

    u16 *gfx = oamAllocateGfx(&oamMain, SpriteSize_64x64, SpriteColorFormat_16Color);
    if (gfx != NULL) {
        dmaCopy(testGfx, gfx, sizeof(testGfx));
        oamSet(&oamMain, 0, 96, 64, 0, 0,
               SpriteSize_64x64, SpriteColorFormat_16Color,
               gfx, -1, false, false, false, false, false, false);
        oamUpdate(&oamMain);
    }

    draw_status(gfx != NULL);
    while (1) {
        swiWaitForVBlank();
        scanKeys();
        if (keysDown() & (KEY_START | KEY_A)) {
            if (gfx != NULL) oamSetHidden(&oamMain, 0, true);
            oamUpdate(&oamMain);
            consoleClear();
            iprintf("\x1b[10;8HREADY");
        }
    }
    return 0;
}
