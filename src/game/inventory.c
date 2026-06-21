/*
 * Iron Harvest: Tactics — Inventory Implementation
 */

#include "inventory.h"

static const ItemDef item_table[ITEM_COUNT] = {
    [ITEM_NONE]        = { "---",       WEAPON_COUNT,  0, 0,   0, FALSE },
    [ITEM_IRON_SWORD]  = { "IronSwd",   WEAPON_SWORD,  1, 0, 100, FALSE },
    [ITEM_STEEL_SWORD] = { "SteelSwd",  WEAPON_SWORD,  3, 0, 300, FALSE },
    [ITEM_IRON_AXE]    = { "IronAxe",   WEAPON_AXE,    2, 0, 120, FALSE },
    [ITEM_STEEL_AXE]   = { "SteelAxe",  WEAPON_AXE,    4, 0, 350, FALSE },
    [ITEM_IRON_LANCE]  = { "IronLnc",   WEAPON_LANCE,  2, 0, 130, FALSE },
    [ITEM_STEEL_LANCE] = { "SteelLnc",  WEAPON_LANCE,  4, 0, 360, FALSE },
    [ITEM_SHORT_BOW]   = { "ShortBow",  WEAPON_BOW,    1, 0, 140, FALSE },
    [ITEM_LONG_BOW]    = { "LongBow",   WEAPON_BOW,    3, 0, 380, FALSE },
    [ITEM_FIRE_TOME]   = { "FireTome",  WEAPON_TOME,   3, 0, 400, FALSE },
    [ITEM_THUNDER_TOME]= { "ThndrTome", WEAPON_TOME,   5, 0, 600, FALSE },
    [ITEM_IRON_DAGGER] = { "Dagger",    WEAPON_DAGGER, 0, 0,  80, FALSE },
    [ITEM_HEALING_STAFF]={ "HealStf",   WEAPON_STAFF,  0, 15,200, FALSE },
    [ITEM_POTION]      = { "Potion",    WEAPON_COUNT,  0, 10,  50, TRUE },
    [ITEM_ANTIDOTE]    = { "Antidote",  WEAPON_COUNT,  0, 0,  30, TRUE },
    [ITEM_ELIXIR]      = { "Elixir",    WEAPON_COUNT,  0, 30, 200, TRUE },
};

static u16 player_gold ALIGN4 = GOLD_START;
static ItemID player_items[MAX_ITEMS] ALIGN4;
static u8 item_count ALIGN4 = 0;
static u8 current_shop_chapter ALIGN4 = 0;

const ItemDef *item_get(ItemID id) {
    if (id >= ITEM_COUNT) id = ITEM_NONE;
    return &item_table[id];
}

const char *item_name(ItemID id) {
    if (id >= ITEM_COUNT) return "---";
    return item_table[id].name;
}

void inventory_init(void) {
    player_gold = GOLD_START;
    item_count = 0;
    for (int i = 0; i < MAX_ITEMS; i++) player_items[i] = ITEM_NONE;
}

void inventory_set_gold(u16 gold) { player_gold = gold; }
u16 inventory_get_gold(void) { return player_gold; }
void inventory_add_gold(u16 amount) { player_gold += amount; }
bool inventory_spend_gold(u16 amount) {
    if (player_gold < amount) return FALSE;
    player_gold -= amount;
    return TRUE;
}

void inventory_add_item(ItemID item) {
    if (item_count < MAX_ITEMS) {
        player_items[item_count++] = item;
    }
}

ItemID inventory_get_item(u8 index) {
    if (index >= item_count) return ITEM_NONE;
    return player_items[index];
}

void inventory_remove_item(u8 index) {
    if (index >= item_count) return;
    for (int i = index; i < item_count - 1; i++) {
        player_items[i] = player_items[i + 1];
    }
    item_count--;
}

u8 inventory_count(void) { return item_count; }

void shop_set_chapter(u8 chapter) {
    current_shop_chapter = chapter;
}

u8 shop_item_count(void) {
    /* Simple shop: a few items per chapter */
    return 4;
}

ItemID shop_get_item(u8 index) {
    /* Different items available per chapter */
    static const ItemID shops[8][4] = {
        { ITEM_IRON_SWORD, ITEM_POTION, ITEM_ANTIDOTE, ITEM_ELIXIR },
        { ITEM_STEEL_SWORD, ITEM_POTION, ITEM_IRON_LANCE, ITEM_POTION },
        { ITEM_SHORT_BOW, ITEM_POTION, ITEM_STEEL_AXE, ITEM_ELIXIR },
        { ITEM_FIRE_TOME, ITEM_POTION, ITEM_LONG_BOW, ITEM_POTION },
        { ITEM_STEEL_LANCE, ITEM_ELIXIR, ITEM_IRON_DAGGER, ITEM_POTION },
        { ITEM_THUNDER_TOME, ITEM_POTION, ITEM_STEEL_SWORD, ITEM_ELIXIR },
        { ITEM_HEALING_STAFF, ITEM_POTION, ITEM_STEEL_AXE, ITEM_ELIXIR },
        { ITEM_STEEL_LANCE, ITEM_ELIXIR, ITEM_FIRE_TOME, ITEM_POTION },
    };
    if (current_shop_chapter >= 8) return ITEM_NONE;
    if (index >= 4) return ITEM_NONE;
    return shops[current_shop_chapter][index];
}