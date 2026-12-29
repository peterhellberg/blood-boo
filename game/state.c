/* Persistent game state and NUL-terminated text scratch for the vex cart.
 * Blood has no mutable globals and vex's wasm3 host rejects std.hot's SIMD
 * code, so `boot()` and `update()` share state through this static buffer. */
static unsigned char boo_state[16384];
static char boo_text[128];

unsigned int boo_state_addr(void) { return (unsigned int)(unsigned long)boo_state; }
unsigned int boo_text_mut_addr(void) { return (unsigned int)(unsigned long)boo_text; }
const char *boo_text_cstr(void) { return boo_text; }
