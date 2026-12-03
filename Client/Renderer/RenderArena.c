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

#include <Client/Renderer/ComponentRender.h>

#include <math.h>

#include <Client/Assets/RenderFunctions.h>
#include <Client/Game.h>
#include <Client/InputData.h>
#include <Client/Renderer/Renderer.h>
#include <Client/Simulation.h>
#include <Shared/Crypto.h>
#include <Shared/StaticData.h>

static void render_plains_flower(struct rr_renderer *renderer, float x, float y,
                                 float size, uint32_t petal_color)
{
    struct rr_renderer_context_state state;
    rr_renderer_context_state_init(renderer, &state);
    rr_renderer_translate(renderer, x, y);
    rr_renderer_reset_color_filter(renderer);

    rr_renderer_set_stroke(renderer, 0xff477d2f);
    rr_renderer_set_line_width(renderer, 1.2f * size);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, 0, size);
    rr_renderer_line_to(renderer, 0, 6 * size);
    rr_renderer_stroke(renderer);

    rr_renderer_set_fill(renderer, 0xff55923a);
    rr_renderer_begin_path(renderer);
    rr_renderer_ellipse(renderer, -1.5f * size, 4 * size, 1.8f * size,
                        0.8f * size);
    rr_renderer_ellipse(renderer, 1.5f * size, 5 * size, 1.8f * size,
                        0.8f * size);
    rr_renderer_fill(renderer);

    static float const petal_x[] = {0, 1.8f, 1.1f, -1.1f, -1.8f};
    static float const petal_y[] = {-1.8f, -0.6f, 1.4f, 1.4f, -0.6f};
    rr_renderer_set_fill(renderer, petal_color);
    for (uint8_t i = 0; i < sizeof petal_x / sizeof petal_x[0]; ++i)
    {
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(renderer, petal_x[i] * size, petal_y[i] * size,
                        1.45f * size);
        rr_renderer_fill(renderer);
    }

    rr_renderer_set_fill(renderer, 0xffffd34e);
    rr_renderer_begin_path(renderer);
    rr_renderer_arc(renderer, 0, 0, 0.9f * size);
    rr_renderer_fill(renderer);
    rr_renderer_context_state_free(renderer, &state);
}

static void render_plains_flowers(struct rr_renderer *renderer, uint32_t seed)
{
    static uint32_t const petal_colors[] = {
        0xfffff1cf, 0xffffa6bd, 0xfff8f8e8, 0xffb6e2ff,
    };
    for (uint32_t i = 0; i < 3; ++i)
    {
        uint32_t flower_seed = rr_get_hash(seed + i * 0x9e3779b9);
        float x = (int32_t)(flower_seed % 181) - 90;
        float y = (int32_t)((flower_seed >> 8) % 181) - 90;
        float size = 0.8f + ((flower_seed >> 16) % 4) * 0.08f;
        uint32_t color =
            petal_colors[(flower_seed >> 24) % (sizeof petal_colors /
                                                 sizeof petal_colors[0])];
        render_plains_flower(renderer, x, y, size, color);
    }
}

static void render_christmas_tree(struct rr_renderer *renderer, float x,
                                  float y)
{
    struct rr_renderer_context_state state;
    rr_renderer_context_state_init(renderer, &state);
    rr_renderer_translate(renderer, x, y);
    rr_renderer_set_global_alpha(renderer, 1);

    rr_renderer_set_fill(renderer, 0x60404d55);
    rr_renderer_begin_path(renderer);
    rr_renderer_ellipse(renderer, 0, 3, 43, 13);
    rr_renderer_fill(renderer);

    rr_renderer_set_fill(renderer, 0xff75452e);
    rr_renderer_begin_path(renderer);
    rr_renderer_fill_rect(renderer, -7, -15, 14, 22);

    rr_renderer_set_fill(renderer, 0xff17663e);
    rr_renderer_set_stroke(renderer, 0xff124d32);
    rr_renderer_set_line_width(renderer, 2);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, 0, -112);
    rr_renderer_line_to(renderer, -45, -15);
    rr_renderer_line_to(renderer, 45, -15);
    rr_renderer_line_to(renderer, 0, -112);
    rr_renderer_fill(renderer);
    rr_renderer_stroke(renderer);

    rr_renderer_set_fill(renderer, 0xff20834b);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, 0, -137);
    rr_renderer_line_to(renderer, -34, -48);
    rr_renderer_line_to(renderer, 34, -48);
    rr_renderer_line_to(renderer, 0, -137);
    rr_renderer_fill(renderer);
    rr_renderer_stroke(renderer);

    rr_renderer_set_fill(renderer, 0xff2d9957);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, 0, -158);
    rr_renderer_line_to(renderer, -23, -83);
    rr_renderer_line_to(renderer, 23, -83);
    rr_renderer_line_to(renderer, 0, -158);
    rr_renderer_fill(renderer);
    rr_renderer_stroke(renderer);

    rr_renderer_set_stroke(renderer, 0xffffd66b);
    rr_renderer_set_line_width(renderer, 2.5f);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, -28, -55);
    rr_renderer_quadratic_curve_to(renderer, 0, -42, 28, -55);
    rr_renderer_move_to(renderer, -21, -86);
    rr_renderer_quadratic_curve_to(renderer, 0, -75, 21, -86);
    rr_renderer_stroke(renderer);

    static float const ornament_x[] = {-24, -10, 9, 25, -17, 15, 0};
    static float const ornament_y[] = {-51, -69, -57, -42, -93, -96, -119};
    static uint32_t const ornament_colors[] = {
        0xffe64a4a, 0xff55c7e8, 0xffffd34e, 0xffe64a4a,
        0xffffd34e, 0xffed5c96, 0xff55c7e8,
    };
    for (uint8_t i = 0; i < sizeof ornament_x / sizeof ornament_x[0]; ++i)
    {
        rr_renderer_set_fill(renderer, ornament_colors[i]);
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(renderer, ornament_x[i], ornament_y[i], 4);
        rr_renderer_fill(renderer);
    }

    rr_renderer_set_fill(renderer, 0xffffd34e);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, 0, -169);
    rr_renderer_line_to(renderer, 3, -161);
    rr_renderer_line_to(renderer, 11, -160);
    rr_renderer_line_to(renderer, 5, -155);
    rr_renderer_line_to(renderer, 7, -147);
    rr_renderer_line_to(renderer, 0, -151);
    rr_renderer_line_to(renderer, -7, -147);
    rr_renderer_line_to(renderer, -5, -155);
    rr_renderer_line_to(renderer, -11, -160);
    rr_renderer_line_to(renderer, -3, -161);
    rr_renderer_line_to(renderer, 0, -169);
    rr_renderer_fill(renderer);

    rr_renderer_set_fill(renderer, 0xfff5f8f2);
    rr_renderer_begin_path(renderer);
    rr_renderer_ellipse(renderer, -20, -32, 13, 3);
    rr_renderer_ellipse(renderer, 17, -63, 10, 2.5f);
    rr_renderer_ellipse(renderer, -11, -103, 8, 2);
    rr_renderer_fill(renderer);
    rr_renderer_context_state_free(renderer, &state);
}

static void render_winter_snowfall(struct rr_renderer *renderer,
                                   struct rr_component_player_info *player_info,
                                   struct rr_game *game)
{
    static float time;
    time = fmodf(time + game->lerp_delta, 10000);

    float view_width =
        renderer->width / (player_info->lerp_camera_fov * renderer->scale);
    float view_height =
        renderer->height / (player_info->lerp_camera_fov * renderer->scale);
    float left = player_info->lerp_camera_x - view_width / 2;
    float top = player_info->lerp_camera_y - view_height / 2;

    rr_renderer_set_global_alpha(renderer, 0.9f);
    rr_renderer_reset_color_filter(renderer);
    for (uint8_t i = 0; i < 32; ++i)
    {
        uint32_t seed = rr_get_hash((uint32_t)i * 0x9e3779b9u + 23);
        float x = left + (seed & 0xffff) * (view_width / 65535.0f);
        float base_y = ((seed >> 16) & 0xffff) * (view_height / 65535.0f);
        float speed = 42 + (i % 5) * 9;
        float y = top + fmodf(base_y + time * speed, view_height);
        float radius = 1.7f + (seed % 4) * 0.65f;

        rr_renderer_set_fill(renderer, i % 4 == 0 ? 0xd8eaffff : 0xbfffffff);
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(renderer, x, y, radius);
        rr_renderer_fill(renderer);
    }
}

void render_background(struct rr_component_player_info *player_info,
                       struct rr_game *this)
{
    if (player_info->arena == 0)
        return;
    struct rr_renderer *renderer = this->renderer;
    double extra = 100;
    double scale = player_info->lerp_camera_fov * renderer->scale;
    double leftX =
        player_info->lerp_camera_x - renderer->width / (2 * scale) - extra;
    double rightX =
        player_info->lerp_camera_x + renderer->width / (2 * scale) + extra;
    double topY =
        player_info->lerp_camera_y - renderer->height / (2 * scale) - extra;
    double bottomY =
        player_info->lerp_camera_y + renderer->height / (2 * scale) + extra;

    struct rr_component_arena *arena =
        rr_simulation_get_arena(this->simulation, player_info->arena);
#define GRID_SIZE (512.0f)
    double newLeftX = floorf(leftX / GRID_SIZE) * GRID_SIZE;
    double newTopY = floorf(topY / GRID_SIZE) * GRID_SIZE;
    // rr_renderer_scale(renderer, scale);
    for (; newLeftX < rightX; newLeftX += GRID_SIZE)
    {
        for (double currY = newTopY; currY < bottomY; currY += GRID_SIZE)
        {
            uint32_t tile_seed = rr_get_hash(
                (uint32_t)(((newLeftX + 8192) / GRID_SIZE + 1) *
                           ((currY + 8192) / GRID_SIZE + 2)));
            uint32_t tile_index = tile_seed % 3;
            struct rr_renderer_context_state state;
            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_translate(renderer, newLeftX + GRID_SIZE / 2,
                                  currY + GRID_SIZE / 2);
            rr_renderer_scale(renderer, (GRID_SIZE + 2) / 256);
            if (arena->biome == rr_biome_id_world)
            {
                int32_t x = (newLeftX + GRID_SIZE / 2) /
                            RR_MAZES[rr_biome_id_world].grid_size;
                int32_t y = (currY + GRID_SIZE / 2) /
                            RR_MAZES[rr_biome_id_world].grid_size;
                uint8_t region = rr_world_region_water;
                if (x >= 0 && y >= 0 &&
                    x < RR_MAZES[rr_biome_id_world].maze_dim &&
                    y < RR_MAZES[rr_biome_id_world].maze_dim)
                    region = RR_MAZE_WORLD[y][x].region;
                static uint32_t const region_colors[rr_world_region_bridge + 1] = {
                    0xff466a8a, 0xff7fbd4b, 0xffc7e9ff, 0xff31513b,
                    0xffe6c45f, 0xff26823c, 0xff527b5a, 0xffa83232,
                    0xffd8543a, 0xff3ec9d3, 0xff7b74e8, 0xff49306d,
                    0xfff0d978, 0xffd14cff, 0xff9a8060,
                };
                if (region > rr_world_region_bridge)
                    region = rr_world_region_water;
                rr_renderer_reset_color_filter(renderer);
                rr_renderer_draw_tile_hell_creek(renderer, tile_index);
                rr_renderer_set_fill(
                    renderer, (region_colors[region] & 0x00ffffff) |
                                  0xc0000000);
                rr_renderer_begin_path(renderer);
                rr_renderer_fill_rect(renderer, -128, -128, 256, 256);
                if (region == rr_world_region_hub)
                    render_plains_flowers(renderer, tile_seed);
                rr_renderer_set_fill(renderer, 0x28eaf5ff);
                rr_renderer_begin_path(renderer);
                rr_renderer_fill_rect(renderer, -128, -128, 256, 256);
            }
            else if (this->selected_biome == rr_biome_id_hell_creek ||
                     this->selected_biome == rr_biome_id_pvp)
                rr_renderer_draw_tile_hell_creek(renderer, tile_index);
            else
                rr_renderer_draw_tile_garden(renderer, tile_index);
            rr_renderer_context_state_free(renderer, &state);
        }
    }

#undef GRID_SIZE
    float grid_size = RR_MAZES[arena->biome].grid_size;
    uint32_t maze_dim = RR_MAZES[arena->biome].maze_dim;
    struct rr_maze_grid *grid = RR_MAZES[arena->biome].maze;
    rr_renderer_set_fill(renderer, 0xff000000);
    rr_renderer_set_global_alpha(renderer, 0.5f);
    int32_t nx = floorf(leftX / grid_size);
    int32_t ny = floorf(topY / grid_size);
    for (; nx < rightX / grid_size; ++nx)
        for (int32_t currY = ny; currY < bottomY / grid_size; ++currY)
        {
            rr_renderer_set_fill(renderer, 0xff000000);
            uint8_t tile =
                (nx < 0 || currY < 0 || nx >= maze_dim || currY >= maze_dim)
                    ? 0
                    : grid[currY * maze_dim + nx].value;
            if (tile != 1)
            {
                rr_renderer_begin_path(renderer);
                if (tile == 0)
                    rr_renderer_fill_rect(renderer, nx * grid_size,
                                          currY * grid_size, grid_size,
                                          grid_size);
                else
                {
                    uint8_t left = (tile >> 1) & 1;
                    uint8_t top = tile & 1;
                    uint8_t inverse = 1 - ((tile >> 3) & 1);
                    rr_renderer_move_to(renderer,
                                        (nx + inverse ^ left) * grid_size,
                                        (currY + inverse ^ top) * grid_size);
                    float start_angle = 0;
                    if (top == 0 && left == 1)
                        start_angle = M_PI / 2;
                    else if (top == 1 && left == 1)
                        start_angle = M_PI;
                    else if (top == 1 && left == 0)
                        start_angle = M_PI * 3 / 2;
                    rr_renderer_partial_arc(renderer, (nx + left) * grid_size,
                                            (currY + top) * grid_size,
                                            grid_size, start_angle,
                                            start_angle + M_PI / 2, 0);
                    rr_renderer_fill(renderer);
                }
            }

            if (this->cache.show_coordinates && nx % 2 && currY % 2)
            {
                char pos[10];
                sprintf(pos, "%d %d", (nx - 1) / 2, (currY - 1) / 2);
                rr_renderer_set_text_size(renderer, 64);
                rr_renderer_set_text_align(renderer, 1);
                rr_renderer_set_text_baseline(renderer, 1);
                rr_renderer_fill_text(renderer, pos, nx * grid_size, currY * grid_size);
            }
        }

    if (arena->biome == rr_biome_id_world)
    {
        float world_grid_size = RR_MAZES[rr_biome_id_world].grid_size;
        render_christmas_tree(
            renderer,
            (2 * RR_WORLD_RESPAWN_ZONE_X + 1.65f) * world_grid_size,
            (2 * RR_WORLD_RESPAWN_ZONE_Y + 0.35f) * world_grid_size);
        render_winter_snowfall(renderer, player_info, this);
    }
}

void rr_component_arena_render(EntityIdx entity, struct rr_game *this,
                               struct rr_simulation *simulation)
{
    struct rr_renderer_context_state state2;
    struct rr_component_player_info *player_info = this->player_info;

    struct rr_component_arena *arena =
        rr_simulation_get_arena(this->simulation, player_info->arena);
    rr_renderer_context_state_init(this->renderer, &state2);
    render_background(player_info, this);

    rr_renderer_context_state_free(this->renderer, &state2);
}