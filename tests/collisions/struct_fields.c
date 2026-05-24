/* Struct fields with macro-colliding names must compile via .field access. */
#include <stdio.h>
#include <stdint.h>

struct Bus {
    unsigned set;
    unsigned clr;
    unsigned tgl;
    unsigned bit;
    unsigned new;
};

struct Bus *make_bus(struct Bus *b) {
    b->set = 1;
    b->clr = 2;
    b->tgl = 3;
    b->bit = 4;
    b->new = 5;
    return b;
}

int sum_bus(const struct Bus *b) {
    return (int)(b->set + b->clr + b->tgl + b->bit + b->new);
}
