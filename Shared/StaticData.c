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

#include <Shared/StaticData.h>

#include <math.h>
#include <stdio.h>

#include <Shared/Utilities.h>

// clang-format off
struct rr_petal_base_stat_scale const offensive[rr_rarity_id_max] = {
    {1.0, 1.0},
    {1.7, 2.0},
    {2.9, 4.0},
    {5.0, 8.0},
    {8.5,  16},
    {14.5, 48},
    {24.6,144},
    {42.0,432},
    {70.0,1296},
    {120.0,3888},
    {200.0,11664}
};

struct rr_petal_base_stat_scale const defensive[rr_rarity_id_max] = {
    {1.0, 1.0},
    {2.0, 1.7},
    {4.0, 2.9},
    {8.0, 5.0},
    {16,  8.5},
    {48, 14.5},
    {144,24.6},
    {432,42.0},
    {1296,70.0},
    {3888,120.0},
    {11664,200.0}
};

#define RR_FUNNY_LOOT_ITEM(id)                                                \
    {                                                                        \
        rr_petal_id_loot_##id, rr_rarity_id_common, funny_loot_scale, 0.0f,  \
            1.0f, 0.0f, 0, 0, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}              \
    }

static struct rr_petal_base_stat_scale const funny_loot_scale[rr_rarity_id_max] = {
    {1, 1}, {1, 1}, {1, 1}, {1, 1}, {1, 1}, {1, 1},
    {1, 1}, {1, 1}, {1, 1}, {1, 1}, {1, 1},
};

struct rr_petal_data RR_PETAL_DATA[rr_petal_id_max] = {
//   id                     min_rarity              scale        dmg      hp   clump   cd 2cd  count
    {rr_petal_id_none,      rr_rarity_id_common,    offensive,  0.0f,   0.0f,   0.0f,   0,  0, {0,0,0,0,0,0,0,0,0,0,0}},
    {rr_petal_id_basic,     rr_rarity_id_common,    offensive, 10.0f,  15.0f,   0.0f,  50,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_pellet,    rr_rarity_id_common,    offensive,  8.0f,   5.0f,   0.0f,  13,  0, {1,2,2,3,3,5,6,6,7,7,8}},
    {rr_petal_id_fossil,    rr_rarity_id_common,    offensive,  5.0f, 150.0f,   0.0f, 100,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_stinger,   rr_rarity_id_common,    offensive, 70.0f,   3.0f,  10.0f, 150,  0, {1,1,1,1,1,3,5,5,6,6,7}},
    {rr_petal_id_berry,     rr_rarity_id_rare,      offensive,  5.0f,   5.0f,  12.0f,  13,  0, {1,1,1,1,1,2,3,3,4,4,5}},
    {rr_petal_id_shell,     rr_rarity_id_rare,      offensive, 10.0f,  16.0f,   0.0f,  50, 13, {1,1,1,1,1,2,3,3,4,4,5}},
    {rr_petal_id_peas,      rr_rarity_id_rare,      offensive, 22.0f,  12.0f,   8.0f,  13, 12, {4,4,4,4,4,4,5,5,6,6,7}},
    {rr_petal_id_leaf,      rr_rarity_id_unusual,   offensive,  9.0f,   8.0f,   8.0f,  38,  0, {1,1,1,1,1,2,2,2,3,3,4}},
    {rr_petal_id_egg,       rr_rarity_id_unusual,   defensive,  1.0f,  75.0f,  10.0f,  25,100, {3,3,3,2,2,2,1,1,1,1,1}},
    {rr_petal_id_magnet,    rr_rarity_id_unusual,   defensive,  2.0f,  25.0f,   0.0f,  38,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_uranium,   rr_rarity_id_rare,      offensive,  3.0f,  40.0f,   0.0f,  25, 25, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_feather,   rr_rarity_id_common,    defensive,  1.0f,   3.0f,   0.0f,  25,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_azalea,    rr_rarity_id_common,    defensive,  5.0f,  15.0f,  10.0f,  25, 50, {1,1,1,1,1,1,3,3,4,4,5}},
    {rr_petal_id_bone,      rr_rarity_id_common,    defensive,  2.5f,  25.0f,   0.0f,  68,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_web,       rr_rarity_id_rare,      defensive,  5.0f,   5.0f,   0.0f,  50, 13, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_seed,      rr_rarity_id_legendary, defensive,  1.0f,  75.0f,   0.0f,  63, 13, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_gravel,    rr_rarity_id_unusual,   offensive,  9.0f,  20.0f,   0.0f,  20, 10, {1,2,2,2,3,3,4,4,5,5,6}},
    {rr_petal_id_club,      rr_rarity_id_common,    offensive,  2.0f,1200.0f,   0.0f, 200,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_crest,     rr_rarity_id_rare,      offensive,  0.0f,   0.0f,   0.0f,   0,  0, {0,0,0,0,0,0,0,0,0,0,0}},
    {rr_petal_id_droplet,   rr_rarity_id_common,    offensive, 15.0f,   5.0f,   0.0f,  37,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_beak,      rr_rarity_id_unusual,   defensive,  5.0f,   5.0f,   0.0f,  55,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_lightning, rr_rarity_id_unusual,   offensive,  7.0f,   1.0f,   0.0f,  63,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_third_eye, rr_rarity_id_legendary, offensive,  0.0f,   0.0f,   0.0f,   0,  0, {0,0,0,0,0,0,0,0,0,0,0}},
    {rr_petal_id_nest,      rr_rarity_id_legendary, defensive,  5.0f,  25.0f,   0.0f, 250, 13, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_fireball,  rr_rarity_id_unusual,   offensive,260.0f,   1.0f,   0.0f, 600,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_meat,      rr_rarity_id_common,    offensive,  0.0f,1600.0f,   0.0f, 188, 13, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_bubble,    rr_rarity_id_common,    defensive,  1.0f,  25.0f,   0.0f, 150,  3, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_meteor,    rr_rarity_id_unusual,   defensive,  0.0f,   0.0f,   0.0f,  75,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_mandible,  rr_rarity_id_common,    offensive,  5.0f,  10.0f,   0.0f,  75,  0, {1,1,1,1,1,1,1,1,1,1,1}},
    {rr_petal_id_wax,       rr_rarity_id_unusual,   offensive, 10.0f,  10.0f,  10.0f,  38,  0, {2,2,2,2,2,2,2,2,2,2,2}},
    {rr_petal_id_sand,      rr_rarity_id_common,    offensive, 15.0f,  10.0f,  10.0f,  37,  0, {4,4,4,4,4,4,4,4,4,4,4}},
    {rr_petal_id_mint,      rr_rarity_id_unusual,   offensive,  5.0f,  10.0f,  10.0f,  50, 25, {1,1,1,1,1,1,1,1,1,1,1}},
    RR_FUNNY_LOOT_ITEM(001),
    RR_FUNNY_LOOT_ITEM(002),
    RR_FUNNY_LOOT_ITEM(003),
    RR_FUNNY_LOOT_ITEM(004),
    RR_FUNNY_LOOT_ITEM(005),
    RR_FUNNY_LOOT_ITEM(006),
    RR_FUNNY_LOOT_ITEM(007),
    RR_FUNNY_LOOT_ITEM(008),
    RR_FUNNY_LOOT_ITEM(009),
    RR_FUNNY_LOOT_ITEM(010),
    RR_FUNNY_LOOT_ITEM(011),
    RR_FUNNY_LOOT_ITEM(012),
    RR_FUNNY_LOOT_ITEM(013),
    RR_FUNNY_LOOT_ITEM(014),
    RR_FUNNY_LOOT_ITEM(015),
    RR_FUNNY_LOOT_ITEM(016),
    RR_FUNNY_LOOT_ITEM(017),
    RR_FUNNY_LOOT_ITEM(018),
    RR_FUNNY_LOOT_ITEM(019),
    RR_FUNNY_LOOT_ITEM(020),
    RR_FUNNY_LOOT_ITEM(021),
    RR_FUNNY_LOOT_ITEM(022),
    RR_FUNNY_LOOT_ITEM(023),
    RR_FUNNY_LOOT_ITEM(024),
    RR_FUNNY_LOOT_ITEM(025),
    RR_FUNNY_LOOT_ITEM(026),
    RR_FUNNY_LOOT_ITEM(027),
    RR_FUNNY_LOOT_ITEM(028),
    RR_FUNNY_LOOT_ITEM(029),
    RR_FUNNY_LOOT_ITEM(030),
    RR_FUNNY_LOOT_ITEM(031),
    RR_FUNNY_LOOT_ITEM(032),
    RR_FUNNY_LOOT_ITEM(033),
    RR_FUNNY_LOOT_ITEM(034),
    RR_FUNNY_LOOT_ITEM(035),
    RR_FUNNY_LOOT_ITEM(036),
    RR_FUNNY_LOOT_ITEM(037),
    RR_FUNNY_LOOT_ITEM(038),
    RR_FUNNY_LOOT_ITEM(039),
    RR_FUNNY_LOOT_ITEM(040),
    RR_FUNNY_LOOT_ITEM(041),
    RR_FUNNY_LOOT_ITEM(042),
    RR_FUNNY_LOOT_ITEM(043),
    RR_FUNNY_LOOT_ITEM(044),
    RR_FUNNY_LOOT_ITEM(045),
    RR_FUNNY_LOOT_ITEM(046),
    RR_FUNNY_LOOT_ITEM(047),
    RR_FUNNY_LOOT_ITEM(048),
    RR_FUNNY_LOOT_ITEM(049),
    RR_FUNNY_LOOT_ITEM(050),
    RR_FUNNY_LOOT_ITEM(051),
    RR_FUNNY_LOOT_ITEM(052),
    RR_FUNNY_LOOT_ITEM(053),
    RR_FUNNY_LOOT_ITEM(054),
    RR_FUNNY_LOOT_ITEM(055),
    RR_FUNNY_LOOT_ITEM(056),
    RR_FUNNY_LOOT_ITEM(057),
    RR_FUNNY_LOOT_ITEM(058),
    RR_FUNNY_LOOT_ITEM(059),
    RR_FUNNY_LOOT_ITEM(060),
    RR_FUNNY_LOOT_ITEM(061),
    RR_FUNNY_LOOT_ITEM(062),
    RR_FUNNY_LOOT_ITEM(063),
    RR_FUNNY_LOOT_ITEM(064),
    RR_FUNNY_LOOT_ITEM(065),
    RR_FUNNY_LOOT_ITEM(066),
    RR_FUNNY_LOOT_ITEM(067),
    RR_FUNNY_LOOT_ITEM(068),
    RR_FUNNY_LOOT_ITEM(069),
    RR_FUNNY_LOOT_ITEM(070),
    RR_FUNNY_LOOT_ITEM(071),
    RR_FUNNY_LOOT_ITEM(072),
    RR_FUNNY_LOOT_ITEM(073),
    RR_FUNNY_LOOT_ITEM(074),
    RR_FUNNY_LOOT_ITEM(075),
    RR_FUNNY_LOOT_ITEM(076),
    RR_FUNNY_LOOT_ITEM(077),
    RR_FUNNY_LOOT_ITEM(078),
    RR_FUNNY_LOOT_ITEM(079),
    RR_FUNNY_LOOT_ITEM(080),
    RR_FUNNY_LOOT_ITEM(081),
    RR_FUNNY_LOOT_ITEM(082),
    RR_FUNNY_LOOT_ITEM(083),
    RR_FUNNY_LOOT_ITEM(084),
    RR_FUNNY_LOOT_ITEM(085),
    RR_FUNNY_LOOT_ITEM(086),
    RR_FUNNY_LOOT_ITEM(087),
    RR_FUNNY_LOOT_ITEM(088),
    RR_FUNNY_LOOT_ITEM(089),
    RR_FUNNY_LOOT_ITEM(090),
    RR_FUNNY_LOOT_ITEM(091),
    RR_FUNNY_LOOT_ITEM(092),
    RR_FUNNY_LOOT_ITEM(093),
    RR_FUNNY_LOOT_ITEM(094),
    RR_FUNNY_LOOT_ITEM(095),
    RR_FUNNY_LOOT_ITEM(096),
    RR_FUNNY_LOOT_ITEM(097),
    RR_FUNNY_LOOT_ITEM(098),
    RR_FUNNY_LOOT_ITEM(099),
    RR_FUNNY_LOOT_ITEM(100),
};    
#undef RR_FUNNY_LOOT_ITEM

char const *RR_PETAL_NAMES[rr_petal_id_max] = {
    "Secret",   "Petal",     "Pellet",    "Fossil", "Stinger",  "Berry",   "Shell",
    "Peas",     "Leaf",      "Egg",       "Magnet", "Uranium",  "Feather", "Azalea",
    "Bone",     "Web",       "Seed",      "Gravel", "Club",     "Crest",   "Droplet",
    "Beak",     "Lightning", "Third Eye", "Nest",   "Fireball", "Meat",    "Bubble",
    "Meteor",   "Mandible",  "Wax",       "Sand",   "Mint",
    "Zoomie Feather", "Keen Sight Lens", "Sneezle Goo", "Pickle Spark",
    "Noodle Knot", "Waffle Crumb", "Tater Pebble", "Belch Bubble",
    "Gobble Beak", "Muffin Crust", "Dodo Toe", "Snort Pearl",
    "Jelly Jingle", "Banana Peel", "Sock Lint", "Pancake Flake",
    "Wiggle Slime", "Pickle Scale", "Biscuit Chip", "Cabbage Leaf",
    "Soup Drop", "Goose Guffaw", "Squeak Shell", "Pudding Coin",
    "Crumb Crown", "Disco Dust", "Yodel Echo", "Marshmallow Puff",
    "Fizzy Drop", "Toasty Ash", "Gravy Blob", "Cheese Cube",
    "Duck Quack", "Bloop Goo", "Moose Moustache", "Salsa Scoop",
    "Spaghetti Strand", "Bubblegum Blister", "Tuba Valve", "Cactus Confetti",
    "Zebra Stripe", "Cereal Flake", "Dragon Burp", "Fiasco Feather",
    "Stego Chip", "Bonbon Bounce", "Samurai Sliver", "Maraca Seed",
    "Walrus Whisker", "Nacho Chip", "Silly String", "Boing Spring",
    "Chuckle Dust", "Wacky Wax", "Prank Pebble", "Squeak Button",
    "Noodle Sauce", "Giggle Goo", "Wobble Gem", "Banana Button",
    "Waffle Syrup", "Pickle Juice", "Socks of Doom", "Tiny Crown",
    "Fuzzy Nib", "Bloop Pearl", "Doodle Nugget", "Jester Bell",
    "Foam Fang", "Quirk Quartz", "Toast Crust", "Sneeze Stardust",
    "Goofy Gear", "Lopsided Coin", "Mystery Meatball", "Confetti Chip",
    "Burp Bubble", "Spicy Crumb", "Quack Token", "Wiggly Whisker",
    "Sleepy Spark", "Fizzy Feather", "Grumpy Gumdrop", "Soup Spoon",
    "Cabbage Medal", "Waffle Wing", "Tater Tot", "Goblin Giggle",
    "Snail Slime", "Jelly Bean", "Disco Button", "Marshmallow Core",
    "Turnip Top", "Cheese Rind", "Duck Feather", "Nacho Flake",
    "Spaghetti Sauce", "Pickle Seed", "Pancake Syrup", "Rubber Band",
};
    
char const *RR_PETAL_DESCRIPTIONS[rr_petal_id_max] = {
    0,
    "It's just a petal",
    "Low damage, but there's lots",
    "It came from a dino",
    "Ow that hurts",
    "Gives your other petals more energy",
    "Poor snail",
    "Splits in 4. Or maybe 5 if you're a pro",
    "Heals you gradually",
    "Spawns a pet dinosaur to protect you",
    "Increases loot pickup radius. Stacks diminishingly",
    "Does damage to the owner and enemies in a large range",
    "It's so light it increases your movement speed. Stacks diminishingly",
    "It heals you",
    "Gives the player armor. Stacks diminishingly",
    "It slows everything down",
    "What does this one do",
    "Tiny rocks that stay on the ground and trip dinos",
    "Heavy and sturdy",
    "Increases your maximum vision range. Stacks diminishingly",
    "This mysterious petal reverses your petal rotation",
    "Stuns mobs and prevents them from moving",
    "A stunning display",
    "Your petals hate it and want to move further away. Stacks diminishingly",
    "Home sweet home",
    "Nice ball bro",
    "Meat meta",
    "Pop and you're gone. Does not stack",
    "Spawns a pet meteor to protect you",
    "Does more damage if target hp is below 50%",
    "Made by the bees",
    "Very fine",
    "Remember to feed your pets",
    "A light feather that increases your movement speed when equipped.",
    "A clear lens that lets you see farther when equipped.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
    "A silly collectible dropped by a world creature.",
};

struct rr_mob_data RR_MOB_DATA[rr_mob_id_max] = {
//   id                                     min_rarity  max_rarity              hp dmg    rad  ai_passive_rarity    ai_neutral_rarity    ai_aggro_rarity       loot
    {rr_mob_id_triceratops,        rr_rarity_id_common, rr_rarity_id_cosmas,  45, 15, 30.0f, rr_rarity_id_common, rr_rarity_id_common, rr_rarity_id_max,     {{rr_petal_id_leaf,    0.15},{rr_petal_id_fossil,    0.05}}},
    {rr_mob_id_trex,               rr_rarity_id_common, rr_rarity_id_cosmas,  40, 25, 32.0f, rr_rarity_id_common, rr_rarity_id_common, rr_rarity_id_unusual, {{rr_petal_id_stinger, 0.03},{rr_petal_id_egg,       0.05},{rr_petal_id_meat,      0.01}}},
    {rr_mob_id_fern,               rr_rarity_id_common, rr_rarity_id_cosmas,  10,  5, 24.0f, rr_rarity_id_max,    rr_rarity_id_max,    rr_rarity_id_max,     {{rr_petal_id_leaf,     0.1},{rr_petal_id_azalea,    0.25}}},
    {rr_mob_id_tree,               rr_rarity_id_common, rr_rarity_id_cosmas, 100,  5, 64.0f, rr_rarity_id_max,    rr_rarity_id_max,    rr_rarity_id_max,     {{rr_petal_id_leaf,     2.5},{rr_petal_id_peas,       2.5},{rr_petal_id_seed,      0.05}}},
    {rr_mob_id_pteranodon,         rr_rarity_id_common, rr_rarity_id_cosmas,  40, 15, 20.0f, rr_rarity_id_common, rr_rarity_id_common, rr_rarity_id_rare,    {{rr_petal_id_shell,   0.05},{rr_petal_id_beak,      0.15},{rr_petal_id_nest,      0.01}}},
    {rr_mob_id_dakotaraptor,       rr_rarity_id_common, rr_rarity_id_cosmas,  35, 10, 25.0f, rr_rarity_id_common, rr_rarity_id_common, rr_rarity_id_epic,    {{rr_petal_id_crest,    0.1},{rr_petal_id_feather,    0.1},{rr_petal_id_pellet,    0.05}}},
    {rr_mob_id_pachycephalosaurus, rr_rarity_id_common, rr_rarity_id_cosmas,  35, 20, 20.0f, rr_rarity_id_common, rr_rarity_id_common, rr_rarity_id_common,  {{rr_petal_id_fossil,   0.1},{rr_petal_id_berry,      0.1},{rr_petal_id_web,       0.05}}},
    {rr_mob_id_ornithomimus,       rr_rarity_id_common, rr_rarity_id_cosmas,  25, 10, 20.0f, rr_rarity_id_common, rr_rarity_id_common, rr_rarity_id_max,     {{rr_petal_id_feather,  0.1},{rr_petal_id_droplet,   0.05},{rr_petal_id_pellet,     0.1}}},
    {rr_mob_id_ankylosaurus,       rr_rarity_id_common, rr_rarity_id_cosmas,  50, 10, 30.0f, rr_rarity_id_common, rr_rarity_id_common, rr_rarity_id_max,     {{rr_petal_id_club,    0.15},{rr_petal_id_gravel,    0.05},{rr_petal_id_bubble,     0.1}}},
    {rr_mob_id_meteor,             rr_rarity_id_common, rr_rarity_id_cosmas, 100, 10, 32.0f, rr_rarity_id_common, rr_rarity_id_max,    rr_rarity_id_max,     {{rr_petal_id_magnet,   0.5},{rr_petal_id_uranium,   0.05},{rr_petal_id_fireball,   1.0},{rr_petal_id_meteor, 2.0}}},
    {rr_mob_id_quetzalcoatlus,     rr_rarity_id_common, rr_rarity_id_cosmas,  65, 20, 28.0f, rr_rarity_id_common, rr_rarity_id_common, rr_rarity_id_common,  {{rr_petal_id_beak,    0.05},{rr_petal_id_fossil,     0.1},{rr_petal_id_lightning, 0.01}}},
    {rr_mob_id_edmontosaurus,      rr_rarity_id_common, rr_rarity_id_cosmas,  50, 15, 30.0f, rr_rarity_id_common, rr_rarity_id_common, rr_rarity_id_max,     {{rr_petal_id_bone,    0.01},{rr_petal_id_fossil,     0.1},{rr_petal_id_third_eye, 0.05}}},
    {rr_mob_id_ant,                rr_rarity_id_common, rr_rarity_id_cosmas,  10, 10, 20.0f, rr_rarity_id_common, rr_rarity_id_max,    rr_rarity_id_max,     {{rr_petal_id_pellet,   0.1},{rr_petal_id_leaf,       0.1},{rr_petal_id_mandible,  0.05}}},
    {rr_mob_id_hornet,             rr_rarity_id_common, rr_rarity_id_cosmas,  28, 25, 25.0f, rr_rarity_id_common, rr_rarity_id_max,    rr_rarity_id_max,     {{rr_petal_id_stinger,  0.1},{rr_petal_id_crest,     0.05}}},
    {rr_mob_id_dragonfly,          rr_rarity_id_common, rr_rarity_id_cosmas,  20, 10, 25.0f, rr_rarity_id_common, rr_rarity_id_max,    rr_rarity_id_max,     {{rr_petal_id_pellet,   0.1},{rr_petal_id_magnet,    0.05}}},
    {rr_mob_id_honeybee,           rr_rarity_id_common, rr_rarity_id_cosmas,  12, 25, 22.0f, rr_rarity_id_common, rr_rarity_id_max,    rr_rarity_id_max,     {{rr_petal_id_wax,     0.05},{rr_petal_id_stinger,   0.05}}},
    {rr_mob_id_beehive,            rr_rarity_id_common, rr_rarity_id_cosmas,   0,  0, 45.0f, rr_rarity_id_common, rr_rarity_id_max,    rr_rarity_id_max,     {{rr_petal_id_wax,     0.05},{rr_petal_id_azalea,    0.05}}},
    {rr_mob_id_spider,             rr_rarity_id_common, rr_rarity_id_cosmas,  20, 25, 25.0f, rr_rarity_id_common, rr_rarity_id_max,    rr_rarity_id_max,     {{rr_petal_id_web,      0.1},{rr_petal_id_third_eye, 0.01}}},
    {rr_mob_id_house_centipede,    rr_rarity_id_common, rr_rarity_id_cosmas,  25, 10, 23.0f, rr_rarity_id_common, rr_rarity_id_max,    rr_rarity_id_max,     {{rr_petal_id_peas,     0.1},{rr_petal_id_sand,      0.05}}},
    {rr_mob_id_lanternfly,         rr_rarity_id_common, rr_rarity_id_cosmas,  20, 10, 25.0f, rr_rarity_id_common, rr_rarity_id_max,    rr_rarity_id_max,     {{rr_petal_id_mint,     0.1},{rr_petal_id_sand,      0.05}}},
    {rr_mob_id_mossling,           rr_rarity_id_common, rr_rarity_id_cosmas,  35,  8, 24.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_leaf, 0.15},{rr_petal_id_gravel, 0.12}}},
    {rr_mob_id_frostkin,           rr_rarity_id_common, rr_rarity_id_cosmas,  50, 14, 26.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_shell, 0.12},{rr_petal_id_feather, 0.08}}},
    {rr_mob_id_dune_scuttler,      rr_rarity_id_common, rr_rarity_id_cosmas,  42, 16, 25.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_gravel, 0.16},{rr_petal_id_magnet, 0.04}}},
    {rr_mob_id_bloom_warden,       rr_rarity_id_common, rr_rarity_id_cosmas,  55, 17, 28.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_berry, 0.12},{rr_petal_id_seed, 0.05}}},
    {rr_mob_id_cinderling,         rr_rarity_id_common, rr_rarity_id_cosmas,  65, 22, 27.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_fireball, 0.08},{rr_petal_id_uranium, 0.04}}},
    {rr_mob_id_prism_sentinel,     rr_rarity_id_common, rr_rarity_id_cosmas,  80, 20, 30.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_uranium, 0.08},{rr_petal_id_lightning, 0.03}}},
    {rr_mob_id_star_golem,         rr_rarity_id_common, rr_rarity_id_cosmas, 120, 28, 36.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_meteor, 0.04},{rr_petal_id_third_eye, 0.02}}},
    {rr_mob_id_brambleback,        rr_rarity_id_common, rr_rarity_id_cosmas,  70, 18, 30.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_berry, 0.12},{rr_petal_id_club, 0.04}}},
    {rr_mob_id_mire_lantern,       rr_rarity_id_common, rr_rarity_id_cosmas,  38, 20, 23.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_mint, 0.12},{rr_petal_id_web, 0.05}}},
    {rr_mob_id_sandglass_burrower, rr_rarity_id_common, rr_rarity_id_cosmas,  85, 16, 31.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_gravel, 0.18},{rr_petal_id_magnet, 0.03}}},
    {rr_mob_id_ashen_drifter,      rr_rarity_id_common, rr_rarity_id_cosmas,  58, 25, 28.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_fireball, 0.06},{rr_petal_id_uranium, 0.03}}},
    {rr_mob_id_cloud_hopper,       rr_rarity_id_common, rr_rarity_id_cosmas,  48, 18, 25.0f, rr_rarity_id_common, rr_rarity_id_unusual, rr_rarity_id_rare, {{rr_petal_id_feather, 0.12},{rr_petal_id_lightning, 0.03}}},
#define RR_FUNNY_MOB(id, hp, damage, radius, loot_a, chance_a, loot_b, chance_b) \
    {                                                                            \
        rr_mob_id_##id, rr_rarity_id_common, rr_rarity_id_cosmas, hp, damage,    \
            radius, rr_rarity_id_common, rr_rarity_id_unusual,                  \
            rr_rarity_id_rare,                                                  \
            {{rr_petal_id_##loot_a, chance_a},                                  \
             {rr_petal_id_##loot_b, chance_b}}                                  \
    }
    RR_FUNNY_MOB(sir_wobbletoes, 34, 9, 25.0f, loot_001, 0.22f, loot_002, 0.08f),
    RR_FUNNY_MOB(sneezasaurus, 42, 12, 27.0f, loot_003, 0.22f, loot_004, 0.08f),
    RR_FUNNY_MOB(pickle_puff, 30, 8, 24.0f, loot_005, 0.22f, loot_006, 0.08f),
    RR_FUNNY_MOB(noodle_knight, 48, 15, 29.0f, loot_007, 0.22f, loot_008, 0.08f),
    RR_FUNNY_MOB(waffle_wyvern, 55, 18, 31.0f, loot_009, 0.22f, loot_010, 0.08f),
    RR_FUNNY_MOB(tater_titan, 80, 14, 34.0f, loot_011, 0.22f, loot_012, 0.08f),
    RR_FUNNY_MOB(belch_beetle, 38, 17, 24.0f, loot_013, 0.22f, loot_014, 0.08f),
    RR_FUNNY_MOB(gobble_goblin, 45, 16, 26.0f, loot_015, 0.22f, loot_016, 0.08f),
    RR_FUNNY_MOB(muffin_mimic, 60, 12, 28.0f, loot_017, 0.22f, loot_018, 0.08f),
    RR_FUNNY_MOB(derpy_dodo, 32, 11, 25.0f, loot_019, 0.22f, loot_020, 0.08f),
    RR_FUNNY_MOB(snort_snail, 40, 10, 23.0f, loot_021, 0.22f, loot_022, 0.08f),
    RR_FUNNY_MOB(jelly_jester, 44, 13, 26.0f, loot_023, 0.22f, loot_024, 0.08f),
    RR_FUNNY_MOB(banana_baron, 52, 16, 28.0f, loot_025, 0.22f, loot_026, 0.08f),
    RR_FUNNY_MOB(sock_sorcerer, 38, 19, 25.0f, loot_027, 0.22f, loot_028, 0.08f),
    RR_FUNNY_MOB(pancake_pouncer, 47, 17, 27.0f, loot_029, 0.22f, loot_030, 0.08f),
    RR_FUNNY_MOB(wiggle_worm, 28, 12, 22.0f, loot_031, 0.22f, loot_032, 0.08f),
    RR_FUNNY_MOB(pickleback, 66, 20, 30.0f, loot_033, 0.22f, loot_034, 0.08f),
    RR_FUNNY_MOB(biscuit_brawler, 58, 22, 29.0f, loot_035, 0.22f, loot_036, 0.08f),
    RR_FUNNY_MOB(cabbage_captain, 62, 18, 30.0f, loot_037, 0.22f, loot_038, 0.08f),
    RR_FUNNY_MOB(soup_specter, 36, 21, 26.0f, loot_039, 0.22f, loot_040, 0.08f),
    RR_FUNNY_MOB(goose_gremlin, 44, 20, 27.0f, loot_041, 0.22f, loot_042, 0.08f),
    RR_FUNNY_MOB(squeaky_squid, 50, 18, 28.0f, loot_043, 0.22f, loot_044, 0.08f),
    RR_FUNNY_MOB(pudding_pirate, 70, 19, 31.0f, loot_045, 0.22f, loot_046, 0.08f),
    RR_FUNNY_MOB(crumb_crab, 54, 17, 28.0f, loot_047, 0.22f, loot_048, 0.08f),
    RR_FUNNY_MOB(disco_turnip, 42, 22, 26.0f, loot_049, 0.22f, loot_050, 0.08f),
    RR_FUNNY_MOB(yodel_yeti, 90, 24, 35.0f, loot_051, 0.22f, loot_052, 0.08f),
    RR_FUNNY_MOB(marshmallow_marauder, 75, 20, 32.0f, loot_053, 0.22f, loot_054, 0.08f),
    RR_FUNNY_MOB(fizzy_frog, 40, 18, 25.0f, loot_055, 0.22f, loot_056, 0.08f),
    RR_FUNNY_MOB(toasty_troll, 82, 25, 34.0f, loot_057, 0.22f, loot_058, 0.08f),
    RR_FUNNY_MOB(gravy_golem, 110, 22, 38.0f, loot_059, 0.22f, loot_060, 0.08f),
    RR_FUNNY_MOB(cheese_chomper, 65, 26, 31.0f, loot_061, 0.22f, loot_062, 0.08f),
    RR_FUNNY_MOB(rubber_duck_ranger, 48, 23, 28.0f, loot_063, 0.22f, loot_064, 0.08f),
    RR_FUNNY_MOB(bloop_bat, 36, 24, 24.0f, loot_065, 0.22f, loot_066, 0.08f),
    RR_FUNNY_MOB(mildly_mad_moose, 95, 27, 37.0f, loot_067, 0.22f, loot_068, 0.08f),
    RR_FUNNY_MOB(salsa_sasquatch, 88, 26, 36.0f, loot_069, 0.22f, loot_070, 0.08f),
    RR_FUNNY_MOB(spaghetti_specter, 58, 28, 30.0f, loot_071, 0.22f, loot_072, 0.08f),
    RR_FUNNY_MOB(bubblegum_bison, 100, 25, 38.0f, loot_073, 0.22f, loot_074, 0.08f),
    RR_FUNNY_MOB(tiny_tuba_turtle, 62, 21, 30.0f, loot_075, 0.22f, loot_076, 0.08f),
    RR_FUNNY_MOB(confused_cactus, 72, 23, 32.0f, loot_077, 0.22f, loot_078, 0.08f),
    RR_FUNNY_MOB(zoomie_zebra, 54, 30, 29.0f, loot_079, 0.22f, loot_080, 0.08f),
    RR_FUNNY_MOB(cereal_sentinel, 85, 27, 35.0f, loot_081, 0.22f, loot_082, 0.08f),
    RR_FUNNY_MOB(snack_dragon, 120, 32, 40.0f, loot_083, 0.22f, loot_084, 0.08f),
    RR_FUNNY_MOB(fluffy_fiasco, 74, 29, 34.0f, loot_085, 0.22f, loot_086, 0.08f),
    RR_FUNNY_MOB(sleepy_stegosnack, 105, 26, 39.0f, loot_087, 0.22f, loot_088, 0.08f),
    RR_FUNNY_MOB(boing_bonbon, 60, 31, 31.0f, loot_089, 0.22f, loot_090, 0.08f),
    RR_FUNNY_MOB(soggy_samurai, 92, 33, 36.0f, loot_091, 0.22f, loot_092, 0.08f),
    RR_FUNNY_MOB(maraca_mandrill, 68, 30, 33.0f, loot_093, 0.22f, loot_094, 0.08f),
    RR_FUNNY_MOB(wobbly_walrus, 115, 29, 40.0f, loot_095, 0.22f, loot_096, 0.08f),
    RR_FUNNY_MOB(noisy_nacho, 80, 32, 35.0f, loot_097, 0.22f, loot_098, 0.08f),
    RR_FUNNY_MOB(giggle_gremlin, 72, 34, 33.0f, loot_099, 0.22f, loot_100, 0.08f),
#undef RR_FUNNY_MOB
};

char const *RR_MOB_NAMES[rr_mob_id_max] = {
"Triceratops","T-Rex","Fern","Tree","Pteranodon","Dakotaraptor",
"Pachycephalosaurus","Ornithomimus","Ankylosaurus","Meteor",
"Quetzalcoatlus","Edmontosaurus","Ant","Hornet","Dragonfly",
"Honeybee","Beehive","Spider","House Centipede","Lanternfly",
"Mossling","Frostkin","Dune Scuttler","Bloom Warden","Cinderling",
"Prism Sentinel","Star Golem","Brambleback","Mire Lantern",
"Sandglass Burrower","Ashen Drifter","Cloud Hopper",
"Sir Wobbletoes","Sneezasaurus","Pickle Puff","Noodle Knight","Waffle Wyvern",
"Tater Titan","Belch Beetle","Gobble Goblin","Muffin Mimic","Derpy Dodo",
"Snort Snail","Jelly Jester","Banana Baron","Sock Sorcerer","Pancake Pouncer",
"Wiggle Worm","Pickleback","Biscuit Brawler","Cabbage Captain","Soup Specter",
"Goose Gremlin","Squeaky Squid","Pudding Pirate","Crumb Crab","Disco Turnip",
"Yodel Yeti","Marshmallow Marauder","Fizzy Frog","Toasty Troll","Gravy Golem",
"Cheese Chomper","Rubber Duck Ranger","Bloop Bat","Mildly Mad Moose",
"Salsa Sasquatch","Spaghetti Specter","Bubblegum Bison","Tiny Tuba Turtle",
"Confused Cactus","Zoomie Zebra","Cereal Sentinel","Snack Dragon",
"Fluffy Fiasco","Sleepy Stegosnack","Boing Bonbon","Soggy Samurai",
"Maraca Mandrill","Wobbly Walrus","Noisy Nacho","Giggle Gremlin"
};

uint32_t RR_MOB_DIFFICULTY_COEFFICIENTS[rr_mob_id_max] = {
    3, //tric
    4, //trex
    1, //fern
    2, //tree
    5, //pter
    5, //dako
    3, //pachy
    2, //ornith
    4, //anky
    1, //meteor
    5, //quetz
    3, //edmo
    0, //ant
    0, //hornet
    0, //dragonfly
    0, //honeybee
    0, //beehive
    0, //spider
    0, //house centipede
    0, //lanternfly
    2, //mossling
    3, //frostkin
    3, //dune scuttler
    4, //bloom warden
    5, //cinderling
    6, //prism sentinel
    8, //star golem
    5, //brambleback
    3, //mire lantern
    5, //sandglass burrower
    6, //ashen drifter
    4, //cloud hopper
    2, 2, 2, 2,
    3, 3, 3, 3, 3, 3, 3, 3,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    5, 5, 5, 5,
    6, 6, 6, 6, 6, 6, 6, 6,
    7, 7, 7, 7,
    8, 8, 8, 8,
    9, 9, 9,
    10, 10, 10,
};

double RR_HELL_CREEK_MOB_ID_RARITY_COEFFICIENTS[rr_mob_id_max] = {
    50,   //tric
    100,  //trex
    15,   //fern
    0.25, //tree
    75,   //pter
    50,   //dako
    25,   //pachy
    40,   //ornith
    25,   //anky
    1,    //meteor
    75,   //quetz
    25,   //edmo
};

double RR_GARDEN_MOB_ID_RARITY_COEFFICIENTS[rr_mob_id_max] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 10};

struct rr_petal_rarity_scale RR_PETAL_RARITY_SCALE[rr_rarity_id_max] = {
    {1,    240, 45 },
    {1.8,  120, 60 },
    {3.5,  60,  75 },
    {6.8,  30,  100},
    {12.5, 15,  125},
    {24.5, 7.5, 150},
    {60,   2.5, 200},
    {180,  0.5, 250},
    {360,  0.25, 300},
    {720,  0.1,  350},
    {1440, 0.05, 400},
};

struct rr_mob_rarity_scale RR_MOB_RARITY_SCALING[rr_rarity_id_max] = {
    {1,      1,    1  },
    {2.4,    1.7,  1.2},
    {6,      2.9,  1.5}, 
    {14.4,   5,    2  },
    {40,     8.5,  2.8},
    {192,    14.5, 4  },
    {2560,   24.6, 5.5},
    {38400,  42,   7  },
    {100000, 70,   8  },
    {250000, 110,  9  },
    {600000, 170,  10 },
};
// clang-format on

uint32_t RR_RARITY_COLORS[rr_rarity_id_max] = {
    0xff7eef6d, 0xffffe65d, 0xff4d52e3, 0xff861fde, 0xffde1f1f,
    0xff1fdbde, 0xffff2b75, 0xff2bffa3, 0xffffa52b, 0xfff4f4f4,
    0xffa020f0};

char const *RR_RARITY_NAMES[rr_rarity_id_max] = {
    "Common", "Unusual", "Rare",      "Epic",   "Legendary", "Mythic",
    "Ultra",  "Super",   "Omega",     "God",    "Cosmas"};

#ifdef PVP
uint64_t RR_PVP_POINTS_PER_RARITY[rr_rarity_id_max] = {
    20, 100, 1000, 10000, 150000, 2250000, 45000000, 900000000,
    18000000000, 360000000000, 7200000000000};
#endif

double RR_MOB_WAVE_RARITY_COEFFICIENTS[rr_rarity_id_max + 1] = {
    0, 1, 6, 10, 15, 25, 160, 1200, 250, 1250, 6250, 31250};

double RR_DROP_RARITY_COEFFICIENTS[rr_rarity_id_max] = {
    0, 1, 8, 15, 40, 150, 500, 2500, 12500, 62500, 312500};
double RR_MOB_LOOT_RARITY_COEFFICIENTS[rr_rarity_id_max] = {
    2.5, 4, 6, 15, 35, 50, 125, 150, 200, 250, 300};

static void init_game_coefficients()
{
    double sum = 1;
    double sum2 = 1;
    for (uint64_t a = 1; a < rr_rarity_id_max; ++a)
        RR_MOB_LOOT_RARITY_COEFFICIENTS[a] *=
            RR_MOB_LOOT_RARITY_COEFFICIENTS[a - 1];
    for (uint64_t a = 1; a < rr_rarity_id_max - 1; ++a)
    {
        sum += (RR_DROP_RARITY_COEFFICIENTS[a + 1] =
                    RR_DROP_RARITY_COEFFICIENTS[a] /
                    RR_DROP_RARITY_COEFFICIENTS[a + 1]);
    }
    for (uint64_t a = 1; a < rr_rarity_id_max; ++a)
    {
        RR_DROP_RARITY_COEFFICIENTS[a] = RR_DROP_RARITY_COEFFICIENTS[a] / sum +
                                         RR_DROP_RARITY_COEFFICIENTS[a - 1];
    }
    RR_DROP_RARITY_COEFFICIENTS[rr_rarity_id_max - 1] = 1;
    for (uint64_t a = 1; a < rr_rarity_id_max; ++a)
    {
        sum2 += (RR_MOB_WAVE_RARITY_COEFFICIENTS[a + 1] =
                     RR_MOB_WAVE_RARITY_COEFFICIENTS[a] /
                     RR_MOB_WAVE_RARITY_COEFFICIENTS[a + 1]);
    }
    for (uint64_t a = 1; a <= rr_rarity_id_max; ++a)
    {
        RR_MOB_WAVE_RARITY_COEFFICIENTS[a] =
            RR_MOB_WAVE_RARITY_COEFFICIENTS[a] / sum2 +
            RR_MOB_WAVE_RARITY_COEFFICIENTS[a - 1];
    }
    RR_MOB_WAVE_RARITY_COEFFICIENTS[rr_rarity_id_max] = 1;
    for (uint64_t mob = 1; mob < rr_mob_id_max; ++mob)
    {
        RR_HELL_CREEK_MOB_ID_RARITY_COEFFICIENTS[mob] +=
            RR_HELL_CREEK_MOB_ID_RARITY_COEFFICIENTS[mob - 1];
        RR_GARDEN_MOB_ID_RARITY_COEFFICIENTS[mob] +=
            RR_GARDEN_MOB_ID_RARITY_COEFFICIENTS[mob - 1];
    }
    for (uint64_t mob = 0; mob < rr_mob_id_max; ++mob)
    {
        RR_HELL_CREEK_MOB_ID_RARITY_COEFFICIENTS[mob] /=
            RR_HELL_CREEK_MOB_ID_RARITY_COEFFICIENTS[rr_mob_id_max - 1];
        RR_GARDEN_MOB_ID_RARITY_COEFFICIENTS[mob] /=
            RR_GARDEN_MOB_ID_RARITY_COEFFICIENTS[rr_mob_id_max - 1];
    }
}

#define offset(a, b)                                                           \
    ((x + a < 0 || y + b < 0 || x + a >= size / 2 || y + b >= size / 2)        \
         ? 0                                                                   \
         : template[(y + b) * size / 2 + x + a])
#define maze_grid(x, y) maze[(y)*size + (x)]

static void init_maze(uint32_t size, uint8_t *template,
                      struct rr_maze_grid *maze)
{
    for (int32_t y = 0; y < size / 2; ++y)
    {
        for (int32_t x = 0; x < size / 2; ++x)
        {
            uint8_t this_tile = offset(0, 0);
            maze_grid(x * 2, y * 2).difficulty = this_tile;
            maze_grid(x * 2 + 1, y * 2).difficulty = this_tile;
            maze_grid(x * 2, y * 2 + 1).difficulty = this_tile;
            maze_grid(x * 2 + 1, y * 2 + 1).difficulty = this_tile;
            this_tile = this_tile != 0;
            // top left
            uint8_t top = offset(0, -1);
            uint8_t bottom = offset(0, 1);
            if (this_tile)
            {
                if (top == 0)
                {
                    if (offset(-1, 0) == 0)
                        maze_grid(x * 2, y * 2).value = 7;
                    else
                        maze_grid(x * 2, y * 2).value = this_tile;
                    if (offset(1, 0) == 0)
                        maze_grid(x * 2 + 1, y * 2).value = 5;
                    else
                        maze_grid(x * 2 + 1, y * 2).value = this_tile;
                }
                else
                {
                    maze_grid(x * 2, y * 2).value = this_tile;
                    maze_grid(x * 2 + 1, y * 2).value = this_tile;
                }
                if (bottom == 0)
                {
                    if (offset(-1, 0) == 0)
                        maze_grid(x * 2, y * 2 + 1).value = 6;
                    else
                        maze_grid(x * 2, y * 2 + 1).value = this_tile;
                    if (offset(1, 0) == 0)
                        maze_grid(x * 2 + 1, y * 2 + 1).value = 4;
                    else
                        maze_grid(x * 2 + 1, y * 2 + 1).value = this_tile;
                }
                else
                {
                    maze_grid(x * 2, y * 2 + 1).value = this_tile;
                    maze_grid(x * 2 + 1, y * 2 + 1).value = this_tile;
                }
            }
            else
            {
                if (top)
                {
                    if (offset(-1, 0) && offset(-1, -1))
                        maze_grid(x * 2, y * 2).value = 15;
                    else
                        maze_grid(x * 2, y * 2).value = this_tile;
                    if (offset(1, 0) && offset(1, -1))
                        maze_grid(x * 2 + 1, y * 2).value = 13;
                    else
                        maze_grid(x * 2 + 1, y * 2).value = this_tile;
                }
                else
                {
                    maze_grid(x * 2, y * 2).value = this_tile;
                    maze_grid(x * 2 + 1, y * 2).value = this_tile;
                }
                if (bottom)
                {
                    if (offset(-1, 0) && offset(-1, 1))
                        maze_grid(x * 2, y * 2 + 1).value = 14;
                    else
                        maze_grid(x * 2, y * 2 + 1).value = this_tile;
                    if (offset(1, 0) && offset(1, 1))
                        maze_grid(x * 2 + 1, y * 2 + 1).value = 12;
                    else
                        maze_grid(x * 2 + 1, y * 2 + 1).value = this_tile;
                }
                else
                {
                    maze_grid(x * 2, y * 2 + 1).value = this_tile;
                    maze_grid(x * 2 + 1, y * 2 + 1).value = this_tile;
                }
            }
        }
    }
}

static void print_chances(float difficulty)
{
    printf("-----Chances for %.0f-----\n", difficulty);
    uint32_t rarity_cap = rr_rarity_id_common + (difficulty + 7) / 8;
    if (rarity_cap >= rr_rarity_id_max)
        rarity_cap = rr_rarity_id_max - 1;
    uint32_t rarity = rarity_cap >= 2 ? rarity_cap - 2 : 0;
    for (; rarity <= rarity_cap; ++rarity)
    {
        float start =
            rarity == 0
                ? 0
                : pow(1 - (1 - RR_MOB_WAVE_RARITY_COEFFICIENTS[rarity]) * 0.3,
                      pow(1.5, difficulty));
        float end =
            rarity == rarity_cap
                ? 1
                : pow(1 - (1 - RR_MOB_WAVE_RARITY_COEFFICIENTS[rarity + 1]) *
                              0.3,
                      pow(1.5, difficulty));
        printf("%s: %.9f (1 per %.4f)\n", RR_RARITY_NAMES[rarity], end - start,
               1 / (end - start));
    }
}

double RR_BASE_CRAFT_CHANCES[rr_rarity_id_max - 1] = {
    0.5, 0.3, 0.15, 0.05, 0.03, 0.02, 0.015, 0.01, 0.0075, 0.005};
double RR_CRAFT_CHANCES[rr_rarity_id_max - 1];

static double from_prd_base(double C)
{
    double pProcOnN = 0;
    double pProcByN = 0;
    double sumNpProcOnN = 0;

    double maxFails = ceil(1 / C);
    for (uint32_t N = 1; N <= maxFails; ++N)
    {
        pProcOnN = fmin(1, N * C) * (1 - pProcByN);
        pProcByN += pProcOnN;
        sumNpProcOnN += N * pProcOnN;
    }
    return (1 / sumNpProcOnN);
}

static double get_prd_base(double p)
{
    if (p == 0)
        return 0;
    double Cupper = p;
    double Clower = 0;
    double Cmid = p / 2;
    double p1 = 0;
    double p2 = 1;
    while (1)
    {
        Cmid = (Cupper + Clower) / 2;
        p1 = from_prd_base(Cmid);
        if (fabs(p1 - p2) <= 0)
            break;

        if (p1 > p)
            Cupper = Cmid;
        else
            Clower = Cmid;
        p2 = p1;
    }
    return Cmid;
}

#define init(MAZE)                                                             \
    init_maze(sizeof(RR_MAZE_##MAZE[0]) / sizeof(struct rr_maze_grid),         \
              &RR_MAZE_TEMPLATE_##MAZE[0][0], &RR_MAZE_##MAZE[0][0]);

#define WORLD_TEMPLATE_DIM 150
static uint8_t RR_WORLD_REGION_TEMPLATE[WORLD_TEMPLATE_DIM]
                                                 [WORLD_TEMPLATE_DIM];

static void world_set_cell(uint32_t x, uint32_t y, uint8_t region,
                           uint8_t difficulty)
{
    if (x >= WORLD_TEMPLATE_DIM || y >= WORLD_TEMPLATE_DIM)
        return;
    RR_MAZE_TEMPLATE_WORLD[y][x] = difficulty;
    RR_WORLD_REGION_TEMPLATE[y][x] = region;
}

static void world_mark_ellipse(int32_t center_x, int32_t center_y, float rx,
                               float ry, uint8_t region, uint8_t difficulty)
{
    for (uint32_t y = 0; y < WORLD_TEMPLATE_DIM; ++y)
        for (uint32_t x = 0; x < WORLD_TEMPLATE_DIM; ++x)
        {
            float dx = ((int32_t)x - center_x) / rx;
            float dy = ((int32_t)y - center_y) / ry;
            if (dx * dx + dy * dy <= 1)
                world_set_cell(x, y, region, difficulty);
        }
}

static void world_mark_rectangle(uint32_t left, uint32_t top, uint32_t right,
                                 uint32_t bottom, uint8_t region,
                                 uint8_t difficulty)
{
    for (uint32_t y = top; y <= bottom; ++y)
        for (uint32_t x = left; x <= right; ++x)
            world_set_cell(x, y, region, difficulty);
}

static void world_mark_bridge(float start_x, float start_y, float end_x,
                              float end_y, float width)
{
    float dx = end_x - start_x;
    float dy = end_y - start_y;
    float length_squared = dx * dx + dy * dy;
    float radius_squared = width * width / 4;
    for (uint32_t y = 0; y < WORLD_TEMPLATE_DIM; ++y)
        for (uint32_t x = 0; x < WORLD_TEMPLATE_DIM; ++x)
        {
            float t = ((x - start_x) * dx + (y - start_y) * dy) /
                      length_squared;
            t = rr_fclamp(t, 0, 1);
            float nearest_x = start_x + t * dx;
            float nearest_y = start_y + t * dy;
            float distance_x = x - nearest_x;
            float distance_y = y - nearest_y;
            if (distance_x * distance_x + distance_y * distance_y <=
                radius_squared + 0.25f)
                world_set_cell(x, y, rr_world_region_bridge, 8);
        }
}

static void init_world_maze(void)
{
    world_mark_ellipse(75, 43, 12, 8, rr_world_region_snow, 12);
    world_mark_ellipse(45, 69, 10, 14, rr_world_region_taiga, 16);
    world_mark_ellipse(105, 69, 10, 14, rr_world_region_desert, 16);
    world_mark_ellipse(55, 103, 14, 10, rr_world_region_jungle, 20);
    world_mark_ellipse(95, 103, 14, 10, rr_world_region_swamp, 20);
    world_mark_ellipse(75, 111, 10, 4, rr_world_region_nether, 28);
    world_mark_rectangle(67, 61, 83, 77, rr_world_region_hub, 4);
    world_mark_rectangle(69, 85, 81, 93, rr_world_region_hub, 8);

    world_mark_ellipse(75, 15, 13, 12, rr_world_region_ashlands, 36);
    world_mark_ellipse(135, 45, 12, 12, rr_world_region_crystal_caves, 44);
    world_mark_ellipse(15, 75, 12, 12, rr_world_region_skylands, 52);
    world_mark_ellipse(135, 95, 12, 12, rr_world_region_voidlands, 60);
    world_mark_ellipse(45, 135, 13, 12, rr_world_region_divine_gardens, 68);
    world_mark_ellipse(105, 135, 13, 12, rr_world_region_cosmic_expanse, 76);

    world_mark_bridge(75, 51, 75, 61, 1.5f);
    world_mark_bridge(55, 69, 67, 69, 1.5f);
    world_mark_bridge(83, 69, 95, 69, 1.5f);
    world_mark_bridge(75, 77, 75, 85, 1.5f);
    world_mark_bridge(69, 89, 55, 103, 1.5f);
    world_mark_bridge(81, 89, 95, 103, 1.5f);
    world_mark_bridge(75, 93, 75, 107, 1.5f);

    world_mark_bridge(75, 27, 75, 35, 1.5f);
    world_mark_bridge(123, 55, 115, 69, 1.5f);
    world_mark_bridge(27, 75, 35, 69, 1.5f);
    world_mark_bridge(123, 95, 109, 103, 1.5f);
    world_mark_bridge(135, 57, 135, 83, 1.5f);
    world_mark_bridge(50, 123, 55, 113, 1.5f);
    world_mark_bridge(100, 123, 95, 113, 1.5f);

    init(WORLD);
    for (uint32_t y = 0; y < WORLD_TEMPLATE_DIM; ++y)
        for (uint32_t x = 0; x < WORLD_TEMPLATE_DIM; ++x)
            for (uint32_t dy = 0; dy < 2; ++dy)
                for (uint32_t dx = 0; dx < 2; ++dx)
                    RR_MAZE_WORLD[y * 2 + dy][x * 2 + dx].region =
                        RR_WORLD_REGION_TEMPLATE[y][x];
}

void rr_static_data_init()
{
    for (uint32_t r = 0; r < rr_rarity_id_max - 1; ++r)
        RR_CRAFT_CHANCES[r] = get_prd_base(RR_BASE_CRAFT_CHANCES[r]);
    init_game_coefficients();
    init(HELL_CREEK);
    init(BURROW);
    init(PVP);
    init_world_maze();
#ifdef RR_SERVER
    print_chances(1);  // c
    print_chances(4);  // C
    print_chances(8);  // u
    print_chances(12); // U
    print_chances(16); // r
    print_chances(20); // R
    print_chances(24); // e
    print_chances(28); // E
    print_chances(32); // l
    print_chances(36); // L
    print_chances(40); // m
    print_chances(44); // M
    print_chances(48); // x
    print_chances(52); // X
    print_chances(56); // a
    print_chances(60); // A
#endif
}

double xp_to_reach_level(uint32_t level)
{
    if (level <= 60)
        return (level + 5) * pow(1.175, level);
    double base = (level + 5) * pow(1.175, 60);
    for (uint32_t i = 60; i < level; ++i)
        base *= rr_fclamp(1.18 - 0.0075 * (i - 60), 1.1, 1.18);
    return base;
}

uint32_t level_from_xp(double xp)
{
    uint32_t level = 1;
    while (xp >= xp_to_reach_level(level + 1))
        xp -= xp_to_reach_level(++level);
    return level;
}

#define _ 0
#define c 1
#define C 4
#define u 8
#define U 12
#define r 16
#define R 20
#define e 24
#define E 28
#define l 32
#define L 36
#define m 40
#define M 44
#define x 48
#define X 52
#define a 56
#define A 60

#define RR_DEFINE_MAZE(name, size)                                             \
    struct rr_maze_grid RR_MAZE_##name[size][size];                            \
    uint8_t RR_MAZE_TEMPLATE_##name[size / 2][size / 2]
// clang-format off
RR_DEFINE_MAZE(HELL_CREEK, 80) = {
//                     11  13  15  17  19  21  23  25  27  29  31  33  35  37  39
// 1 2 3 4 5 6 7 8 9 10  12  14  16  18  20  22  24  26  28  30  32  34  36  38
{_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}, // 0
{_,A,A,A,A,A,_,_,X,X,X,X,x,x,x,x,x,x,x,x,x,x,x,M,M,M,M,M,M,M,M,M,M,M,M,M,M,x,x,_}, // 1
{_,A,A,A,_,_,_,X,X,X,X,_,_,x,x,x,_,_,_,x,_,x,x,_,_,_,_,_,_,M,_,_,M,M,M,x,_,_,x,_}, // 2
{_,A,A,a,a,_,_,X,X,X,_,_,X,X,x,_,_,x,x,x,x,x,_,_,M,M,M,M,_,M,M,_,_,_,x,x,x,_,_,_}, // 3
{_,A,_,a,a,a,_,_,X,_,_,X,X,X,_,_,x,x,x,x,_,x,_,M,M,M,_,M,M,M,M,M,_,x,x,x,x,x,_,_}, // 4
{_,A,_,_,a,a,a,_,_,_,X,X,X,_,_,X,x,x,_,x,x,x,_,M,M,_,_,_,_,M,M,_,_,x,x,x,x,x,_,_}, // 5
{_,_,_,_,_,a,a,_,_,X,X,X,_,_,X,X,X,_,_,x,_,x,_,M,M,_,M,M,_,_,m,_,_,_,x,x,x,_,_,_}, // 6
{_,_,_,_,a,a,_,_,X,X,X,_,_,X,X,X,_,_,x,x,x,x,_,M,M,M,M,M,M,_,m,_,m,_,_,x,_,_,m,_}, // 7
{_,_,_,a,a,_,_,a,X,X,_,_,_,_,X,X,X,_,_,_,x,x,_,M,M,_,M,M,M,_,m,_,m,m,_,_,_,m,m,_}, // 8
{_,_,X,X,_,_,a,a,a,_,_,x,_,_,X,X,X,X,X,_,x,x,_,_,M,_,_,M,M,_,m,_,m,m,m,m,_,_,L,_}, // 9
{_,X,X,_,_,a,a,a,_,_,x,x,_,X,X,_,_,_,X,_,x,X,X,_,M,M,_,_,_,_,m,_,_,m,m,m,m,_,L,_}, // 10
{_,X,X,_,a,a,a,_,_,x,x,x,_,X,X,_,a,X,X,_,X,X,X,_,_,m,m,m,m,m,m,m,m,m,m,m,L,L,L,_}, // 11
{_,X,X,_,_,a,a,_,x,x,x,x,_,X,X,_,_,_,X,_,X,_,_,_,_,_,m,m,m,m,_,_,_,_,_,_,L,L,L,_}, // 12
{_,_,X,X,_,_,_,_,x,x,_,x,_,X,X,_,a,_,a,_,X,_,A,A,a,_,_,_,_,_,_,A,A,A,A,_,_,_,L,_}, // 13
{_,_,_,X,X,_,_,x,x,_,_,M,_,_,X,a,a,a,a,_,X,_,_,a,a,a,a,a,a,a,a,a,A,A,A,A,_,_,L,_}, // 14
{_,m,_,_,X,X,x,x,_,_,M,M,_,_,_,a,a,a,_,_,X,X,_,_,a,_,_,a,_,_,_,_,A,A,A,A,A,_,L,_}, // 15
{_,m,m,_,_,X,X,_,_,M,M,M,_,a,_,_,_,_,_,X,X,X,X,_,_,_,a,a,_,_,E,_,_,_,_,_,_,_,L,_}, // 16
{_,m,m,m,_,_,_,_,_,_,_,M,_,a,a,a,a,X,X,X,X,X,X,X,a,a,a,_,_,E,E,l,_,_,l,l,l,_,L,_}, // 17
{_,m,m,m,_,M,M,M,_,M,M,M,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,E,E,_,l,l,_,l,_,l,_,L,_}, // 18
{_,m,_,m,m,m,_,M,M,M,M,M,_,e,e,e,e,e,e,e,e,_,E,E,E,E,E,E,E,_,_,_,l,l,l,_,l,L,L,_}, // 19
{_,m,_,_,_,_,_,_,_,_,_,_,_,e,e,e,e,e,_,_,e,E,E,_,_,_,_,_,E,E,_,l,l,_,_,_,_,_,_,_}, // 20
{_,m,m,m,L,L,L,_,l,l,l,l,_,_,_,_,e,e,e,_,_,_,_,_,R,R,R,_,_,E,E,l,_,_,U,U,U,U,U,_}, // 21
{_,_,_,_,_,_,L,_,l,l,l,l,l,l,l,_,_,e,e,e,e,e,R,R,R,R,R,R,_,_,E,_,_,_,U,U,_,_,U,_}, // 22
{_,L,L,_,L,L,L,_,_,_,_,l,l,_,l,l,_,_,_,e,_,_,_,_,_,R,R,R,R,_,_,_,r,_,_,r,r,_,U,_}, // 23
{_,_,L,_,_,L,_,_,l,l,_,_,l,l,l,l,l,_,e,e,e,_,c,c,_,_,R,R,R,R,R,R,r,r,_,r,r,_,U,_}, // 24
{_,_,L,L,L,L,_,l,l,l,l,_,l,_,l,_,l,_,e,e,e,_,c,c,c,_,_,_,_,_,_,_,r,r,_,_,r,_,U,_}, // 25
{_,l,L,_,_,_,_,l,l,l,l,_,l,l,l,l,l,_,_,e,_,_,_,c,_,_,C,_,C,C,u,_,_,r,r,r,r,_,U,_}, // 26
{_,l,_,_,l,l,_,_,_,l,_,_,l,_,l,l,_,_,e,e,_,_,_,C,C,_,C,C,C,_,u,u,_,_,_,_,_,_,U,_}, // 27
{_,l,_,_,l,l,l,l,l,l,l,l,l,l,l,_,_,e,e,_,_,M,_,_,C,C,C,_,C,u,u,u,u,u,u,u,u,u,u,_}, // 28
{_,l,l,_,_,_,_,_,_,l,_,E,l,l,_,_,E,e,_,_,M,M,x,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}, // 29
{_,_,l,l,l,l,l,l,l,l,E,E,E,_,_,E,E,_,_,M,M,_,x,x,_,_,A,A,_,_,a,a,a,a,a,a,a,a,a,_}, // 30
{_,l,l,_,_,_,_,_,_,l,_,E,_,_,E,E,_,_,M,M,_,_,_,x,x,_,_,A,A,A,a,a,_,_,_,_,_,_,a,_}, // 31
{_,l,_,_,l,l,l,_,_,l,_,E,E,E,E,_,_,M,M,_,_,_,_,_,x,x,_,_,A,A,A,_,_,a,a,a,a,a,a,_}, // 32
{_,l,_,l,l,_,l,l,_,l,_,_,_,_,_,_,M,M,_,_,M,_,M,_,_,x,x,_,_,A,A,_,_,a,_,_,_,_,X,_}, // 33
{_,l,_,l,_,_,_,l,l,l,l,l,l,_,_,m,M,_,_,M,M,M,M,M,_,_,x,x,_,_,A,A,_,a,_,A,A,_,X,_}, // 34
{_,L,_,l,l,_,l,l,_,_,_,l,_,_,m,m,M,M,M,M,_,M,_,M,M,M,M,x,x,_,_,A,_,a,_,_,A,_,X,_}, // 35
{_,L,_,_,l,l,l,_,_,m,_,_,_,m,m,_,M,M,_,M,M,M,M,M,_,M,M,_,x,x,_,_,_,a,a,a,A,_,X,_}, // 36
{_,L,L,_,_,_,_,_,L,m,m,_,m,m,_,_,M,M,M,M,_,M,_,M,M,M,M,_,_,x,x,_,_,_,_,_,_,_,X,_}, // 37
{_,L,L,L,L,L,L,L,L,_,m,m,m,_,_,_,M,_,_,M,M,M,M,M,_,_,M,_,_,_,x,x,x,x,X,X,X,X,X,_}, // 38
{_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}, // 39
};
RR_DEFINE_MAZE(PVP, 80) = {
//                     11  13  15  17  19  21  23  25  27  29  31  33  35  37  39
// 1 2 3 4 5 6 7 8 9 10  12  14  16  18  20  22  24  26  28  30  32  34  36  38
{_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}, // 0
{_,_,_,_,_,R,R,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}, // 1
{_,_,_,R,R,R,R,R,_,_,R,R,R,_,_,_,_,_,r,r,r,_,_,_,_,_,r,_,_,_,_,U,U,U,U,U,U,_,_,_}, // 2
{_,_,R,R,R,R,R,R,_,R,R,R,R,R,R,_,_,_,r,r,r,r,r,_,_,r,r,r,r,U,U,U,U,U,U,U,U,U,U,_}, // 3
{_,_,_,R,R,R,R,R,_,_,R,R,R,R,R,R,_,r,r,r,r,r,_,_,r,r,r,_,_,U,U,U,_,U,U,U,U,U,U,_}, // 4
{_,R,_,R,R,R,R,R,R,_,_,R,R,R,R,R,_,r,r,r,r,_,_,r,r,r,_,_,_,_,U,U,_,_,_,_,U,U,U,_}, // 5
{_,R,_,_,R,R,R,R,R,R,_,R,R,R,R,R,_,_,r,r,_,_,r,r,r,_,_,r,r,_,_,U,U,U,U,_,_,_,_,_}, // 6
{_,R,R,_,_,_,R,_,_,_,_,_,_,R,r,_,_,_,r,r,r,r,r,r,_,_,r,r,r,r,_,U,U,U,U,U,U,_,_,_}, // 7
{_,R,R,R,R,R,R,R,R,R,R,R,R,r,r,r,r,r,r,r,r,r,r,_,_,r,r,r,r,r,_,_,U,U,U,U,U,U,_,_}, // 8
{_,R,R,R,R,R,R,R,_,_,_,_,_,_,_,_,_,_,_,_,_,r,r,r,r,r,r,r,r,r,r,_,U,U,U,U,U,U,_,_}, // 9
{_,R,R,R,R,R,R,R,R,R,R,R,R,R,_,_,_,u,u,u,_,_,_,_,_,_,_,_,_,r,r,_,U,U,U,U,U,U,_,_}, // 10
{_,R,R,R,R,R,R,R,R,R,R,R,R,R,R,_,_,u,u,u,u,u,U,U,U,U,U,U,_,_,_,_,U,U,U,U,U,U,_,_}, // 11
{_,_,R,R,R,R,R,R,R,R,R,R,R,R,R,R,_,u,u,u,u,_,_,_,U,U,U,U,U,U,U,U,U,U,U,U,U,U,_,_}, // 12
{_,_,R,R,R,R,R,R,R,R,R,R,R,R,R,R,_,u,u,_,_,_,u,_,_,_,U,U,_,_,_,_,U,U,U,U,U,U,_,_}, // 13
{_,_,_,R,R,R,R,R,R,R,R,R,R,R,R,_,_,u,_,_,u,u,u,u,u,_,U,_,_,c,c,_,_,U,U,U,U,_,_,_}, // 14
{_,R,_,_,R,R,R,R,R,R,R,R,R,_,_,_,_,u,u,u,u,u,u,u,u,_,U,_,c,c,c,c,_,_,U,U,U,_,L,_}, // 15
{_,R,R,_,_,R,R,R,R,R,R,_,_,_,R,R,_,u,_,u,u,u,u,u,u,_,_,_,c,c,c,c,c,_,_,_,_,_,L,_}, // 16
{_,R,R,R,_,_,R,R,R,R,_,_,R,R,R,R,_,u,_,u,u,u,u,u,_,_,_,C,C,c,c,c,_,_,L,L,L,L,L,_}, // 17
{_,R,R,R,R,_,_,R,R,_,_,R,R,R,R,R,_,u,_,u,u,u,_,_,_,C,C,C,_,_,_,_,_,L,L,L,L,L,L,_}, // 18
{_,R,R,R,R,R,_,R,R,_,R,R,R,R,R,R,_,u,_,u,_,_,_,C,C,C,C,_,_,L,L,L,L,L,L,L,L,L,L,_}, // 19
{_,R,R,R,R,R,R,R,R,R,R,R,R,R,R,R,_,u,_,_,_,C,C,C,C,C,_,_,L,L,_,_,L,L,L,L,L,L,L,_}, // 20
{_,e,R,R,R,R,R,R,R,R,R,R,R,R,R,R,_,u,C,C,C,C,C,C,_,_,_,L,L,L,L,_,L,L,L,L,L,L,L,_}, // 21
{_,e,e,R,R,R,R,R,R,R,R,R,R,e,e,e,_,u,_,_,_,_,_,_,_,m,_,L,L,L,L,_,_,L,L,L,L,L,L,_}, // 22
{_,e,e,e,R,R,R,R,R,R,R,R,e,e,e,e,_,u,_,_,_,_,_,A,_,m,L,L,L,L,L,L,_,L,L,L,L,L,L,_}, // 23
{_,e,e,e,e,R,R,R,R,R,R,e,e,e,e,e,_,u,_,_,u,u,_,_,_,m,_,L,L,L,L,L,_,L,L,L,L,L,L,_}, // 24
{_,_,e,e,e,e,R,R,R,R,e,e,e,e,e,e,_,u,_,u,u,u,u,u,_,_,_,L,L,L,L,L,_,_,_,l,_,_,L,_}, // 25
{_,_,_,e,e,e,e,e,e,e,e,e,e,e,e,e,_,u,u,u,u,u,u,u,u,u,_,L,L,L,_,_,_,l,l,l,l,_,L,_}, // 26
{_,_,_,_,e,e,e,e,e,e,e,e,e,e,e,e,_,u,_,_,_,u,u,u,u,u,_,_,_,_,_,l,l,l,l,l,l,_,_,_}, // 27
{_,_,_,_,_,e,e,e,e,e,e,e,e,e,e,_,_,u,u,u,_,_,u,u,u,_,_,E,E,_,_,l,l,l,l,l,l,l,l,_}, // 28
{_,_,_,_,_,_,e,e,e,e,e,e,e,_,_,_,u,u,u,u,u,_,_,_,_,_,E,E,E,E,_,_,_,l,l,l,l,l,l,_}, // 29
{_,_,_,e,e,_,_,_,_,e,e,e,_,_,_,u,u,u,u,u,u,u,_,E,E,E,E,E,E,E,E,E,_,_,l,l,l,l,l,_}, // 30
{_,_,e,e,e,e,e,e,_,_,e,e,_,e,_,u,u,u,u,u,u,_,_,E,E,E,E,E,E,E,E,E,_,_,l,_,_,_,l,_}, // 31
{_,e,e,e,e,e,e,e,e,e,e,e,e,e,_,_,u,u,u,u,u,_,E,E,E,E,E,E,E,E,E,_,_,l,l,l,l,_,_,_}, // 32
{_,e,e,e,e,e,e,e,e,e,_,e,e,e,e,_,_,u,u,_,_,_,E,E,E,E,E,E,E,E,_,_,l,l,l,l,l,l,_,_}, // 33
{_,e,e,e,e,e,e,e,e,_,_,e,e,e,e,e,_,_,_,_,E,_,_,_,E,E,E,E,E,E,_,l,l,l,l,l,l,l,_,_}, // 34
{_,_,e,e,e,e,e,e,e,_,e,e,e,e,e,e,_,_,E,E,E,E,E,_,_,_,E,E,_,_,_,E,l,l,l,l,l,l,l,_}, // 35
{_,_,_,e,e,e,e,e,_,_,e,e,e,e,e,e,E,_,_,E,E,E,E,E,E,_,E,E,_,E,E,E,E,l,l,l,l,l,l,_}, // 36
{_,_,_,_,e,e,_,_,_,e,e,e,e,e,e,E,E,E,E,E,E,E,E,E,E,E,E,E,E,E,E,E,E,E,l,l,l,l,l,_}, // 37
{_,_,_,_,_,_,_,e,e,e,e,e,e,e,e,_,_,_,_,E,E,E,E,E,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}, // 38
{_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_}, // 39
};
// clang-format on
RR_DEFINE_MAZE(WORLD, 300);
RR_DEFINE_MAZE(BURROW, 4) = {{1, 1}, {0, 1}};

#define MAZE_ENTRY(MAZE, GRID_SIZE)                                            \
    (sizeof(RR_MAZE_##MAZE[0]) / sizeof(struct rr_maze_grid)), GRID_SIZE,      \
        &RR_MAZE_##MAZE[0][0]

struct rr_maze_declaration RR_MAZES[rr_biome_id_max] = {
    {MAZE_ENTRY(HELL_CREEK, 1024), 9, {
        {22, 24, 3, 3, 23, 25, 1},   // 0
        {34, 28, 3, 1, 35, 28, 20},  // 1
        {34, 25, 3, 2, 35, 26, 40},  // 2
        {18, 21, 3, 3, 19, 22, 60},  // 3
        {26, 18, 3, 3, 27, 19, 80},  // 4
        {9,  28, 4, 4, 11, 30, 80},  // 5
        {38, 13, 1, 3, 38, 14, 100}, // 6
        {1,  37, 2, 2, 1,  38, 100}, // 7
        {4,  24, 2, 2, 5,  25, 100}, // 8
    }},
    {MAZE_ENTRY(PVP, 512), 6, {
        {28, 15, 3, 3, 29, 16,  1},  // 0
        {17, 10, 3, 3, 18, 11, 20},  // 1
        {25,  2, 3, 3, 26,  3, 40},  // 2
        { 5,  8, 3, 3,  6,  9, 60},  // 3
        { 9, 30, 3, 3, 10, 31, 80},  // 4
        {31, 35, 3, 3, 32, 36, 100}, // 5
    }},
    {MAZE_ENTRY(WORLD, 1024), 1, {
        {67, 61, 18, 18, 75, 75, 1},
    }},
    {MAZE_ENTRY(HELL_CREEK, 1024), 0},
    {MAZE_ENTRY(BURROW, 512), 0},
};

struct rr_biome_server RR_BIOME_SERVERS[rr_biome_id_max] = {
    {"default",   1234,           "hc"}, // hell creek
    {"pvp",       1235,          "pvp"}, // pvp
    {"world",     1236,        "world"}, // mixed world
    {NULL,           0,           NULL}, // garden, doesn't have a server
    {NULL,           0,           NULL}, // beehive, lives inside other arenas
};

uint8_t RR_GLOBAL_BIOME = rr_biome_id_hell_creek;

#undef _
#undef c
#undef C
#undef u
#undef U
#undef r
#undef R
#undef e
#undef E
#undef l
#undef L
#undef m
#undef M
#undef x
#undef X
#undef a
#undef A
