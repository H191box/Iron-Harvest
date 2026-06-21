#ifndef SELECTION_H
#define SELECTION_H
#include "gba_types.h"
typedef struct { u8 type; s8 unit_id; } Selection;
void selection_init(void);
void selection_update(void);
void selection_select_at_cursor(void);
void selection_deselect(void);
Selection *selection_get(void);
#endif