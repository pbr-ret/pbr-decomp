// Imported from koopthekoopa/wii-ipl (CC0), libs/RVL_SDK/src/os/OSTime.c
#include ".unsorted/80272BCC.hpp"

#include <revolution/os.h>

#define MONTH_MAX 12

#define SECS_IN_MIN 60
#define SECS_IN_HOUR (SECS_IN_MIN * 60)
#define SECS_IN_DAY (SECS_IN_HOUR * 24)
#define SECS_IN_YEAR (SECS_IN_DAY * 365)

extern "C" {

// YearDays and LeapYearDays, static variables of OSTime.c.
/* 0x80427DC8 */ extern int lbl_80427DC8[MONTH_MAX];
/* 0x80427DF8 */ extern int lbl_80427DF8[MONTH_MAX];

static inline BOOL IsLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

static inline int GetYearDays(int year, int mon) {
    int *md = (IsLeapYear(year)) ? lbl_80427DF8 : lbl_80427DC8;
    return md[mon];
}

static inline int GetLeapDays(int year) {
    if (year < 1) {
        return 0;
    }
    return (year + 3) / 4 - (year - 1) / 100 + (year - 1) / 400;
}

// TODO Same code as OSCalendarTimeToTicks of OSTime.c, whose object already defines that name.
OSTime fn_80272BCC(OSCalendarTime *pTime) {
    OSTime secs;
    int ov_mon;
    int mon;
    int year;

    ov_mon = pTime->mon / MONTH_MAX;
    mon = pTime->mon - (ov_mon * MONTH_MAX);

    if (mon < 0) {
        mon += MONTH_MAX;
        ov_mon--;
    }

    year = pTime->year + ov_mon;

    secs = (OSTime)SECS_IN_YEAR * year +
           (OSTime)SECS_IN_DAY * (GetLeapDays(year) + GetYearDays(year, mon) + pTime->mday - 1) +
           (OSTime)SECS_IN_HOUR * pTime->hour + (OSTime)SECS_IN_MIN * pTime->min + pTime->sec - (OSTime)0xEB1E1BF80;

    return OSSecondsToTicks(secs) + OSMillisecondsToTicks((OSTime)pTime->msec) +
           OSMicrosecondsToTicks((OSTime)pTime->usec);
}

} // extern "C"
