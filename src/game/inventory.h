/*
 * Iron Harvest: Tactics — Inventory System
 * Weapons and consumable items
 */

#ifndef INVENTORY_H
#define INVENTORY_H

#include "gba_types.h"
#include "class_data.h"

/* Item types */
typedef enum {
    ITEM_NONE = 0,
    /* Weapons */
    ITEM_IRON_SWORD,
    ITEM_STEEL_SWORD,
    ITEM_IRON_AXE,
    ITEM_STEEL_AXE,
    ITEM_IRON_LANCE,
    ITEM_STEEL_LANCE,
    ITEM_SHORT_BOW,
    ITEM_LONG_BOW,
    ITEM_FIRE_TOME,
    ITEM_THUNDER_TOME,
    ITEM_IRON_DAGGER,
    ITEM_HEALING_STAFF,
    /* Consumables */
    ITEM_POTION,
    ITEM_ANTIDOTE,
    ITEM_ELIXIR,
    ITEM_COUNT
} ItemID;

/* Item properties */
typedef struct {
    const char *name;
    WeaponType weapon_type;  /* WEAPON_COUNT if not a weapon */
    u8  atk_bonus;           /* Bonus ATK for weapons */
    u8  heal_amount;         /* For potions/staffs */
    u8  price;               /* Gold cost in shop */
    bool consumable;         /* Disappears after use */
} ItemDef;

/* Player inventory (global) */
#define GOLD_START 200

/* Get item definition */
const ItemDef *item_get(ItemID id);

/* Get item name */
const char *item_name(ItemID id);

/* Player gold */
void inventory_set_gold(u16 gold);
u16 inventory_get_gold(void);
void inventory_add_gold(u16 amount);
bool inventory_spend_gold(u16 amount);

/* Player's item bag */
void inventory_init(void);
void inventory_add_item(ItemID item);
ItemID inventory_get_item(u8 index);
void inventory_remove_item(u8 index);
u8 inventory_count(void);

/* Shop data for current chapter */
void shop_set_chapter(u8 chapter);
u8 shop_item_count(void);
ItemID shop_get_item(u8 index);

#endif /* INVENTORY_H */