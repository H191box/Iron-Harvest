/*
 * Iron Harvest: Advance — Selection System
 * Cursor-based unit/building selection and info display
 */

#ifndef SELECTION_H
#define SELECTION_H

#include "gba_types.h"
#include "unit.h"
#include "building.h"

/* Selection types */
typedef enum {
    SEL_NONE = 0,
    SEL_UNIT,
    SEL_BUILDING
} SelectionType;

typedef struct {
    SelectionType type;
    union {
        s8 unit_id;
        s8 building_id;
    };
} Selection;

void selection_init(void);
void selection_update(void);

/* Select entity at cursor position */
void selection_select_at_cursor(void);

/* Deselect current selection */
void selection_deselect(void);

/* Get current selection */
Selection *selection_get(void);

/* Get selected unit (NULL if not a unit) */
Unit *selection_get_unit(void);

/* Get selected building (NULL if not a building) */
Building *selection_get_building(void);

#endif /* SELECTION_H */