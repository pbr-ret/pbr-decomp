// Not in the imported sources: written from the original binary, on the model of strtoul.c.
#include "cerrno"
#include "cmath"
#include "stdio_api.h"

// The original unit has exception tables, although the library is compiled without exceptions.
#pragma exceptions on

#define DBL_MIN 0x1.0000000000000P-1022L
#define DBL_MAX 0x1.fffffffffffffP1023L

double atof(const char *str) {
    double value, abs_value;
    int overflow, count;

    __InStrCtrl isc;
    isc.NextChar = (char *)str;
    isc.NullCharDetected = 0;

    value = __strtold(0x7FFFFFFF, &__StringRead, (void *)&isc, &count, &overflow);
    abs_value = __fabs(value);

    if (overflow || (value != 0.0 && (abs_value < DBL_MIN || abs_value > DBL_MAX))) {
        errno = 0x22;
    }

    return value;
}
