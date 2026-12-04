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

#pragma once

#include <stdint.h>

#include <Shared/Entity.h>

enum rr_animation_type
{
    rr_animation_type_default = 0,
    rr_animation_type_lightningbolt = 1,
    rr_animation_type_damagenumber = 2,
    rr_animation_type_chat = 3,
    rr_animation_type_area_damage = 4,
};

enum rr_animation_color_type
{
    rr_animation_color_type_damage,
    rr_animation_color_type_heal,
    rr_animation_color_type_uranium,
    rr_animation_color_type_fireball,
    rr_animation_color_type_lightning,
};

enum rr_serverbound_packet_header
{
    rr_serverbound_input,
    rr_serverbound_petal_switch,
    rr_serverbound_squad_join,
    rr_serverbound_squad_ready,
    rr_serverbound_squad_update,
    rr_serverbound_private_update,
    rr_serverbound_expose_code_update,
    rr_serverbound_squad_kick,
    rr_serverbound_squad_transfer_ownership,
    rr_serverbound_petals_craft,
    rr_serverbound_chat,
    rr_serverbound_chat_block,
    rr_serverbound_dev_cheat,
    rr_serverbound_skin_update,
    rr_serverbound_shop_purchase,
};

enum rr_clientbound_packet_header
{
    rr_clientbound_update,
    rr_clientbound_animation_update,
    rr_clientbound_squad_dump,
    rr_clientbound_squad_fail,
    rr_clientbound_squad_leave,
    rr_clientbound_account_result,
    rr_clientbound_craft_result,
    rr_clientbound_oauth2_data,
    rr_clientbound_leaderboard_update
};

enum rr_dev_cheat_type
{
    rr_dev_cheat_summon_mob,
    rr_dev_cheat_kill_mobs,
    rr_dev_cheat_flags,
    rr_dev_cheat_speed_percent,
    rr_dev_cheat_fov_percent
};

#define RR_MAX_HEALTH_FROM_LEVEL(biome, level)                                 \
    (200 * pow(biome != rr_biome_id_pvp ? 1.0256 : 1.0335, level - 1))
#define RR_SLOT_COUNT_FROM_LEVEL(level)                                        \
    (level < (20 * (RR_MAX_SLOT_COUNT - 5))                                    \
        ? 5 + (level) / 20 : RR_MAX_SLOT_COUNT)
#define RR_PLAYER_SPEED (4.0f)
#define RR_AFK_TIMEOUT (30 * 60 * 25)
#define RR_AFK_WARNING (27 * 60 * 25)

enum rr_biome_id
{
    rr_biome_id_hell_creek,
    rr_biome_id_pvp,
    rr_biome_id_world,
    rr_biome_id_garden,
    rr_biome_id_beehive,
    rr_biome_id_max
};

enum rr_skin_id
{
    rr_skin_id_classic,
    rr_skin_id_santa,
    rr_skin_id_max
};

#define RR_WORLD_RESPAWN_ZONE_X 20
#define RR_WORLD_RESPAWN_ZONE_Y 17

enum rr_world_region_id
{
    rr_world_region_water,
    rr_world_region_hub,
    rr_world_region_snow,
    rr_world_region_taiga,
    rr_world_region_desert,
    rr_world_region_jungle,
    rr_world_region_swamp,
    rr_world_region_nether,
    rr_world_region_ashlands,
    rr_world_region_crystal_caves,
    rr_world_region_skylands,
    rr_world_region_voidlands,
    rr_world_region_divine_gardens,
    rr_world_region_cosmic_expanse,
    rr_world_region_bridge
};

enum rr_rarity_id
{
    rr_rarity_id_common,
    rr_rarity_id_unusual,
    rr_rarity_id_rare,
    rr_rarity_id_epic,
    rr_rarity_id_legendary,
    rr_rarity_id_mythic,
    rr_rarity_id_ultra,
    rr_rarity_id_super,
    rr_rarity_id_omega,
    rr_rarity_id_god,
    rr_rarity_id_cosmas,
    rr_rarity_id_max
};

enum rr_petal_id
{
    rr_petal_id_none,      // 0
    rr_petal_id_basic,     // 1
    rr_petal_id_pellet,    // 2
    rr_petal_id_fossil,    // 3
    rr_petal_id_stinger,   // 4
    rr_petal_id_berry,     // 5
    rr_petal_id_shell,     // 6
    rr_petal_id_peas,      // 7
    rr_petal_id_leaf,      // 8
    rr_petal_id_egg,       // 9
    rr_petal_id_magnet,    // 10
    rr_petal_id_uranium,   // 11
    rr_petal_id_feather,   // 12
    rr_petal_id_azalea,    // 13
    rr_petal_id_bone,      // 14
    rr_petal_id_web,       // 15
    rr_petal_id_seed,      // 16
    rr_petal_id_gravel,    // 17
    rr_petal_id_club,      // 18
    rr_petal_id_crest,     // 19
    rr_petal_id_droplet,   // 20
    rr_petal_id_beak,      // 21
    rr_petal_id_lightning, // 22
    rr_petal_id_third_eye, // 23
    rr_petal_id_nest,      // 24
    rr_petal_id_fireball,  // 25
    rr_petal_id_meat,      // 26
    rr_petal_id_bubble,    // 27
    rr_petal_id_meteor,    // 28

    rr_petal_id_mandible,  // 29
    rr_petal_id_wax,       // 30
    rr_petal_id_sand,      // 31
    rr_petal_id_mint,      // 32
    rr_petal_id_loot_001,  // 33
    rr_petal_id_loot_002,
    rr_petal_id_loot_003,
    rr_petal_id_loot_004,
    rr_petal_id_loot_005,
    rr_petal_id_loot_006,
    rr_petal_id_loot_007,
    rr_petal_id_loot_008,
    rr_petal_id_loot_009,
    rr_petal_id_loot_010,
    rr_petal_id_loot_011,
    rr_petal_id_loot_012,
    rr_petal_id_loot_013,
    rr_petal_id_loot_014,
    rr_petal_id_loot_015,
    rr_petal_id_loot_016,
    rr_petal_id_loot_017,
    rr_petal_id_loot_018,
    rr_petal_id_loot_019,
    rr_petal_id_loot_020,
    rr_petal_id_loot_021,
    rr_petal_id_loot_022,
    rr_petal_id_loot_023,
    rr_petal_id_loot_024,
    rr_petal_id_loot_025,
    rr_petal_id_loot_026,
    rr_petal_id_loot_027,
    rr_petal_id_loot_028,
    rr_petal_id_loot_029,
    rr_petal_id_loot_030,
    rr_petal_id_loot_031,
    rr_petal_id_loot_032,
    rr_petal_id_loot_033,
    rr_petal_id_loot_034,
    rr_petal_id_loot_035,
    rr_petal_id_loot_036,
    rr_petal_id_loot_037,
    rr_petal_id_loot_038,
    rr_petal_id_loot_039,
    rr_petal_id_loot_040,
    rr_petal_id_loot_041,
    rr_petal_id_loot_042,
    rr_petal_id_loot_043,
    rr_petal_id_loot_044,
    rr_petal_id_loot_045,
    rr_petal_id_loot_046,
    rr_petal_id_loot_047,
    rr_petal_id_loot_048,
    rr_petal_id_loot_049,
    rr_petal_id_loot_050,
    rr_petal_id_loot_051,
    rr_petal_id_loot_052,
    rr_petal_id_loot_053,
    rr_petal_id_loot_054,
    rr_petal_id_loot_055,
    rr_petal_id_loot_056,
    rr_petal_id_loot_057,
    rr_petal_id_loot_058,
    rr_petal_id_loot_059,
    rr_petal_id_loot_060,
    rr_petal_id_loot_061,
    rr_petal_id_loot_062,
    rr_petal_id_loot_063,
    rr_petal_id_loot_064,
    rr_petal_id_loot_065,
    rr_petal_id_loot_066,
    rr_petal_id_loot_067,
    rr_petal_id_loot_068,
    rr_petal_id_loot_069,
    rr_petal_id_loot_070,
    rr_petal_id_loot_071,
    rr_petal_id_loot_072,
    rr_petal_id_loot_073,
    rr_petal_id_loot_074,
    rr_petal_id_loot_075,
    rr_petal_id_loot_076,
    rr_petal_id_loot_077,
    rr_petal_id_loot_078,
    rr_petal_id_loot_079,
    rr_petal_id_loot_080,
    rr_petal_id_loot_081,
    rr_petal_id_loot_082,
    rr_petal_id_loot_083,
    rr_petal_id_loot_084,
    rr_petal_id_loot_085,
    rr_petal_id_loot_086,
    rr_petal_id_loot_087,
    rr_petal_id_loot_088,
    rr_petal_id_loot_089,
    rr_petal_id_loot_090,
    rr_petal_id_loot_091,
    rr_petal_id_loot_092,
    rr_petal_id_loot_093,
    rr_petal_id_loot_094,
    rr_petal_id_loot_095,
    rr_petal_id_loot_096,
    rr_petal_id_loot_097,
    rr_petal_id_loot_098,
    rr_petal_id_loot_099,
    rr_petal_id_loot_100,

    rr_petal_id_max,       // 133
};

enum rr_mob_id
{
    rr_mob_id_triceratops,        // 0
    rr_mob_id_trex,               // 1
    rr_mob_id_fern,               // 2
    rr_mob_id_tree,               // 3
    rr_mob_id_pteranodon,         // 4
    rr_mob_id_dakotaraptor,       // 5
    rr_mob_id_pachycephalosaurus, // 6
    rr_mob_id_ornithomimus,       // 7
    rr_mob_id_ankylosaurus,       // 8
    rr_mob_id_meteor,             // 9
    rr_mob_id_quetzalcoatlus,     // 10
    rr_mob_id_edmontosaurus,      // 11

    rr_mob_id_ant,                // 12
    rr_mob_id_hornet,             // 13
    rr_mob_id_dragonfly,          // 14
    rr_mob_id_honeybee,           // 15
    rr_mob_id_beehive,            // 16
    rr_mob_id_spider,             // 17
    rr_mob_id_house_centipede,    // 18
    rr_mob_id_lanternfly,         // 19
    rr_mob_id_mossling,           // 20
    rr_mob_id_frostkin,           // 21
    rr_mob_id_dune_scuttler,      // 22
    rr_mob_id_bloom_warden,       // 23
    rr_mob_id_cinderling,         // 24
    rr_mob_id_prism_sentinel,     // 25
    rr_mob_id_star_golem,         // 26
    rr_mob_id_brambleback,        // 27
    rr_mob_id_mire_lantern,       // 28
    rr_mob_id_sandglass_burrower, // 29
    rr_mob_id_ashen_drifter,      // 30
    rr_mob_id_cloud_hopper,       // 31
    rr_mob_id_sir_wobbletoes,     // 32
    rr_mob_id_sneezasaurus,
    rr_mob_id_pickle_puff,
    rr_mob_id_noodle_knight,
    rr_mob_id_waffle_wyvern,
    rr_mob_id_tater_titan,
    rr_mob_id_belch_beetle,
    rr_mob_id_gobble_goblin,
    rr_mob_id_muffin_mimic,
    rr_mob_id_derpy_dodo,
    rr_mob_id_snort_snail,
    rr_mob_id_jelly_jester,
    rr_mob_id_banana_baron,
    rr_mob_id_sock_sorcerer,
    rr_mob_id_pancake_pouncer,
    rr_mob_id_wiggle_worm,
    rr_mob_id_pickleback,
    rr_mob_id_biscuit_brawler,
    rr_mob_id_cabbage_captain,
    rr_mob_id_soup_specter,
    rr_mob_id_goose_gremlin,
    rr_mob_id_squeaky_squid,
    rr_mob_id_pudding_pirate,
    rr_mob_id_crumb_crab,
    rr_mob_id_disco_turnip,
    rr_mob_id_yodel_yeti,
    rr_mob_id_marshmallow_marauder,
    rr_mob_id_fizzy_frog,
    rr_mob_id_toasty_troll,
    rr_mob_id_gravy_golem,
    rr_mob_id_cheese_chomper,
    rr_mob_id_rubber_duck_ranger,
    rr_mob_id_bloop_bat,
    rr_mob_id_mildly_mad_moose,
    rr_mob_id_salsa_sasquatch,
    rr_mob_id_spaghetti_specter,
    rr_mob_id_bubblegum_bison,
    rr_mob_id_tiny_tuba_turtle,
    rr_mob_id_confused_cactus,
    rr_mob_id_zoomie_zebra,
    rr_mob_id_cereal_sentinel,
    rr_mob_id_snack_dragon,
    rr_mob_id_fluffy_fiasco,
    rr_mob_id_sleepy_stegosnack,
    rr_mob_id_boing_bonbon,
    rr_mob_id_soggy_samurai,
    rr_mob_id_maraca_mandrill,
    rr_mob_id_wobbly_walrus,
    rr_mob_id_noisy_nacho,
    rr_mob_id_giggle_gremlin,

    rr_mob_id_max,                // 82
};

struct rr_petal_base_stat_scale
{
    float health;
    float damage;
};

struct rr_loot_data
{
    uint8_t id;
    float seed;
};

struct rr_mob_data
{
    uint8_t id;
    uint8_t min_rarity;
    uint8_t max_rarity;
    float health;
    float damage;
    float radius;
    uint8_t ai_passive_rarity;
    uint8_t ai_neutral_rarity;
    uint8_t ai_aggro_rarity;
    struct rr_loot_data loot[4];
};

struct rr_petal_data
{
    uint8_t id;
    uint8_t min_rarity; // minimum rarity petal can spawn at
    struct rr_petal_base_stat_scale const *scale;
    float damage;
    float health;
    float clump_radius;
    uint32_t cooldown;
    uint32_t secondary_cooldown; // for stuff like projectiles
    uint8_t count[rr_rarity_id_max];
};

struct rr_petal_rarity_scale
{
    float heal;
    float seed_cooldown;
    float web_radius;
};

struct rr_mob_rarity_scale
{
    float health;
    float damage;
    float radius;
};

extern struct rr_petal_data RR_PETAL_DATA[rr_petal_id_max];
extern char const *RR_PETAL_NAMES[rr_petal_id_max];
extern char const *RR_PETAL_DESCRIPTIONS[rr_petal_id_max];
extern struct rr_mob_data RR_MOB_DATA[rr_mob_id_max];
extern char const *RR_MOB_NAMES[rr_mob_id_max];
extern struct rr_mob_rarity_scale RR_MOB_RARITY_SCALING[rr_rarity_id_max];
extern struct rr_petal_rarity_scale RR_PETAL_RARITY_SCALE[rr_rarity_id_max];
extern double RR_MOB_LOOT_RARITY_COEFFICIENTS[rr_rarity_id_max];
extern double RR_DROP_RARITY_COEFFICIENTS[rr_rarity_id_max];
extern double RR_MOB_WAVE_RARITY_COEFFICIENTS[rr_rarity_id_max + 1];

extern uint32_t RR_MOB_DIFFICULTY_COEFFICIENTS[rr_mob_id_max];
extern double RR_HELL_CREEK_MOB_ID_RARITY_COEFFICIENTS[rr_mob_id_max];
extern double RR_GARDEN_MOB_ID_RARITY_COEFFICIENTS[rr_mob_id_max];

extern uint32_t RR_RARITY_COLORS[rr_rarity_id_max];
extern char const *RR_RARITY_NAMES[rr_rarity_id_max];

#ifdef PVP
extern uint64_t RR_PVP_POINTS_PER_RARITY[rr_rarity_id_max];
#endif

struct rr_maze_grid
{
#ifdef RR_SERVER
    uint8_t (*spawn_function)();
    uint32_t spawn_timer;
    uint32_t player_count;
    uint32_t grid_points;
    float local_difficulty;
    float overload_factor;
#endif
    uint8_t value;
    float difficulty;
    uint8_t region;
};

struct rr_spawn_zone
{
    float x;
    float y;
};

struct rr_checkpoint
{
    uint32_t x;
    uint32_t y;
    uint32_t w;
    uint32_t h;
    uint32_t spawn_x;
    uint32_t spawn_y;
    uint32_t min_level;
};

struct rr_maze_declaration
{
    uint32_t maze_dim;
    float grid_size;
    struct rr_maze_grid *maze;
    uint8_t checkpoint_count;
    struct rr_checkpoint checkpoints[9];
};

#define RR_DECLARE_MAZE(name, size)                                            \
    extern uint8_t RR_MAZE_TEMPLATE_##name[size / 2][size / 2];                \
    extern struct rr_maze_grid RR_MAZE_##name[size][size];

// RR_DECLARE_MAZE(HELL_CREEK, 54)
RR_DECLARE_MAZE(HELL_CREEK, 80)
RR_DECLARE_MAZE(BURROW, 4)
RR_DECLARE_MAZE(PVP, 80)
RR_DECLARE_MAZE(WORLD, 300)

extern struct rr_maze_declaration RR_MAZES[rr_biome_id_max];

// where each biome's game server lives. one server process runs one biome, the
// main menu's biome buttons connect the client to the matching entry. this is
// the one place to change when a server moves
struct rr_biome_server
{
    char const *ws_path;
    uint16_t port;
    char const *squad_prefix;
};

extern struct rr_biome_server RR_BIOME_SERVERS[rr_biome_id_max];

extern uint8_t RR_GLOBAL_BIOME;

extern double RR_BASE_CRAFT_CHANCES[rr_rarity_id_max - 1];
extern double RR_CRAFT_CHANCES[rr_rarity_id_max - 1];

void rr_static_data_init();

double xp_to_reach_level(uint32_t);
uint32_t level_from_xp(double);