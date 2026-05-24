/* Vanilla C benchmark - paired with bench.a.c. Four phases:
 * loops over an int array, string compare/search/dup, bit manipulation,
 * and small struct math. Output is summed so the optimizer cannot elide work. */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct Point Point;
struct Point { int32_t x, y; };

static inline int32_t dist_sq(Point a, Point b) {
    int32_t dx = a.x - b.x, dy = a.y - b.y;
    return dx * dx + dy * dy;
}

int main(void) {
    int64_t acc = 0;

    /* loops */
    int64_t xs[1024];
    for (size_t i = 0; i < sizeof(xs) / sizeof(xs[0]); ++i) xs[i] = (int64_t)i;
    for (size_t pass = 0; pass < 100000; ++pass) {
        for (size_t i = 0; i < sizeof(xs) / sizeof(xs[0]); ++i) acc += xs[i];
        for (ptrdiff_t i = (ptrdiff_t)(sizeof(xs) / sizeof(xs[0])) - 1; i >= 0; --i)
            acc -= xs[i] / 2;
        for (size_t i = 1; i < 31; ++i) acc += (int64_t)i;
    }

    /* strings */
    const char *words[] = {"alpha", "beta", "gamma", "delta", "epsilon"};
    for (size_t pass = 0; pass < 200000; ++pass) {
        for (size_t i = 0; i < sizeof(words) / sizeof(words[0]); ++i) {
            if (strcmp(words[i], "gamma") == 0) acc += 1;
            if (strstr(words[i], "et") != NULL) acc += 2;
            size_t n = strlen(words[i]) + 1;
            char *copy = (char *)malloc(n);
            if (copy) {
                memcpy(copy, words[i], n);
                for (const char *p = copy; *p; ++p) acc += (unsigned char)*p;
                free(copy);
            }
        }
    }

    /* bits */
    uint32_t flags = 0;
    for (size_t pass = 0; pass < 1000000; ++pass) {
        for (size_t b = 0; b < 32; ++b) {
            flags |= (1u << b);
            if ((flags & (1u << b)) != 0) acc += 1;
            flags ^= (1u << ((b * 7) & 31));
            flags &= ~(1u << ((b * 3) & 31));
        }
    }

    /* struct */
    for (size_t pass = 0; pass < 200000; ++pass) {
        Point a = {(int32_t)pass, (int32_t)(pass * 3)};
        Point b = {(int32_t)(pass + 1), (int32_t)(pass * 3 + 7)};
        acc += dist_sq(a, b);
        int32_t x = (int32_t)(pass % 50) - 25;
        int32_t lo = -10, hi = 10;
        acc += x < lo ? lo : (x > hi ? hi : x);
    }

    printf("%lld %u\n", (long long)acc, flags);
    return 0;
}
