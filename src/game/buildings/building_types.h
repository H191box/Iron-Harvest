#ifndef BUILDING_TYPES_H
#define BUILDING_TYPES_H
#include "gba_types.h"
typedef enum { BLDG_HQ = 0, BLDG_COUNT } BuildingTypeID;
typedef struct { const char *name; } BuildingTypeDef;
const BuildingTypeDef *bldg_type_get(BuildingTypeID type);
BuildingTypeID bldg_type_for_faction(BuildingTypeID t, u8 f);
#endif