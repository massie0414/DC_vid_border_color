/*
 * vid_border_color サンプル
 *
 * KallistiOS の vid_border_color() を使って、画面の「ボーダー（外枠）」の
 * 色を変更するサンプルプログラムです。
 *
 * 操作方法:
 *   D-pad 左右 : プリセット色を切り替え
 *   A ボタン    : 自動で色が変化するモード（虹色）の ON/OFF
 *   Start       : 終了（元のボーダー色に戻して終了）
 */

#include <kos.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    const char *name;
    uint8_t r, g, b;
} color_preset_t;

static const color_preset_t presets[] = {
    { "BLACK",   0x00, 0x00, 0x00 },
    { "RED",     0xff, 0x00, 0x00 },
    { "GREEN",   0x00, 0xff, 0x00 },
    { "BLUE",    0x00, 0x00, 0xff },
    { "YELLOW",  0xff, 0xff, 0x00 },
    { "CYAN",    0x00, 0xff, 0xff },
    { "MAGENTA", 0xff, 0x00, 0xff },
    { "WHITE",   0xff, 0xff, 0xff },
    { "ORANGE",  0xff, 0x80, 0x00 },
};
#define NUM_PRESETS (int)(sizeof(presets) / sizeof(presets[0]))

/* 0..1535 の値から虹色 (色相) を作る */
static void hue_to_rgb(int h, uint8_t *r, uint8_t *g, uint8_t *b) {
    int seg = h / 256;
    int t   = h % 256;

    switch(seg) {
        case 0:  *r = 255;     *g = t;       *b = 0;       break;
        case 1:  *r = 255 - t; *g = 255;     *b = 0;       break;
        case 2:  *r = 0;       *g = 255;     *b = t;       break;
        case 3:  *r = 0;       *g = 255 - t; *b = 255;     break;
        case 4:  *r = t;       *g = 0;       *b = 255;     break;
        default: *r = 255;     *g = 0;       *b = 255 - t; break;
    }
}

/*
 * vid_border_color() でボーダー色を設定し、直前のボーダー色を返す。
 *
 * Flycast には「ボーダー色がちょうど純粋な青 (0x0000FF) のときは黒で描画する」
 * という特定ゲーム向けの回避処理があり、R=0 G=0 B=255 を指定すると
 * ボーダーが黒く表示されてしまう。実機では問題ないが、Flycast でも青く
 * 見えるように、その場合だけ B を 254 にして設定する（見た目はほぼ同じ）。
 * 実際に設定した値が分かるよう、r/g/b は書き換えて呼び出し元に返す。
 */
static uint32_t set_border(uint8_t *r, uint8_t *g, uint8_t *b) {
    if(*r == 0 && *g == 0 && *b == 0xff)
        *b = 0xfe;

    return vid_border_color(*r, *g, *b);
}

/* 画面中央（フレームバッファ）に情報を表示する */
static void draw_info(uint8_t r, uint8_t g, uint8_t b, uint32_t old_color,
                      const char *mode) {
    /* フレームバッファは暗い灰色で塗る。ボーダーとの違いが分かるように */
    vid_clear(0x20, 0x20, 0x20);

    bfont_draw_str_vram_fmt(40,  40, true, "KallistiOS vid_border_color() sample");
    bfont_draw_str_vram_fmt(40, 100, true, "Mode   : %s", mode);
    bfont_draw_str_vram_fmt(40, 136, true, "Border : R=%3u G=%3u B=%3u", r, g, b);
    bfont_draw_str_vram_fmt(40, 172, true, "Return : 0x%06lx (old color)",
                            (unsigned long)(old_color & 0xffffff));

    bfont_draw_str_vram_fmt(40, 260, true, "D-pad L/R : change preset");
    bfont_draw_str_vram_fmt(40, 296, true, "A         : rainbow on/off");
    bfont_draw_str_vram_fmt(40, 332, true, "Start     : exit");
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    int  preset    = 1;      /* 最初は RED */
    bool rainbow   = false;
    int  hue       = 0;
    uint32_t prev_buttons = 0;
    bool redraw    = true;

    /* 起動時のボーダー色を覚えておき、終了時に戻す */
    uint32_t initial_color = vid_border_color(0, 0, 0);
    uint32_t last_return   = initial_color;

    /* フレームバッファは RGB565 形式なので、文字色も RGB565 で指定する */
    bfont_set_foreground_color(0xffff);   /* 白 */
    bfont_set_background_color(0x2104);   /* 暗い灰色 (0x20,0x20,0x20) */

    for(;;) {
        uint32_t buttons = 0;

        MAPLE_FOREACH_BEGIN(MAPLE_FUNC_CONTROLLER, cont_state_t, st)
            buttons |= st->buttons;
        MAPLE_FOREACH_END()

        /* 押した瞬間だけ反応させる */
        uint32_t pressed = buttons & ~prev_buttons;
        prev_buttons = buttons;

        if(pressed & CONT_START)
            break;

        if(pressed & CONT_A) {
            rainbow = !rainbow;
            redraw = true;
        }

        if(!rainbow) {
            if(pressed & CONT_DPAD_RIGHT) {
                preset = (preset + 1) % NUM_PRESETS;
                redraw = true;
            }
            if(pressed & CONT_DPAD_LEFT) {
                preset = (preset + NUM_PRESETS - 1) % NUM_PRESETS;
                redraw = true;
            }
        }

        uint8_t r, g, b;
        const char *mode;

        if(rainbow) {
            hue = (hue + 8) % (256 * 6);
            hue_to_rgb(hue, &r, &g, &b);
            mode = "RAINBOW";
            redraw = true;
        }
        else {
            r = presets[preset].r;
            g = presets[preset].g;
            b = presets[preset].b;
            mode = presets[preset].name;
        }

        /* ここがメイン: ボーダー色を設定する。戻り値は直前のボーダー色 (RGB888) */
        if(redraw) {
            last_return = set_border(&r, &g, &b);
            vid_waitvbl();
            draw_info(r, g, b, last_return, mode);
            redraw = false;
        }
        else {
            vid_waitvbl();
        }
    }

    /* 起動時のボーダー色に戻す */
    vid_border_color((initial_color >> 16) & 0xff,
                     (initial_color >> 8) & 0xff,
                     initial_color & 0xff);

    return 0;
}
