// Browser platform backend for doomgeneric (Emscripten)
#include <stdint.h>
#include <emscripten.h>
#include "doomkeys.h"
#include "doomgeneric.h"

// ---- JS side: canvas drawing + key queue ----
EM_JS(void, js_init, (int w, int h), {
  const c = document.getElementById('c');
  c.width = w; c.height = h;
  Module.ctx = c.getContext('2d');
  Module.img = Module.ctx.createImageData(w, h);
  Module.keyq = [];
  const map = (e) => {
    switch (e.code) {
      case 'ArrowLeft': return 0xac; case 'ArrowRight': return 0xae;
      case 'ArrowUp': return 0xad;   case 'ArrowDown': return 0xaf;
      case 'Comma': return 0xa0;     case 'Period': return 0xa1;   // strafe
      case 'ControlLeft': case 'ControlRight': return 0xa3;        // fire
      case 'Space': return 0xa2;                                   // use
      case 'ShiftLeft': case 'ShiftRight': return 0x80 + 0x36;    // run
      case 'AltLeft': case 'AltRight': return 0x80 + 0x38;        // strafe mod
      case 'Enter': return 13; case 'Escape': return 27;
      case 'Tab': return 9; case 'Backspace': return 0x7f;
      case 'Equal': return 0x3d; case 'Minus': return 0x2d;
    }
    if (/^F([1-9]|1[0-2])$/.test(e.code)) return 0x80 + 0x3b + (parseInt(e.code.slice(1)) - 1);
    if (e.key.length === 1) return e.key.toLowerCase().charCodeAt(0);
    return 0;
  };
  const handler = (down) => (e) => {
    const k = map(e);
    if (!k) return;
    e.preventDefault();
    Module.keyq.push((down ? 1 : 0) << 8 | k);
  };
  window.addEventListener('keydown', handler(true));
  window.addEventListener('keyup', handler(false));
  window.focus();
});

EM_JS(void, js_draw, (uint32_t *buf, int w, int h), {
  // Doom buffer is 0x00RRGGBB per pixel -> canvas wants R,G,B,A bytes
  const src = new Uint32Array(HEAPU8.buffer, buf, w * h);
  const dst = new Uint32Array(Module.img.data.buffer);
  for (let i = 0; i < src.length; i++) {
    const p = src[i];
    dst[i] = 0xff000000 | ((p & 0xff) << 16) | (p & 0xff00) | ((p >> 16) & 0xff);
  }
  Module.ctx.putImageData(Module.img, 0, 0);
});

EM_JS(int, js_get_key, (), {
  return Module.keyq.length ? Module.keyq.shift() : -1;
});

// ---- doomgeneric platform hooks ----
void DG_Init(void) { js_init(DOOMGENERIC_RESX, DOOMGENERIC_RESY); }
void DG_DrawFrame(void) { js_draw(DG_ScreenBuffer, DOOMGENERIC_RESX, DOOMGENERIC_RESY); }
void DG_SleepMs(uint32_t ms) { /* no-op: the browser loop paces us */ }
uint32_t DG_GetTicksMs(void) { return (uint32_t)emscripten_get_now(); }
int DG_GetKey(int *pressed, unsigned char *key) {
  int v = js_get_key();
  if (v < 0) return 0;
  *pressed = (v >> 8) & 1;
  *key = v & 0xff;
  return 1;
}
void DG_SetWindowTitle(const char *title) { }

static void tick(void) { doomgeneric_Tick(); }

int main(int argc, char **argv) {
  doomgeneric_Create(argc, argv);
  emscripten_set_main_loop(tick, 0, 1);
  return 0;
}
