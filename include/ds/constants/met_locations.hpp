#pragma once

// Values of MON_DATA_MET_LOCATION and MON_DATA_EGG_LOCATION that the code tests. The names follow the location names of
// pret/pokeplatinum: those of the zones from 0 and the special ones from 2000.

enum MetLocation {
    LOCATION_PAL_PARK = 55,

    LOCATION_DAY_CARE_COUPLE = 2000,
    LOCATION_LINK_TRADE      = 2001,
    LOCATION_LINK_TRADE_2    = 2002,
    LOCATION_KANTO           = 2003,
    LOCATION_JOHTO           = 2004,
    LOCATION_HOENN           = 2005,
    LOCATION_NONE            = 2007, // "----"
    LOCATION_DISTANT_LAND    = 2008,
    LOCATION_TRAVELING_MAN   = 2009,
    LOCATION_RILEY           = 2010,

    // TODO Name; SpecialMetLoc_GetId(2, 1) in pokeplatinum, for the eggs of an event
    LOCATION_3001 = 3001,
};
