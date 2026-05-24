#include "ac.h"
st(Point) { i32 x, y; };
en(Color) { RED, GREEN, BLUE };
st(Node) { i32 v; Node *next; };
inl() i32 dist_sq(Point a, Point b) { i32 dx = a.x - b.x, dy = a.y - b.y; return dx * dx + dy * dy; }
entry0() { Point p = {3, 4}; i32 xs[] = {3, 1, 4, 1, 5, 9, 2, 6}; i32 lo = xs[0], hi = xs[0]; r(i, len(xs)) { lo = min(lo, xs[i]); hi = max(hi, xs[i]); } u32 mid = clam((u32)5, (u32)lo, (u32)hi); cstr greeting = "hello"; if (eq(greeting, "hello")) say(greeting); if (has(greeting, "ell")) pn("has ell"); u32 flags = 0; set(flags, bit(0)); if (btst(flags, bit(0))) pn("bit 0 set"); char *copy df = dup(greeting); char *src df = slurp("/tmp/foo"); if (src) pr("%s", src); pn("p=(%d,%d) lo=%d hi=%d mid=%u", p.x, p.y, lo, hi, mid); }
