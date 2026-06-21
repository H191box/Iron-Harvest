/*
 * Iron Harvest: Advance — Resource System Implementation
 */

#include "resource.h"
#include "tilemap.h"

static u16 faction_resources[2] ALIGN4 = {500, 500}; /* starting resources */
static ResourceDeposit deposits[MAX_RESOURCE_DEPOSITS] ALIGN4;
static u8 deposit_count ALIGN4 = 0;

void resource_init(void) {
    faction_resources[FACTION_PLAYER] = 500;
    faction_resources[FACTION_ENEMY] = 500;
    deposit_count = 0;
    for (int i = 0; i < MAX_RESOURCE_DEPOSITS; i++) {
        deposits[i].amount = 0;
    }
}

void resource_add_deposit(u8 x, u8 y, u16 amount) {
    if (deposit_count >= MAX_RESOURCE_DEPOSITS) return;
    deposits[deposit_count].x = x;
    deposits[deposit_count].y = y;
    deposits[deposit_count].amount = amount;
    deposit_count++;

    /* Mark tile on map */
    tilemap_set_tile(x, y, TILE_IRON_DEPOSIT);
}

u16 resource_get(u8 faction) {
    if (faction > 1) return 0;
    return faction_resources[faction];
}

void resource_spend(u8 faction, u16 amount) {
    if (faction > 1) return;
    if (amount > faction_resources[faction]) {
        faction_resources[faction] = 0;
    } else {
        faction_resources[faction] -= amount;
    }
}

void resource_deposit(u8 faction, u16 amount) {
    if (faction > 1) return;
    faction_resources[faction] += amount;
    if (faction_resources[faction] > 9999) faction_resources[faction] = 9999;
}

u16 resource_take(u8 x, u8 y, u16 amount) {
    for (int i = 0; i < deposit_count; i++) {
        if (deposits[i].x == x && deposits[i].y == y && deposits[i].amount > 0) {
            u16 taken = MIN(amount, deposits[i].amount);
            deposits[i].amount -= taken;
            if (deposits[i].amount == 0) {
                /* Depleted — revert to grass */
                tilemap_set_tile(x, y, TILE_GRASS);
            }
            return taken;
        }
    }
    return 0;
}

u16 resource_deposit_at(u8 x, u8 y) {
    for (int i = 0; i < deposit_count; i++) {
        if (deposits[i].x == x && deposits[i].y == y) {
            return deposits[i].amount;
        }
    }
    return 0;
}

u8 resource_count(void) {
    return deposit_count;
}

ResourceDeposit *resource_get_deposit(u8 index) {
    if (index >= deposit_count) return (ResourceDeposit *)0;
    return &deposits[index];
}