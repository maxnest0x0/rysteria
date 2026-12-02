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

#include <Client/Ui/Ui.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include <Client/Assets/RenderFunctions.h>
#include <Client/Game.h>
#include <Client/InputData.h>
#include <Client/Renderer/Renderer.h>
#include <Client/Simulation.h>
#include <Client/Ui/Engine.h>
#include <Shared/StaticData.h>

struct rr_renderer minimap;

static uint8_t previous_biome = 255;
static uint8_t previous_rarity_mode = 255;
static uint8_t minimap_rarity_mode;
static uint32_t const world_region_colors[rr_world_region_bridge + 1] = {
    0xff466a8a, 0xffb69b71, 0xffc7e9ff, 0xff31513b, 0xffe6c45f,
    0xff26823c, 0xff527b5a, 0xffa83232, 0xff9a8060,
};

static void minimap_set_tile_fill(struct rr_renderer *renderer, uint8_t biome,
                                  float difficulty, uint8_t region,
                                  uint8_t rarity_mode)
{
    if (biome == rr_biome_id_world)
    {
        if (region > rr_world_region_bridge)
            region = rr_world_region_water;
        rr_renderer_set_fill(renderer, world_region_colors[region]);
    }
    else
    {
        uint8_t scaled_difficulty = difficulty / 4;
        if (!rarity_mode && scaled_difficulty % 2 == 0)
            renderer->state.filter.amount =
                (scaled_difficulty >= 4 && scaled_difficulty <= 8) ||
                        scaled_difficulty == 12
                    ? 0.3
                    : 0.5;
        uint8_t rarity = rarity_mode
                             ? (uint8_t)((fmaxf(difficulty, 1) + 7) / 8) - 1
                             : (uint8_t)(difficulty / 8);
        if (rarity >= rr_rarity_id_max)
            rarity = rr_rarity_id_max - 1;
        rr_renderer_set_fill(renderer, RR_RARITY_COLORS[rarity]);
    }
}

#define DRAW_MINIMAP(renderer, grid)                                           \
    if (arena->biome != previous_biome ||                                      \
        minimap_rarity_mode != previous_rarity_mode)                           \
    {                                                                          \
        previous_biome = arena->biome;                                         \
        previous_rarity_mode = minimap_rarity_mode;                           \
        float s = floorf(640.0f / maze_dim);                                   \
        if (s < 1)                                                             \
            s = 1;                                                             \
        rr_renderer_set_dimensions(renderer, s *maze_dim, s *maze_dim);        \
        (renderer)->state.filter.color = 0xffffffff;                           \
        for (int32_t x = 0; x < maze_dim; ++x)                                 \
            for (int32_t y = 0; y < maze_dim; ++y)                             \
            {                                                                  \
                uint8_t at = grid[y * maze_dim + x].value;                     \
                float difficulty = grid[y * maze_dim + x].difficulty;         \
                uint8_t region = grid[y * maze_dim + x].region;                \
                if (at == 1)                                                   \
                {                                                              \
                    minimap_set_tile_fill(renderer, arena->biome, difficulty,  \
                                          region, minimap_rarity_mode);        \
                    rr_renderer_begin_path(renderer);                          \
                    rr_renderer_fill_rect(renderer, x *s, y *s, s, s);         \
                    if (arena->biome == rr_biome_id_world &&                  \
                        minimap_rarity_mode)                                   \
                    {                                                          \
                        uint8_t rarity = (uint8_t)(                            \
                            (fmaxf(difficulty, 1) + 7) / 8) - 1;               \
                        if (rarity >= rr_rarity_id_max)                        \
                            rarity = rr_rarity_id_max - 1;                     \
                        rr_renderer_set_fill(renderer,                         \
                                              RR_RARITY_COLORS[rarity]);       \
                        rr_renderer_begin_path(renderer);                      \
                        rr_renderer_arc(renderer, (x + 0.5f) * s,              \
                                        (y + 0.5f) * s, s * 0.28f);           \
                        rr_renderer_fill(renderer);                            \
                    }                                                          \
                }                                                              \
                else if (at != 0)                                              \
                {                                                              \
                    for (int8_t i = -1; i <= 1; ++i)                           \
                        for (int8_t j = -1; j <= 1; ++j)                       \
                    {                                                          \
                        if (x + i < 0 || x + i >= maze_dim ||                  \
                            y + j < 0 || y + j >= maze_dim)                    \
                            continue;                                          \
                        float potential =                                      \
                            grid[(y + j) * maze_dim + (x + i)].difficulty;     \
                        if (potential > difficulty)                            \
                            difficulty = potential;                            \
                    }                                                          \
                    uint8_t left = (at >> 1) & 1;                              \
                    uint8_t top = at & 1;                                      \
                    uint8_t inverse = (at >> 3) & 1;                           \
                    minimap_set_tile_fill(renderer, arena->biome, difficulty,  \
                                          region, minimap_rarity_mode);        \
                    rr_renderer_begin_path(renderer);                          \
                    rr_renderer_move_to(renderer, (x + inverse ^ left) * s,    \
                                        (y + inverse ^ top) * s);              \
                    float start_angle = 0;                                     \
                    if (top == 0 && left == 1)                                 \
                        start_angle = M_PI / 2;                                \
                    else if (top == 1 && left == 1)                            \
                        start_angle = M_PI;                                    \
                    else if (top == 1 && left == 0)                            \
                        start_angle = M_PI * 3 / 2;                            \
                    rr_renderer_partial_arc(renderer, (x + left) * s,          \
                                            (y + top) * s, s, start_angle,     \
                                            start_angle + M_PI / 2, 0);        \
                    rr_renderer_fill(renderer);                                \
                }                                                              \
                (renderer)->state.filter.amount = 0;                           \
            }                                                                  \
    }

static void minimap_on_render(struct rr_ui_element *this, struct rr_game *game)
{
    if (!game->simulation_ready)
        return;
    struct rr_renderer *renderer = game->renderer;
    struct rr_component_arena *arena =
        rr_simulation_get_arena(game->simulation, game->player_info->arena);
    float grid_size = RR_MAZES[arena->biome].grid_size;
    uint32_t maze_dim = RR_MAZES[arena->biome].maze_dim;
    struct rr_maze_grid *grid = RR_MAZES[arena->biome].maze;
    minimap_rarity_mode = game->menu_open == rr_game_menu_world_map;
    DRAW_MINIMAP(&minimap, grid);
    rr_renderer_scale(renderer, renderer->scale);
    rr_renderer_scale(renderer, this->abs_width / minimap.width);
    rr_renderer_draw_image(renderer, &minimap);
    rr_renderer_scale(renderer, minimap.width / this->abs_width);
    rr_renderer_set_line_width(renderer, 2);
    if (arena->biome == rr_biome_id_pvp)
    {
        rr_renderer_set_fill(renderer, 0xffff0000);
        renderer->state.filter.amount = 0.2;
        rr_renderer_set_stroke(renderer, 0xffff0000);
        renderer->state.filter.amount = 0;
        for (uint32_t i = 0; i < RR_MAX_CLIENT_COUNT; ++i)
        {
            if (game->arena_player_infos[i] == RR_NULL_ENTITY)
                continue;
            struct rr_component_player_info *player_info =
                rr_simulation_get_player_info(game->simulation,
                                              game->arena_player_infos[i]);
            if (player_info->arena != game->player_info->arena)
                continue;
            if (player_info->flower_id == RR_NULL_ENTITY)
                continue;
            struct rr_component_physical *physical =
                rr_simulation_get_physical(game->simulation,
                                           player_info->flower_id);
            rr_renderer_begin_path(renderer);
            rr_renderer_arc(
                renderer,
                this->abs_width *
                    (physical->lerp_x / (grid_size * maze_dim) - 0.5),
                this->abs_height *
                    (physical->lerp_y / (grid_size * maze_dim) - 0.5),
                4);
            rr_renderer_fill(renderer);
            rr_renderer_stroke(renderer);
        }
    }
    rr_renderer_set_fill(renderer, 0xffff00ff);
    renderer->state.filter.amount = 0.2;
    rr_renderer_set_stroke(renderer, 0xffff00ff);
    renderer->state.filter.amount = 0;
    for (uint32_t i = RR_SQUAD_MEMBER_COUNT; i > 0; --i)
    {
        if (game->player_infos[i - 1] == RR_NULL_ENTITY)
            continue;
        struct rr_component_player_info *player_info =
            rr_simulation_get_player_info(game->simulation,
                                          game->player_infos[i - 1]);
        if (player_info->arena != game->player_info->arena)
            continue;
        if (player_info->flower_id == RR_NULL_ENTITY)
            continue;
        struct rr_component_physical *physical =
            rr_simulation_get_physical(game->simulation,
                                       player_info->flower_id);
        if (i == 1)
        {
            rr_renderer_set_fill(renderer, 0xff0080ff);
            renderer->state.filter.amount = 0.2;
            rr_renderer_set_stroke(renderer, 0xff0080ff);
            renderer->state.filter.amount = 0;
        }
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(
            renderer,
            this->abs_width *
                (physical->lerp_x / (grid_size * maze_dim) - 0.5),
            this->abs_height *
                (physical->lerp_y / (grid_size * maze_dim) - 0.5),
            4);
        rr_renderer_fill(renderer);
        rr_renderer_stroke(renderer);
    }
}

static void minimap_redraw(void *captures)
{
    previous_biome = 255;
    previous_rarity_mode = 255;
}

struct rr_ui_element *rr_ui_minimap_init(struct rr_game *game)
{
    struct rr_ui_element *this = rr_ui_element_init();

    this->abs_width = this->width = this->abs_height = this->height = 250;
    this->on_render = minimap_on_render;
    rr_renderer_init(&minimap);
    minimap.on_context_restore = minimap_redraw;
    return rr_ui_set_justify(this, 1, -1);
}

static void world_map_button_on_event(struct rr_ui_element *this,
                                      struct rr_game *game)
{
    if (game->input_data->mouse_buttons_up_this_tick & 1)
        game->menu_open = rr_game_menu_world_map;
    game->cursor = rr_game_cursor_pointer;
}

struct rr_ui_element *rr_ui_world_map_button_init()
{
    struct rr_ui_element *this = rr_ui_labeled_button_init("MAP", 36, NULL);
    this->on_event = world_map_button_on_event;
    rr_ui_set_background(this, 0xff31513b);
    return this;
}

static uint8_t world_map_should_show(struct rr_ui_element *this,
                                     struct rr_game *game)
{
    return game->simulation_ready &&
           game->menu_open == rr_game_menu_world_map;
}

static void world_map_update_size(struct rr_ui_element *this,
                                  struct rr_game *game)
{
    struct rr_renderer *renderer = game->renderer;
    float scale = renderer->scale > 0 ? renderer->scale : 1;
    this->abs_width = this->width =
        fmaxf(0, fminf(780, renderer->width / scale - 20));
    this->abs_height = this->height =
        fmaxf(0, fminf(800, renderer->height / scale - 20));
}

static void world_map_poll_events(struct rr_ui_element *this,
                                  struct rr_game *game)
{
    if (!world_map_should_show(this, game))
        return;
    world_map_update_size(this, game);
    game->focused = this;
    if (game->input_data->mouse_buttons_down_this_tick & 1)
        game->pressed = this;
}

static void world_map_on_event(struct rr_ui_element *this,
                               struct rr_game *game)
{
    if (!world_map_should_show(this, game))
        return;
    float scale = game->renderer->scale > 0 ? game->renderer->scale : 1;
    float mouse_x = (game->input_data->mouse_x - this->abs_x) / scale;
    float mouse_y = (game->input_data->mouse_y - this->abs_y) / scale;
    float panel_width = this->abs_width;
    float panel_height = this->abs_height;
    float close_x = panel_width / 2 - 30;
    float close_y = -panel_height / 2 + 30;
    if (fabsf(mouse_x - close_x) < 20 && fabsf(mouse_y - close_y) < 20)
        game->cursor = rr_game_cursor_pointer;
    if (game->input_data->mouse_buttons_up_this_tick & 1 &&
        (fabsf(mouse_x) > panel_width / 2 ||
         fabsf(mouse_y) > panel_height / 2 ||
         (fabsf(mouse_x - close_x) < 20 &&
          fabsf(mouse_y - close_y) < 20)))
        game->menu_open = 0;
}

static void world_map_draw_region_labels(struct rr_renderer *renderer,
                                         struct rr_maze_grid *grid,
                                         uint32_t maze_dim, float texture_size)
{
    static char const *labels[rr_world_region_bridge + 1] = {
        NULL, "Hub", "Snow", "Taiga", "Desert", "Jungle", "Swamp",
        "Nether", NULL,
    };
    float x_sum[rr_world_region_bridge + 1] = {0};
    float y_sum[rr_world_region_bridge + 1] = {0};
    uint32_t counts[rr_world_region_bridge + 1] = {0};
    for (uint32_t y = 0; y < maze_dim; ++y)
        for (uint32_t x = 0; x < maze_dim; ++x)
        {
            uint8_t region = grid[y * maze_dim + x].region;
            if (grid[y * maze_dim + x].value == 1 &&
                region <= rr_world_region_bridge && labels[region] != NULL)
            {
                x_sum[region] += x + 0.5f;
                y_sum[region] += y + 0.5f;
                ++counts[region];
            }
        }

    rr_renderer_set_text_size(renderer, 17);
    rr_renderer_set_text_align(renderer, 1);
    rr_renderer_set_text_baseline(renderer, 1);
    rr_renderer_set_line_width(renderer, 2);
    for (uint8_t region = 0; region <= rr_world_region_bridge; ++region)
    {
        if (counts[region] == 0)
            continue;
        float x =
            (x_sum[region] / counts[region]) * texture_size / maze_dim -
            texture_size / 2;
        float y =
            (y_sum[region] / counts[region]) * texture_size / maze_dim -
            texture_size / 2;
        rr_renderer_set_fill(renderer, 0xfff4f4f4);
        rr_renderer_set_stroke(renderer, 0xff20252c);
        rr_renderer_stroke_text(renderer, labels[region], x, y);
        rr_renderer_fill_text(renderer, labels[region], x, y);
    }
}

static void world_map_on_render(struct rr_ui_element *this,
                                struct rr_game *game)
{
    if (!world_map_should_show(this, game))
        return;
    world_map_update_size(this, game);
    struct rr_renderer *renderer = game->renderer;
    struct rr_component_arena *arena =
        rr_simulation_get_arena(game->simulation, game->player_info->arena);
    uint32_t maze_dim = RR_MAZES[arena->biome].maze_dim;
    struct rr_maze_grid *grid = RR_MAZES[arena->biome].maze;
    uint8_t rarity_mask = 0;
    for (uint32_t i = 0; i < maze_dim * maze_dim; ++i)
        if (grid[i].value == 1)
        {
            float difficulty = fmaxf(grid[i].difficulty, 1);
            uint8_t rarity = (uint8_t)((difficulty + 7) / 8) - 1;
            if (rarity >= rr_rarity_id_max)
                rarity = rr_rarity_id_max - 1;
            rarity_mask |= 1u << rarity;
        }
    uint8_t rarity_count = 0;
    for (uint8_t i = 0; i < rr_rarity_id_max; ++i)
        rarity_count += (rarity_mask >> i) & 1;
    uint8_t columns = this->abs_width >= 600 ? 4 : 2;
    uint8_t rows = (rarity_count + columns - 1) / columns;
    if (rows == 0)
        rows = 1;
    float panel_width = this->abs_width;
    float panel_height = this->abs_height;
    float legend_column_width = (panel_width - 40) / columns;
    float map_size = fminf(panel_width - 48,
                           panel_height - 136 - (rows - 1) * 26);
    map_size = fmaxf(0, fminf(640, map_size));
    float map_top = -panel_height / 2 + 82;
    float map_center_y = map_top + map_size / 2;
    float legend_y = panel_height / 2 - 34 - (rows - 1) * 26;
    float scale = renderer->scale > 0 ? renderer->scale : 1;
    struct rr_renderer_context_state state;
    rr_renderer_context_state_init(renderer, &state);
    rr_renderer_scale(renderer, scale);

    rr_renderer_set_fill(renderer, 0x99000000);
    rr_renderer_begin_path(renderer);
    rr_renderer_fill_rect(renderer, -renderer->width / scale / 2,
                          -renderer->height / scale / 2,
                          renderer->width / scale, renderer->height / scale);
    rr_renderer_set_fill(renderer, 0xff18212b);
    rr_renderer_set_stroke(renderer, 0xff526373);
    rr_renderer_set_line_width(renderer, 3);
    rr_renderer_begin_path(renderer);
    rr_renderer_round_rect(renderer, -panel_width / 2, -panel_height / 2,
                           panel_width, panel_height, 18);
    rr_renderer_fill(renderer);
    rr_renderer_stroke(renderer);

    rr_renderer_set_text_align(renderer, 1);
    rr_renderer_set_text_baseline(renderer, 1);
    rr_renderer_set_fill(renderer, 0xffffffff);
    rr_renderer_set_text_size(renderer, 26);
    rr_renderer_fill_text(renderer, "WORLD MAP", 0, -panel_height / 2 + 34);
    rr_renderer_set_fill(renderer, 0xffc5d0dc);
    rr_renderer_set_text_size(renderer, 14);
    rr_renderer_fill_text(
        renderer,
        arena->biome == rr_biome_id_world
            ? "Biome colors; dots show the highest possible petal rarity"
            : "Colors show the highest possible petal rarity in each area",
        0, -panel_height / 2 + 59);

    if (minimap.width > 0 && minimap.height > 0 && map_size > 0)
    {
        struct rr_renderer_context_state map_state;
        rr_renderer_context_state_init(renderer, &map_state);
        rr_renderer_translate(renderer, 0, map_center_y);
        rr_renderer_scale(renderer, map_size / minimap.width);
        rr_renderer_draw_image(renderer, &minimap);
        if (arena->biome == rr_biome_id_world)
            world_map_draw_region_labels(renderer, grid, maze_dim,
                                         minimap.width);
        rr_renderer_context_state_free(renderer, &map_state);
    }

    rr_renderer_set_text_align(renderer, 0);
    rr_renderer_set_text_baseline(renderer, 1);
    rr_renderer_set_text_size(renderer, 14);
    uint8_t rarity_index = 0;
    for (uint8_t rarity = 0; rarity < rr_rarity_id_max; ++rarity)
    {
        if (!(rarity_mask & (1u << rarity)))
            continue;
        uint8_t column = rarity_index % columns;
        uint8_t row = rarity_index / columns;
        float x = -panel_width / 2 + 24 + column * legend_column_width;
        float y = legend_y + row * 26;
        rr_renderer_set_fill(renderer, RR_RARITY_COLORS[rarity]);
        rr_renderer_begin_path(renderer);
        rr_renderer_round_rect(renderer, x, y - 7, 14, 14, 4);
        rr_renderer_fill(renderer);
        rr_renderer_set_fill(renderer, 0xffe6edf4);
        rr_renderer_fill_text(renderer, RR_RARITY_NAMES[rarity], x + 21, y);
        ++rarity_index;
    }

    float close_x = panel_width / 2 - 30;
    float close_y = -panel_height / 2 + 30;
    rr_renderer_set_fill(renderer, 0xff344453);
    rr_renderer_begin_path(renderer);
    rr_renderer_round_rect(renderer, close_x - 17, close_y - 17, 34, 34, 8);
    rr_renderer_fill(renderer);
    rr_renderer_set_text_align(renderer, 1);
    rr_renderer_set_text_size(renderer, 22);
    rr_renderer_set_fill(renderer, 0xffffffff);
    rr_renderer_fill_text(renderer, "X", close_x, close_y);
    rr_renderer_context_state_free(renderer, &state);
}

struct rr_ui_element *rr_ui_world_map_init()
{
    struct rr_ui_element *this = rr_ui_element_init();
    this->on_render = world_map_on_render;
    this->on_event = world_map_on_event;
    this->poll_events = world_map_poll_events;
    this->should_show = world_map_should_show;
    rr_ui_set_justify(this, 0, 0);
    return this;
}
