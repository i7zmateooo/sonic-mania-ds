#include <nds.h>
#include <stdio.h>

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

    bool title_screen = true;
    bool prompt_visible = true;
    int blink_counter = 0;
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
