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