// Copyright (C) 2024 Paul Johnson
// Copyright (C) 2024-2025 Maxim Nesterov

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as
// published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.

// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include <Server/Waves.h>

#include <math.h>
#include <stdlib.h>

#include <Server/Simulation.h>
#include <Shared/StaticData.h>
#include <Shared/Utilities.h>

static uint8_t choose_world_mob(uint8_t const *mob_ids, uint32_t count)
{
    uint32_t index = rr_frand() * count;
    if (index >= count)
        index = count - 1;
    return mob_ids[index];
}

static uint8_t const world_hub_mobs[] = {
    rr_mob_id_mossling, rr_mob_id_sir_wobbletoes, rr_mob_id_sneezasaurus,
    rr_mob_id_pickle_puff, rr_mob_id_noodle_knight};
static uint8_t const world_snow_mobs[] = {
    rr_mob_id_frostkin, rr_mob_id_waffle_wyvern, rr_mob_id_tater_titan,
    rr_mob_id_belch_beetle, rr_mob_id_gobble_goblin};
static uint8_t const world_taiga_mobs[] = {
    rr_mob_id_frostkin, rr_mob_id_muffin_mimic, rr_mob_id_derpy_dodo,
    rr_mob_id_snort_snail, rr_mob_id_jelly_jester};
static uint8_t const world_desert_mobs[] = {
    rr_mob_id_dune_scuttler, rr_mob_id_sandglass_burrower,
    rr_mob_id_banana_baron, rr_mob_id_sock_sorcerer,
    rr_mob_id_pancake_pouncer, rr_mob_id_wiggle_worm};
static uint8_t const world_jungle_mobs[] = {
    rr_mob_id_bloom_warden, rr_mob_id_brambleback, rr_mob_id_pickleback,
    rr_mob_id_biscuit_brawler, rr_mob_id_cabbage_captain,
    rr_mob_id_soup_specter};
static uint8_t const world_swamp_mobs[] = {
    rr_mob_id_bloom_warden, rr_mob_id_mire_lantern, rr_mob_id_goose_gremlin,
    rr_mob_id_squeaky_squid, rr_mob_id_pudding_pirate, rr_mob_id_crumb_crab};
static uint8_t const world_nether_mobs[] = {
    rr_mob_id_cinderling, rr_mob_id_ashen_drifter, rr_mob_id_disco_turnip,
    rr_mob_id_yodel_yeti, rr_mob_id_marshmallow_marauder,
    rr_mob_id_fizzy_frog};
static uint8_t const world_ashlands_mobs[] = {
    rr_mob_id_cinderling, rr_mob_id_ashen_drifter, rr_mob_id_toasty_troll,
    rr_mob_id_gravy_golem, rr_mob_id_cheese_chomper,
    rr_mob_id_rubber_duck_ranger};
static uint8_t const world_crystal_mobs[] = {
    rr_mob_id_prism_sentinel, rr_mob_id_bloop_bat,
    rr_mob_id_mildly_mad_moose, rr_mob_id_salsa_sasquatch,
    rr_mob_id_spaghetti_specter};
static uint8_t const world_sky_mobs[] = {
    rr_mob_id_star_golem, rr_mob_id_cloud_hopper, rr_mob_id_bubblegum_bison,
    rr_mob_id_tiny_tuba_turtle, rr_mob_id_confused_cactus};
static uint8_t const world_void_mobs[] = {
    rr_mob_id_star_golem, rr_mob_id_cloud_hopper, rr_mob_id_zoomie_zebra,
    rr_mob_id_cereal_sentinel, rr_mob_id_snack_dragon};
static uint8_t const world_divine_mobs[] = {
    rr_mob_id_prism_sentinel, rr_mob_id_fluffy_fiasco,
    rr_mob_id_sleepy_stegosnack, rr_mob_id_boing_bonbon,
    rr_mob_id_soggy_samurai};
static uint8_t const world_cosmic_mobs[] = {
    rr_mob_id_star_golem, rr_mob_id_maraca_mandrill,
    rr_mob_id_wobbly_walrus, rr_mob_id_noisy_nacho,
    rr_mob_id_giggle_gremlin};

#define RR_WORLD_MOB(mobs) choose_world_mob(mobs, sizeof(mobs) / sizeof((mobs)[0]))

uint32_t get_spawn_rarity(float difficulty)
{
    if (difficulty < 1)
        difficulty = 1;
    double rarity_seed = rr_frand();
    uint32_t rarity_cap = rr_rarity_id_common + (difficulty + 7) / 8;
    if (rarity_cap > rr_rarity_id_cosmas)
        rarity_cap = rr_rarity_id_cosmas;
    uint32_t rarity = rarity_cap >= 2 ? rarity_cap - 2 : 0;
    for (; rarity < rarity_cap; ++rarity)
        if (pow(1 - (1 - RR_MOB_WAVE_RARITY_COEFFICIENTS[rarity + 1]) * 0.3,
                pow(1.5, difficulty)) >= rarity_seed)
            break;
    return rarity;
}

uint8_t get_spawn_id(uint8_t biome, struct rr_maze_grid *zone)
{
    if (biome == rr_biome_id_world)
    {
        switch (zone->region)
        {
        case rr_world_region_snow:
            return RR_WORLD_MOB(world_snow_mobs);
        case rr_world_region_taiga:
            return RR_WORLD_MOB(world_taiga_mobs);
        case rr_world_region_desert:
            return RR_WORLD_MOB(world_desert_mobs);
        case rr_world_region_jungle:
            return RR_WORLD_MOB(world_jungle_mobs);
        case rr_world_region_swamp:
            return RR_WORLD_MOB(world_swamp_mobs);
        case rr_world_region_nether:
            return RR_WORLD_MOB(world_nether_mobs);
        case rr_world_region_ashlands:
            return RR_WORLD_MOB(world_ashlands_mobs);
        case rr_world_region_crystal_caves:
            return RR_WORLD_MOB(world_crystal_mobs);
        case rr_world_region_divine_gardens:
            return RR_WORLD_MOB(world_divine_mobs);
        case rr_world_region_skylands:
            return RR_WORLD_MOB(world_sky_mobs);
        case rr_world_region_voidlands:
            return RR_WORLD_MOB(world_void_mobs);
        case rr_world_region_cosmic_expanse:
            return RR_WORLD_MOB(world_cosmic_mobs);
        default:
            return RR_WORLD_MOB(world_hub_mobs);
        }
    }
    double *table =
        biome < rr_biome_id_garden ? RR_HELL_CREEK_MOB_ID_RARITY_COEFFICIENTS
                                   : RR_GARDEN_MOB_ID_RARITY_COEFFICIENTS;
    double seed = rr_frand();
    uint8_t id = 0;
    for (; id < rr_mob_id_max - 1; ++id)
        if (seed <= table[id])
            break;
    return id;
}

#undef RR_WORLD_MOB

int should_spawn_at(uint8_t id, uint8_t rarity)
{
    return rarity >= RR_MOB_DATA[id].min_rarity &&
           rarity <= RR_MOB_DATA[id].max_rarity;
}