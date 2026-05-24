/*
 * ac.h - Agentic-C, the entire language.
 *
 * Agentic-C is standard C with a curated vocabulary covering most common C
 * constructs. There is no transpiler; the C preprocessor is the implementation.
 * To "uncompile" any file back to vanilla C, run `./unfold.sh path/to/file.c`.
 *
 * Vocabulary at a glance. All names are lowercase. Everything is function-like
 * except the typedef type aliases and the object-like cleanup attributes
 * (`df`, `dc`) which must sit after a variable name in a declaration.
 *
 *   Type aliases:    u8 u16 u32 u64 i8 i16 i32 i64 f32 f64 b8 b32 usz isz cstr
 *   Declarations:    entry()  entry0()  st(Name)  en(Name)  un(Name)
 *                    fn(name,ret,...)  fwd(Name)  inl()
 *   Universal:       min max clam len abv sign
 *   Control flow:    r(i,n)  rs(i,a,b)  rr(i,n)  loop()  each  ll  lln  ch
 *                    unless swap chk
 *   I/O:             pr pn say ep die  slurp spit
 *   Memory:          new arr del must zero grow
 *   Cleanup attrs:   df dc                          (gcc/clang, object-like)
 *   Strings:         eq neq dup has
 *   Bit ops:         bit btst set clr tgl
 *   Hashing:         fnv fnvs
 *   C11:             sas
 *
 * Macro names are chosen for single-token encoding under o200k_base (GPT-4o/5).
 * Pre-o200k names (prln, clamp, regrow, defer_free, …) remain as compat aliases.
 *
 * Kill-switches:  #define AC_NO_<name> before include, or AC_MIN for types+main only.
 * Legacy UPPERCASE names (MAIN, ST, R, ...) remain as aliases unless AC_NO_LEGACY.
 */

#ifndef AC_H_INCLUDED
#define AC_H_INCLUDED

#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---------- Core: type aliases ---------- */

#if !defined(AC_NO_TYPES)
#  if !defined(u8)
typedef uint8_t  u8;
#  endif
#  if !defined(u16)
typedef uint16_t u16;
#  endif
#  if !defined(u32)
typedef uint32_t u32;
#  endif
#  if !defined(u64)
typedef uint64_t u64;
#  endif
#  if !defined(i8)
typedef int8_t   i8;
#  endif
#  if !defined(i16)
typedef int16_t  i16;
#  endif
#  if !defined(i32)
typedef int32_t  i32;
#  endif
#  if !defined(i64)
typedef int64_t  i64;
#  endif
#  if !defined(f32)
typedef float    f32;
#  endif
#  if !defined(f64)
typedef double   f64;
#  endif
#  if !defined(b8)
typedef uint8_t  b8;
#  endif
#  if !defined(b32)
typedef uint32_t b32;
#  endif
#  if !defined(usz)
typedef size_t   usz;
#  endif
#  if !defined(isz)
typedef ptrdiff_t isz;
#  endif
#  if !defined(cstr)
typedef const char *cstr;
#  endif
#endif /* AC_NO_TYPES */

/* ---------- Declarations: entry(), entry0() ----------
 * Named entry/entry0 (not main/main0): a function-like macro named `main`
 * cannot expand to `int main(...)` without re-triggering on rescan.
 */
#if !defined(AC_NO_entry) && !defined(AC_NO_MAIN) && !defined(entry)
#  define entry() int main(int argc, char **argv)
#endif

#if !defined(AC_NO_entry0) && !defined(AC_NO_MAIN0) && !defined(entry0)
#  define entry0() int main(void)
#endif

#ifndef AC_MIN

/* Internal: force-inline paved-path helpers so Agentic-C matches vanilla C
 * even at -O0. Cleanup callbacks (ac_cleanup_*) stay outline; required by
 * the GCC/Clang defer attribute. */
#if defined(__GNUC__) || defined(__clang__)
#  define AC_INL static inline __attribute__((always_inline))
#else
#  define AC_INL static inline
#endif

/* ---------- Universal helpers ---------- */

#if !defined(AC_NO_min) && !defined(min)
#  if defined(__GNUC__) || defined(__clang__)
#    define min(a, b) __extension__ ({ __typeof__(a) _ac_a = (a); __typeof__(b) _ac_b = (b); _ac_a < _ac_b ? _ac_a : _ac_b; })
#  else
#    define min(a, b) ((a) < (b) ? (a) : (b))
#  endif
#endif

#if !defined(AC_NO_max) && !defined(max)
#  if defined(__GNUC__) || defined(__clang__)
#    define max(a, b) __extension__ ({ __typeof__(a) _ac_a = (a); __typeof__(b) _ac_b = (b); _ac_a > _ac_b ? _ac_a : _ac_b; })
#  else
#    define max(a, b) ((a) > (b) ? (a) : (b))
#  endif
#endif

#if !defined(AC_NO_clam) && !defined(AC_NO_clamp) && !defined(clam)
#  define clam(x, lo, hi) min(max((x), (lo)), (hi))
#endif

#if !defined(AC_NO_len) && !defined(len)
#  define len(a) (sizeof(a) / sizeof((a)[0]))
#endif

#if !defined(AC_NO_abv) && !defined(AC_NO_ABS) && !defined(abv)
#  if defined(__GNUC__) || defined(__clang__)
#    define abv(x) __extension__ ({ __typeof__(x) _ac_x = (x); _ac_x < 0 ? -_ac_x : _ac_x; })
#  else
#    define abv(x) ((x) < 0 ? -(x) : (x))
#  endif
#endif

#if !defined(AC_NO_sign) && !defined(sign)
#  if defined(__GNUC__) || defined(__clang__)
#    define sign(x) __extension__ ({ __typeof__(x) _ac_x = (x); (_ac_x > 0) - (_ac_x < 0); })
#  else
#    define sign(x) (((x) > 0) - ((x) < 0))
#  endif
#endif

/* ---------- Declarations: st, en, un, fn, fwd, inl() ---------- */

#if !defined(AC_NO_st) && !defined(AC_NO_ST) && !defined(st)
#  define st(Name) typedef struct Name Name; struct Name
#endif

#if !defined(AC_NO_en) && !defined(AC_NO_EN) && !defined(en)
#  if defined(__GNUC__) || defined(__clang__)
#    define en(Name) __extension__ typedef enum Name Name; enum Name
#  else
#    define en(Name) typedef enum Name Name; enum Name
#  endif
#endif

#if !defined(AC_NO_un) && !defined(AC_NO_UN) && !defined(un)
#  define un(Name) typedef union Name Name; union Name
#endif

#if !defined(AC_NO_fn) && !defined(AC_NO_FN) && !defined(fn)
#  define fn(name, ret, ...) typedef ret (*name)(__VA_ARGS__)
#endif

#if !defined(AC_NO_fwd) && !defined(AC_NO_FWD) && !defined(fwd)
#  define fwd(Name) typedef struct Name Name
#endif

#if !defined(AC_NO_inl) && !defined(AC_NO_INL) && !defined(inl)
#  define inl() static inline
#endif

/* ---------- Control flow ---------- */

/* Range loops use ptrdiff_t directly (not the `isz` typedef) so they stay
 * valid when the user kills the type aliases with AC_NO_TYPES. */
#if !defined(AC_NO_r) && !defined(AC_NO_R) && !defined(r)
#  define r(i, n) for (ptrdiff_t i = 0; i < (ptrdiff_t)(n); ++i)
#endif

#if !defined(AC_NO_rs) && !defined(AC_NO_Rs) && !defined(rs)
#  define rs(i, a, b) for (ptrdiff_t i = (ptrdiff_t)(a); i < (ptrdiff_t)(b); ++i)
#endif

#if !defined(AC_NO_rr) && !defined(AC_NO_RR) && !defined(rr)
#  define rr(i, n) for (ptrdiff_t i = (ptrdiff_t)(n) - 1; i >= 0; --i)
#endif

#if !defined(AC_NO_loop) && !defined(AC_NO_LOOP) && !defined(loop)
#  define loop() for (;;)
#endif

#if !defined(AC_NO_each) && !defined(each)
#  if defined(__GNUC__) || defined(__clang__)
#    define each(it, arr) for (__typeof__((arr)[0]) *it = (arr); it < (arr) + (sizeof(arr) / sizeof((arr)[0])); ++it)
#  endif
#endif

#if !defined(AC_NO_ll) && !defined(AC_NO_LL) && !defined(ll)
#  if defined(__GNUC__) || defined(__clang__)
#    define ll(p, head) for (__typeof__(head) p = (head); p; p = p->next)
#  endif
#endif

#if !defined(AC_NO_lln) && !defined(AC_NO_LLn) && !defined(lln)
#  if defined(__GNUC__) || defined(__clang__)
#    define lln(p, head, fld) for (__typeof__(head) p = (head); p; p = p->fld)
#  endif
#endif

#if !defined(AC_NO_ch) && !defined(AC_NO_CH) && !defined(ch)
#  define ch(p, s) for (cstr p = (s); *p; ++p)
#endif

#if !defined(AC_NO_unless) && !defined(unless)
#  define unless(c) if (!(c))
#endif

#if !defined(AC_NO_swap) && !defined(swap)
#  if defined(__GNUC__) || defined(__clang__)
#    define swap(a, b) do { __typeof__(a) _ac_t = (a); (a) = (b); (b) = _ac_t; } while (0)
#  endif
#endif

#if !defined(AC_NO_chk) && !defined(chk)
#  define chk(p, code) do { if (!(p)) return (code); } while (0)
#endif

/* ---------- I/O ---------- */

#if !defined(AC_NO_pr) && !defined(pr)
#  define pr(...) printf(__VA_ARGS__)
#endif

#if !defined(AC_NO_pn) && !defined(AC_NO_prln) && !defined(pn)
#  define pn(...) do { printf(__VA_ARGS__); putchar('\n'); } while (0)
#endif

#if !defined(AC_NO_say) && !defined(say)
#  define say(s) puts(s)
#endif

#if !defined(AC_NO_ep) && !defined(AC_NO_eprn) && !defined(ep)
#  define ep(...) do { fprintf(stderr, __VA_ARGS__); fputc('\n', stderr); } while (0)
#endif

#if !defined(AC_NO_die) && !defined(die)
#  define die(...) do { fprintf(stderr, __VA_ARGS__); fputc('\n', stderr); exit(1); } while (0)
#endif

/* ---------- Memory ---------- */

#if !defined(AC_NO_new) && !defined(new)
#  define new(T) ((T *)calloc(1, sizeof(T)))
#endif

#if !defined(AC_NO_arr) && !defined(arr)
#  define arr(T, n) ((T *)calloc((size_t)(n), sizeof(T)))
#endif

#if !defined(AC_NO_del) && !defined(del)
#  define del(p) do { free(p); (p) = NULL; } while (0)
#endif

#if !defined(AC_NO_must) && !defined(must)
#  define must(p) do { if (!(p)) { fprintf(stderr, "must failed: %s @ %s:%d\n", #p, __FILE__, __LINE__); abort(); } } while (0)
#endif

#if !defined(AC_NO_zero) && !defined(zero)
#  define zero(p) memset((p), 0, sizeof(*(p)))
#endif

#if !defined(AC_NO_grow) && !defined(AC_NO_regrow) && !defined(grow)
#  if defined(__GNUC__) || defined(__clang__)
#    define grow(p, n) ((p) = (__typeof__(p))realloc((p), (size_t)(n) * sizeof(*(p))))
#  else
#    define grow(p, n) ((p) = realloc((p), (size_t)(n) * sizeof(*(p))))
#  endif
#endif

/* ---------- Resource cleanup (GCC/Clang only) ---------- */

#if defined(__GNUC__) || defined(__clang__)

static inline void ac_cleanup_free(void *p) {
    void **pp = (void **)p;
    free(*pp);
}

static inline void ac_cleanup_close(FILE **p) {
    if (*p) fclose(*p);
}

#  if !defined(AC_NO_df) && !defined(AC_NO_defer_free) && !defined(df)
#    define df __attribute__((cleanup(ac_cleanup_free)))
#  endif
#  if !defined(AC_NO_dc) && !defined(AC_NO_defer_close) && !defined(dc)
#    define dc __attribute__((cleanup(ac_cleanup_close)))
#  endif

#endif /* GCC/Clang */

/* ---------- Strings ---------- */

#if !defined(AC_NO_eq) && !defined(AC_NO_EQ) && !defined(eq)
#  define eq(a, b) (strcmp((a), (b)) == 0)
#endif

#if !defined(AC_NO_neq) && !defined(AC_NO_NEQ) && !defined(neq)
#  define neq(a, b) (strcmp((a), (b)) != 0)
#endif

#if !defined(AC_NO_has) && !defined(has)
#  define has(s, sub) (strstr((s), (sub)) != NULL)
#endif

AC_INL char *ac_dup_impl(const char *s) {
    size_t n = strlen(s) + 1;
    char *p = (char *)malloc(n);
    if (p) memcpy(p, s, n);
    return p;
}

#if !defined(AC_NO_dup) && !defined(dup)
#  define dup(s) ac_dup_impl(s)
#endif

/* ---------- Bit manipulation ---------- */

#if !defined(AC_NO_bit) && !defined(AC_NO_BIT) && !defined(bit)
#  define bit(n) (1u << (n))
#endif

#if !defined(AC_NO_btst) && !defined(AC_NO_HAS) && !defined(btst)
#  define btst(x, b) (((x) & (b)) != 0)
#endif

#if !defined(AC_NO_set) && !defined(AC_NO_SET) && !defined(set)
#  define set(x, b) ((x) |= (b))
#endif

#if !defined(AC_NO_clr) && !defined(AC_NO_CLR) && !defined(clr)
#  define clr(x, b) ((x) &= ~(b))
#endif

#if !defined(AC_NO_tgl) && !defined(AC_NO_TGL) && !defined(tgl)
#  define tgl(x, b) ((x) ^= (b))
#endif

/* ---------- C11 ---------- */

#if !defined(AC_NO_sas) && !defined(AC_NO_sasrt) && !defined(AC_NO_SASRT) && !defined(sas)
#  define sas(c, msg) _Static_assert((c), msg)
#endif

/* ---------- Library paved-path: file I/O ---------- */

AC_INL char *ac_slurp_impl(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long sz = ftell(f);
    if (sz < 0) { fclose(f); return NULL; }
    rewind(f);
    char *buf = (char *)malloc((size_t)sz + 1);
    if (!buf) { fclose(f); return NULL; }
    size_t got = fread(buf, 1, (size_t)sz, f);
    fclose(f);
    if (got != (size_t)sz) { free(buf); return NULL; }
    buf[sz] = '\0';
    return buf;
}

AC_INL int ac_spit_impl(const char *path, const void *data, size_t n) {
    FILE *f = fopen(path, "wb");
    if (!f) return 0;
    size_t w = fwrite(data, 1, n, f);
    int ok = (fclose(f) == 0) && (w == n);
    return ok;
}

#if !defined(AC_NO_slurp) && !defined(slurp)
#  define slurp(path) ac_slurp_impl(path)
#endif

#if !defined(AC_NO_spit) && !defined(spit)
#  define spit(path, data, n) ac_spit_impl((path), (data), (size_t)(n))
#endif

/* ---------- Library paved-path: hashing (FNV-1a 64-bit) ---------- */

AC_INL uint64_t ac_fnv_impl(const void *data, size_t n) {
    uint64_t h = 0xcbf29ce484222325ULL;
    const unsigned char *p = (const unsigned char *)data;
    for (size_t i = 0; i < n; ++i) {
        h ^= p[i];
        h *= 0x100000001b3ULL;
    }
    return h;
}

AC_INL uint64_t ac_fnvs_impl(const char *s) {
    uint64_t h = 0xcbf29ce484222325ULL;
    while (*s) {
        h ^= (unsigned char)*s++;
        h *= 0x100000001b3ULL;
    }
    return h;
}

#if !defined(AC_NO_fnv) && !defined(fnv)
#  define fnv(p, n) ac_fnv_impl((p), (size_t)(n))
#endif

#if !defined(AC_NO_fnvs) && !defined(fnvs)
#  define fnvs(s) ac_fnvs_impl(s)
#endif

/* ---------- Compat aliases (pre-o200k names; disable with AC_NO_COMPAT) ---------- */

#ifndef AC_NO_COMPAT
#  ifndef prln
#    define prln(...) pn(__VA_ARGS__)
#  endif
#  ifndef eprn
#    define eprn(...) ep(__VA_ARGS__)
#  endif
#  ifndef clamp
#    define clamp(x, lo, hi) clam((x), (lo), (hi))
#  endif
#  ifndef regrow
#    define regrow(p, n) grow((p), (n))
#  endif
#  ifndef defer_free
#    define defer_free df
#  endif
#  ifndef defer_close
#    define defer_close dc
#  endif
#  ifndef sasrt
#    define sasrt(c, msg) sas((c), (msg))
#  endif
#endif /* AC_NO_COMPAT */

/* ---------- Legacy UPPERCASE aliases (disable with AC_NO_LEGACY) ---------- */

#ifndef AC_NO_LEGACY
#  ifndef MAIN
#    define MAIN entry()
#  endif
#  ifndef MAIN0
#    define MAIN0 entry0()
#  endif
#  ifndef ST
#    define ST st
#  endif
#  ifndef EN
#    define EN en
#  endif
#  ifndef UN
#    define UN un
#  endif
#  ifndef FN
#    define FN fn
#  endif
#  ifndef FWD
#    define FWD fwd
#  endif
#  ifndef INL
#    define INL inl()
#  endif
#  ifndef R
#    define R r
#  endif
#  ifndef Rs
#    define Rs rs
#  endif
#  ifndef RR
#    define RR rr
#  endif
#  ifndef LOOP
#    define LOOP loop()
#  endif
#  ifndef LL
#    define LL ll
#  endif
#  ifndef LLn
#    define LLn lln
#  endif
#  ifndef CH
#    define CH ch
#  endif
#  ifndef EQ
#    define EQ eq
#  endif
#  ifndef NEQ
#    define NEQ neq
#  endif
#  ifndef BIT
#    define BIT bit
#  endif
#  ifndef HAS
#    define HAS btst
#  endif
#  ifndef SET
#    define SET set
#  endif
#  ifndef CLR
#    define CLR clr
#  endif
#  ifndef TGL
#    define TGL tgl
#  endif
#  ifndef ABS
#    define ABS abv
#  endif
#  ifndef SASRT
#    define SASRT sas
#  endif
#endif /* AC_NO_LEGACY */

#endif /* AC_MIN */

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* AC_H_INCLUDED */
