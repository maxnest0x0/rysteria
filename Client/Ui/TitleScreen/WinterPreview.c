// Copyright (C) 2024-2025 Maxim Nesterov

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.

// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include <Client/Ui/Ui.h>

#include <math.h>

#include <Client/Game.h>
#include <Client/Renderer/Renderer.h>
#include <Shared/Crypto.h>

static void render_preview_tree(struct rr_renderer *renderer, float x,
                                float base_y, float size)
{
    struct rr_renderer_context_state state;
    rr_renderer_context_state_init(renderer, &state);
    rr_renderer_translate(renderer, x, base_y);
    rr_renderer_scale(renderer, size);

    rr_renderer_set_fill(renderer, 0x80557b91);
    rr_renderer_begin_path(renderer);
    rr_renderer_ellipse(renderer, 0, 3, 53, 12);
    rr_renderer_fill(renderer);

    rr_renderer_set_fill(renderer, 0xff765039);
    rr_renderer_begin_path(renderer);
    rr_renderer_fill_rect(renderer, -7, -8, 14, 24);

    rr_renderer_set_fill(renderer, 0xff13533c);
    rr_renderer_set_stroke(renderer, 0xff0c3e32);
    rr_renderer_set_line_width(renderer, 2);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, 0, -162);
    rr_renderer_line_to(renderer, -25, -94);
    rr_renderer_line_to(renderer, 25, -94);
    rr_renderer_line_to(renderer, 0, -162);
    rr_renderer_fill(renderer);
    rr_renderer_stroke(renderer);

    rr_renderer_set_fill(renderer, 0xff187148);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, 0, -133);
    rr_renderer_line_to(renderer, -38, -48);
    rr_renderer_line_to(renderer, 38, -48);
    rr_renderer_line_to(renderer, 0, -133);
    rr_renderer_fill(renderer);
    rr_renderer_stroke(renderer);

    rr_renderer_set_fill(renderer, 0xff208354);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, 0, -96);
    rr_renderer_line_to(renderer, -51, -8);
    rr_renderer_line_to(renderer, 51, -8);
    rr_renderer_line_to(renderer, 0, -96);
    rr_renderer_fill(renderer);
    rr_renderer_stroke(renderer);

    rr_renderer_set_fill(renderer, 0xffedf7f8);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, -39, -25);
    rr_renderer_quadratic_curve_to(renderer, 0, -18, 40, -26);
    rr_renderer_line_to(renderer, 34, -16);
    rr_renderer_quadratic_curve_to(renderer, 0, -10, -33, -16);
    rr_renderer_line_to(renderer, -39, -25);
    rr_renderer_fill(renderer);

    static float const ornament_x[] = {-23, 16, -12, 27, 0, -32, 8};
    static float const ornament_y[] = {-38, -55, -78, -88, -108, -15, -20};
    static uint32_t const ornament_colors[] = {
        0xffff555b, 0xffffd66b, 0xff5ed4ed, 0xfffff0cc,
        0xffe66fbd, 0xffffd66b, 0xffff555b,
    };
    for (uint8_t i = 0; i < sizeof ornament_x / sizeof ornament_x[0]; ++i)
    {
        rr_renderer_set_fill(renderer, ornament_colors[i]);
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(renderer, ornament_x[i], ornament_y[i], 4);
        rr_renderer_fill(renderer);
    }

    rr_renderer_set_fill(renderer, 0xffffd66b);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, 0, -177);
    rr_renderer_line_to(renderer, 4, -167);
    rr_renderer_line_to(renderer, 14, -166);
    rr_renderer_line_to(renderer, 6, -159);
    rr_renderer_line_to(renderer, 9, -149);
    rr_renderer_line_to(renderer, 0, -155);
    rr_renderer_line_to(renderer, -9, -149);
    rr_renderer_line_to(renderer, -6, -159);
    rr_renderer_line_to(renderer, -14, -166);
    rr_renderer_line_to(renderer, -4, -167);
    rr_renderer_line_to(renderer, 0, -177);
    rr_renderer_fill(renderer);
    rr_renderer_context_state_free(renderer, &state);
}

static uint8_t winter_preview_should_show(struct rr_ui_element *this,
                                          struct rr_game *game)
{
    return !game->simulation_ready;
}

static void winter_preview_animate(struct rr_ui_element *this,
                                   struct rr_game *game)
{
    this->abs_width = this->width =
        game->renderer->width / game->renderer->scale;
    this->abs_height = this->height =
        game->renderer->height / game->renderer->scale;
}

static void winter_preview_on_render(struct rr_ui_element *this,
                                     struct rr_game *game)
{
    static float time;
    struct rr_renderer *renderer = game->renderer;
    struct rr_renderer_context_state state;
    rr_renderer_context_state_init(renderer, &state);
    time = fmodf(time + game->lerp_delta, 10000);

    float width = renderer->width / renderer->scale;
    float height = renderer->height / renderer->scale;
    float half_width = width / 2;
    float half_height = height / 2;
    float tree_scale = fminf(1, width / 850) * 0.78f;
    rr_renderer_scale(renderer, renderer->scale);
    rr_renderer_reset_color_filter(renderer);
    rr_renderer_set_global_alpha(renderer, 1);

    rr_renderer_set_fill(renderer, 0x30214f70);
    rr_renderer_begin_path(renderer);
    rr_renderer_fill_rect(renderer, -half_width, -half_height, width, height);

    render_preview_tree(renderer, -half_width + 59 * tree_scale,
                        half_height - 18 * tree_scale, tree_scale);
    render_preview_tree(renderer, half_width - 59 * tree_scale,
                        half_height - 18 * tree_scale, tree_scale);

    rr_renderer_set_stroke(renderer, 0xff806043);
    rr_renderer_set_line_width(renderer, 3);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, -half_width + 12, -half_height + 20);
    rr_renderer_quadratic_curve_to(renderer, 0, -half_height + 67,
                                   half_width - 12, -half_height + 20);
    rr_renderer_stroke(renderer);

    static uint32_t const light_colors[] = {
        0xffff5359, 0xffffd66b, 0xff5ed4ed, 0xfff5f5ee,
    };
    for (uint8_t i = 0; i < 15; ++i)
    {
        float progress = i / 14.0f;
        float x = -half_width + 20 + progress * (width - 40);
        float y = -half_height + 24 + 43 * 4 * progress * (1 - progress);
        rr_renderer_set_stroke(renderer, 0xff806043);
        rr_renderer_set_line_width(renderer, 1.5f);
        rr_renderer_begin_path(renderer);
        rr_renderer_move_to(renderer, x, y);
        rr_renderer_line_to(renderer, x, y + 7);
        rr_renderer_stroke(renderer);
        rr_renderer_set_fill(renderer, 0x50ffffff);
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(renderer, x, y + 11, 9);
        rr_renderer_fill(renderer);
        rr_renderer_set_fill(renderer, light_colors[i % 4]);
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(renderer, x, y + 11, 4);
        rr_renderer_fill(renderer);
    }

    for (uint8_t i = 0; i < 64; ++i)
    {
        uint32_t seed = rr_get_hash((uint32_t)i * 0x9e3779b9u + 0x8123u);
        float x = -half_width + (seed & 0xffff) * (width / 65535.0f);
        float base_y = ((seed >> 16) & 0xffff) * (height / 65535.0f);
        float speed = 28 + (i % 6) * 11;
        float y = -half_height + fmodf(base_y + time * speed, height);
        float radius = 1.1f + (seed % 4) * 0.7f;
        rr_renderer_set_fill(renderer, i % 5 == 0 ? 0xd8dff8ff : 0xbfffffff);
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(renderer, x, y, radius);
        rr_renderer_fill(renderer);
        if (radius > 2.7f)
        {
            rr_renderer_set_stroke(renderer, 0x9fffffff);
            rr_renderer_set_line_width(renderer, 1);
            rr_renderer_begin_path(renderer);
            rr_renderer_move_to(renderer, x - 3, y);
            rr_renderer_line_to(renderer, x + 3, y);
            rr_renderer_move_to(renderer, x, y - 3);
            rr_renderer_line_to(renderer, x, y + 3);
            rr_renderer_stroke(renderer);
        }
    }

    rr_renderer_context_state_free(renderer, &state);
}

struct rr_ui_element *rr_ui_winter_preview_init()
{
    struct rr_ui_element *this = rr_ui_element_init();
    this->animate = winter_preview_animate;
    this->on_render = winter_preview_on_render;
    this->should_show = winter_preview_should_show;
    this->prevent_on_event = 1;
    return this;
}
