/*
 * Iron Harvest: Tactics — Old selection (STUB)
 */
#include "selection.h"
static Selection sel;
void selection_init(void) { sel.type = 0; sel.unit_id = -1; }
void selection_update(void) { }
void selection_select_at_cursor(void) { }
void selection_deselect(void) { sel.type = 0; sel.unit_id = -1; }
Selection *selection_get(void) { return &sel; }