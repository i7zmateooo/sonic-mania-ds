#include <nds.h>
#include <stdio.h>
#include "sonic_sprite.h"

static void draw_title(bool show_prompt) {
    consoleClear();
    iprintf("\x1b[3;5HSONIC MANIA");
    iprintf("\x1b[5;3H Nintendo DS - prototype");
    if (show_prompt) {
        iprintf("\x1b[11;6H%s", "PRESS START");
        iprintf("\x1b[15;2HA / START: continue");
    }
}

int main(void) {
    consoleDemoInit();

    /* Reserve VRAM bank B for main-screen sprite graphics (OBJ). */
    vramSetBankB(VRAM_B_MAIN_SPRITE);

    /* Initialize main-screen OBJ sprites (64x64, 4bpp). */
    oamInit(&oamMain, SpriteMapping_1D_32, false);
    dmaCopy(sonicPalette, SPRITE_PALETTE, sizeof(sonicPalette));
    u16 *sonicGfx = oamAllocateGfx(&oamMain, SpriteSize_64x64, SpriteColorFormat_16Color);
    if (sonicGfx) {
        dmaCopy(sonicFrames[0], sonicGfx, sizeof(sonicFrames[0]));
        oamSet(&oamMain, 0, 96, 72, 0, 0, SpriteSize_64x64,
               SpriteColorFormat_16Color, sonicGfx, -1, false,
               false, false, false, false);
        oamUpdate(&oamMain);
    }

    bool title_screen = true;
    bool prompt_visible = true;
    int blink_counter = 0;
    int anim_counter = 0;
    int frame = 0;
    draw_title(true);

    while (1) {
        swiWaitForVBlank();
        scanKeys();
        u32 keys = keysDown();

        if (title_screen && (keys & (KEY_START | KEY_A))) {
            title_screen = false;
            consoleClear();
            iprintf("\x1b[12;10HREADY");
        }

        if (title_screen) {
            if (sonicGfx) {
                anim_counter++;
                if (anim_counter >= 12) {
                    anim_counter = 0;
                    frame = (frame + 1) & 3;
                    dmaCopy(sonicFrames[frame], sonicGfx, sizeof(sonicFrames[frame]));
                    oamUpdate(&oamMain);
                }
            }
            blink_counter++;
            if (blink_counter >= 30) {
                blink_counter = 0;
                prompt_visible = !prompt_visible;
                draw_title(prompt_visible);
            }
        }
    }
    return 0;
}
