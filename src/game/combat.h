/*
 * Iron Harvest: Tactics — Turn-Based Combat System
 * Damage formula: ATK - DEF/2 + random(-2,2) + terrain_bonus
 * Counter-attacks, crits, weapon triangle, combat forecast
 */

#ifndef COMBAT_H
#define COMBAT_H

#include "gba_types.h"

/* Combat forecast data */
typedef struct {
    s16 atk_damage;       /* Damage attacker deals */
    s16 def_damage;       /* Counter damage (0 if no counter) */
    u8  atk_hit;          /* Hit % (always 100 for now) */
    u8  def_hit;
    u8  atk_crit;         /* Crit % */
    s8  weapon_adv;       /* Weapon triangle: +1, 0, -1 */
    bool can_counter;     /* Can defender counter-attack? */
} CombatForecast;

/* Calculate combat forecast without executing */
CombatForecast combat_forecast(s8 attacker_id, s8 defender_id);

/* Resolve combat between attacker and defender */
void combat_resolve(s8 attacker_id, s8 defender_id);

/* Check win/lose conditions: 0=ongoing, 1=player wins, 2=player loses */
u8 combat_check_victory(void);

/* Initialize combat system */
void combat_init(void);

#endif /* COMBAT_H */