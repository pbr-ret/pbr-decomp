// qsort is not in the imported sources: written from the original binary.
#include "size_t.h"

// The original unit has exception tables, although the library is compiled without exceptions.
#pragma exceptions on

typedef int (*CompareFunction)(const void *, const void *);

// Heap sort. Members are numbered from 1, so the children of member i are 2 * i and 2 * i + 1.
void qsort(void *base, size_t count, size_t size, CompareFunction compare) {
    size_t left, right, member;
    char *left_ptr, *right_ptr, *parent, *child;

    if (count < 2) {
        return;
    }

    right = count;
    left = right / 2 + 1;
    left_ptr = (char *)base + size * (left - 1);
    right_ptr = (char *)base + size * (right - 1);

    for (;;) {
        if (left > 1) {
            left--;
            left_ptr -= size;
        } else {
            char *source = right_ptr - 1;
            char *dest = left_ptr - 1;
            size_t n;
            int byte;

            for (n = size + 1; --n;) {
                byte = *++dest;
                *dest = *++source;
                *source = byte;
            }

            if (--right == 1) {
                return;
            }

            right_ptr -= size;
        }

        member = left;
        child = (char *)base + size * (left - 1);

        while (member * 2 <= right) {
            member *= 2;
            parent = child;
            child = (char *)base + size * (member - 1);

            if (member < right) {
                char *next = child + size;

                if (compare(child, next) < 0) {
                    child = next;
                    member++;
                }
            }

            if (compare(parent, child) >= 0) {
                break;
            }

            {
                char *source = child - 1;
                char *dest = parent - 1;
                size_t n;
                int byte;

                for (n = size + 1; --n;) {
                    byte = *++dest;
                    *dest = *++source;
                    *source = byte;
                }
            }
        }
    }
}

// Imported from koopthekoopa/wii-ipl (CC0), libs/MSL/src/MSL_Common/rand.c
/* 0x8063D6A8 */ static unsigned int random_next = 1;

int rand() {
    random_next = random_next * 1103515245 + 12345;
    return ((random_next >> 16) & 0x7fff);
}

void srand(unsigned int seed) {
    random_next = seed;
}
