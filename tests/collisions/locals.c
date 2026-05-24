/* Local identifiers matching Agentic-C macro names must keep compiling. Macros
 * are function-like, so non-call uses (declarations, field access, address-of)
 * do not expand. */
#include <stdio.h>
#include <stdint.h>

struct Cfg {
    int set;
    int bit;
    int has;
    int new;
    int del;
    int dup;
    int eq;
    int neq;
    int pr;
    int pn;
};

static int do_things(struct Cfg *c) {
    int set = 1;
    int bit = 2;
    int has = 3;
    int eq  = 4;
    int new = 5;
    int del = 6;
    int dup = 7;
    int *p_set = &set;
    int *p_bit = &bit;
    c->set = set + bit + has + eq + new + del + dup;
    c->bit = *p_set + *p_bit;
    return c->set + c->bit + c->has + c->new + c->del + c->dup + c->eq + c->neq
         + c->pr + c->pn;
}

int run_locals(void) {
    struct Cfg c = {0};
    c.pr = 1; c.pn = 2;
    return do_things(&c);
}
