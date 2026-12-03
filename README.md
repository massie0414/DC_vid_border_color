# DC_vid_border_color

KallistiOS の `vid_border_color()` を使って、ドリームキャストの画面の
**ボーダー（外枠）の色** を変更するサンプルプログラムです。

画面の中央（フレームバッファ）は暗い灰色で塗りつぶし、その外側のボーダー部分の色を
コントローラーで切り替えられます。

## vid_border_color() について

```c
#include <dc/video.h>

uint32_t vid_border_color(uint8_t r, uint8_t g, uint8_t b);
```

| 引数 | 内容 |
| --- | --- |
| `r`, `g`, `b` | ボーダー色の赤・緑・青 (0〜255) |
| 戻り値 | 変更前のボーダー色 (RGB888 形式 `0x00RRGGBB`) |

PowerVR の `PVR_BORDER_COLOR` レジスタに色を書き込む関数です。
フレームバッファの表示領域の外側（ボーダー）がこの色になります。

> **注意:** テレビやモニターによっては、ボーダー部分がほとんど見えない
> （オーバースキャンで隠れる）こともあります。

### Flycast で純粋な青が黒く表示される件

Flycast には、特定のゲームへの対策として **ボーダー色がちょうど `0x0000FF`
（R=0, G=0, B=255）のときは黒で描画する** 処理があります
（Flycast のソース `core/hw/pvr/pvr_regs.h` の `VO_BORDER_COL_type::blue()`）。
そのため `vid_border_color(0, 0, 255)` を呼ぶと、Flycast ではボーダーが黒く見えます。
実機ではきちんと青く表示されます。

このサンプルでは `set_border()` 関数の中で、この組み合わせのときだけ
B を 254 にして設定しています（見た目はほぼ同じ青です）。
画面の `Border :` 欄には実際に設定した値（`B=254`）が表示されます。

## 必要な環境

| 用途 | パス |
| --- | --- |
| コンパイル環境 | [DreamSDK](https://dreamsdk.org/) — `C:\DreamSDK` |
| エミュレーター | [Flycast](https://github.com/flyinghead/flycast) — `C:\flycast\flycast.exe` |

## ファイル構成

| ファイル | 内容 |
| --- | --- |
| `main.c` | サンプルプログラム本体 |
| `Makefile` | KallistiOS 用の Makefile |
| `build.bat` | DreamSDK の環境で `make` を実行するバッチ |
| `run.bat` | ビルドした `border.elf` を Flycast で起動するバッチ |

## ビルド方法

### 方法1: バッチファイル（Windows）

エクスプローラーで `build.bat` をダブルクリックするか、コマンドプロンプトで実行します。

```powershell
.\build.bat
```

`build.bat` は `C:\DreamSDK\opt\dreamsdk\dreamsdk-runner.exe` 経由で `make` を実行します。
成功すると `border.elf` ができます。

中間ファイルを消すときは次のように実行します。

```powershell
.\build.bat clean
```

### 方法2: DreamSDK Shell

スタートメニューから **DreamSDK Shell** を開き、このフォルダーで `make` を実行します。

```sh
cd /c/apps/DC_vid_border_color
make
```

## 実行方法（Flycast）

`run.bat` をダブルクリックすると、Flycast で `border.elf` が起動します。

```powershell
.\run.bat
```

コマンドで直接起動する場合は次のとおりです（Flycast は ELF ファイルを直接読み込めます）。

```powershell
C:\flycast\flycast.exe C:\apps\DC_vid_border_color\border.elf
```

## 操作方法

| ボタン | 動作 |
| --- | --- |
| 方向キー 左 / 右 | ボーダー色のプリセットを切り替え（BLACK, RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA, WHITE, ORANGE） |
| A | 虹色に自動で変化するモードの ON / OFF |
| Start | 終了（起動時のボーダー色に戻します） |

画面には、現在のボーダー色の RGB 値と、`vid_border_color()` の戻り値
（直前のボーダー色）が表示されます。

Flycast でのキーボード割り当ては、Flycast の「設定 → コントロール」で確認・変更できます。

## プログラムのポイント

```c
/* 起動時のボーダー色を覚えておく */
uint32_t initial_color = vid_border_color(0, 0, 0);

/* ボーダー色を変更（戻り値は直前の色） */
last_return = vid_border_color(r, g, b);

/* 終了時に元の色へ戻す */
vid_border_color((initial_color >> 16) & 0xff,
                 (initial_color >> 8) & 0xff,
                 initial_color & 0xff);
```

文字の描画には BIOS フォント (`bfont_draw_str_vram_fmt()`) を使っています。
フレームバッファは RGB565 形式なので、`bfont_set_foreground_color()` /
`bfont_set_background_color()` にも RGB565 の値を渡しています。
