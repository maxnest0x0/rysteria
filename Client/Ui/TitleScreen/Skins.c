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

#include <stdlib.h>

#include <Client/Game.h>
#include <Client/InputData.h>
#include <Client/Renderer/Renderer.h>
#include <Client/Ui/Engine.h>
#include <Shared/StaticData.h>

static uint8_t skins_container_should_show(struct rr_ui_element *this,
                                          struct rr_game *game)
{
    return game->menu_open == rr_game_menu_skins;
}

static void skins_container_animate(struct rr_ui_element *this,
                                    struct rr_game *game)
{
    this->width = this->abs_width;
    this->height = this->abs_height;
    rr_renderer_translate(
        game->renderer, -(this->x + this->abs_width / 2) * 2 * this->animation,
        0);
}

static void skins_toggle_button_on_render(struct rr_ui_element *this,
                                         struct rr_game *game)
{
    struct rr_renderer *renderer = game->renderer;
    rr_ui_set_background(
        this, game->menu_open == rr_game_menu_skins ? 0xff286b4f
                                                    : 0xe51d2b39);
    rr_ui_button_background(this, game);
    rr_renderer_set_text_baseline(renderer, 1);
    rr_renderer_set_text_align(renderer, 1);
    renderer->state.filter.amount = 0;
    rr_renderer_set_fill(renderer, 0xffffffff);
    rr_renderer_set_stroke(renderer, 0xff222222);
    rr_renderer_set_text_size(renderer, this->abs_height / 2);
    rr_renderer_set_line_width(renderer, this->abs_height / 2 * 0.12f);
    rr_renderer_begin_path(renderer);
    rr_renderer_stroke_text(renderer, "Skins", 0, 0);
    rr_renderer_fill_text(renderer, "Skins", 0, 0);
}

static void skins_toggle_button_on_event(struct rr_ui_element *this,
                                         struct rr_game *game)
{
    game->cursor = rr_game_cursor_pointer;
    if (game->pressed == this &&
        (game->input_data->mouse_buttons_up_this_tick & 1))
    {
        game->menu_open = game->menu_open == rr_game_menu_skins
                              ? rr_game_menu_none
                              : rr_game_menu_skins;
    }
}

struct rr_ui_element *rr_ui_skins_toggle_button_init()
{
    struct rr_ui_element *this = rr_ui_element_init();
    rr_ui_set_background(this, 0xe51d2b39);
    this->abs_width = this->width = 92;
    this->abs_height = this->height = 44;
    this->on_event = skins_toggle_button_on_event;
    this->on_render = skins_toggle_button_on_render;
    return this;
}

struct rr_skin_option
{
    uint8_t skin_id;
    char const *label;
};

static void skin_option_on_render(struct rr_ui_element *this,
                                  struct rr_game *game)
{
    struct rr_skin_option *option = this->data;
    uint8_t selected = game->cache.skin_id == option->skin_id;
    struct rr_renderer *renderer = game->renderer;
    uint32_t color = selected ? 0xff286b4f : 0xe51d2b39;
    if (game->focused == this && !selected)
        color = 0xff31536b;
    rr_ui_set_background(this, color);
    rr_ui_button_background(this, game);

    rr_renderer_set_text_baseline(renderer, 1);
    rr_renderer_set_text_align(renderer, 1);
    renderer->state.filter.amount = 0;
    rr_renderer_set_fill(renderer, 0xffffffff);
    rr_renderer_set_stroke(renderer, 0xff222222);
    rr_renderer_set_text_size(renderer, 19);
    rr_renderer_set_line_width(renderer, 1.8f);
    rr_renderer_begin_path(renderer);
    rr_renderer_stroke_text(renderer, option->label, 0, 0);
    rr_renderer_fill_text(renderer, option->label, 0, 0);
}

static void skin_option_on_event(struct rr_ui_element *this,
                                 struct rr_game *game)
{
    game->cursor = rr_game_cursor_pointer;
    if (game->pressed != this ||
        !(game->input_data->mouse_buttons_up_this_tick & 1))
        return;
    struct rr_skin_option *option = this->data;
    rr_game_select_skin(game, option->skin_id);
}

static struct rr_ui_element *skin_option_init(uint8_t skin_id,
                                             char const *label)
{
    struct rr_ui_element *this = rr_ui_element_init();
    struct rr_skin_option *option = malloc(sizeof *option);
    option->skin_id = skin_id;
    option->label = label;
    this->data = option;
    this->abs_width = this->width = 176;
    this->abs_height = this->height = 58;
    this->on_render = skin_option_on_render;
    this->on_event = skin_option_on_event;
    return this;
}

static void render_skin_preview_head(struct rr_renderer *renderer,
                                     uint8_t santa_skin)
{
    struct rr_renderer_context_state state;
    rr_renderer_context_state_init(renderer, &state);
    rr_renderer_translate(renderer, -126, 5);

    rr_renderer_set_stroke(renderer, santa_skin ? 0xffbd8a52 : 0xffcfbb50);
    rr_renderer_set_line_width(renderer, 2);
    rr_renderer_set_fill(renderer, santa_skin ? 0xffffd6a0 : 0xffffe763);
    rr_renderer_begin_path(renderer);
    rr_renderer_arc(renderer, 0, 0, 24);
    rr_renderer_fill(renderer);
    rr_renderer_stroke(renderer);

    rr_renderer_set_fill(renderer, 0xff222222);
    rr_renderer_begin_path(renderer);
    rr_renderer_ellipse(renderer, -7, -5, 2.5f, 5);
    rr_renderer_ellipse(renderer, 7, -5, 2.5f, 5);
    rr_renderer_fill(renderer);

    if (santa_skin)
    {
        rr_renderer_set_fill(renderer, 0xfff5f2e8);
        rr_renderer_begin_path(renderer);
        rr_renderer_move_to(renderer, -17, 0);
        rr_renderer_quadratic_curve_to(renderer, -15, 9, -11, 16);
        rr_renderer_quadratic_curve_to(renderer, -6, 22, 0, 20);
        rr_renderer_quadratic_curve_to(renderer, 6, 22, 11, 16);
        rr_renderer_quadratic_curve_to(renderer, 15, 9, 17, 0);
        rr_renderer_quadratic_curve_to(renderer, 10, 7, 5, 5);
        rr_renderer_quadratic_curve_to(renderer, 0, 12, -5, 5);
        rr_renderer_quadratic_curve_to(renderer, -10, 7, -17, 0);
        rr_renderer_fill(renderer);

        rr_renderer_begin_path(renderer);
        rr_renderer_move_to(renderer, -2, 4);
        rr_renderer_quadratic_curve_to(renderer, -9, 0, -15, 4);
        rr_renderer_quadratic_curve_to(renderer, -11, 10, -3, 9);
        rr_renderer_line_to(renderer, -2, 4);
        rr_renderer_move_to(renderer, 2, 4);
        rr_renderer_quadratic_curve_to(renderer, 9, 0, 15, 4);
        rr_renderer_quadratic_curve_to(renderer, 11, 10, 3, 9);
        rr_renderer_line_to(renderer, 2, 4);
        rr_renderer_fill(renderer);

        rr_renderer_set_fill(renderer, 0xffd85e53);
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(renderer, 0, 2, 3);
        rr_renderer_fill(renderer);

        rr_renderer_set_fill(renderer, 0xffc72b35);
        rr_renderer_begin_path(renderer);
        rr_renderer_move_to(renderer, -13, -18);
        rr_renderer_line_to(renderer, -9, -32);
        rr_renderer_quadratic_curve_to(renderer, -2, -39, 6, -36);
        rr_renderer_line_to(renderer, 13, -18);
        rr_renderer_line_to(renderer, -13, -18);
        rr_renderer_fill(renderer);
        rr_renderer_set_fill(renderer, 0xfff7f5eb);
        rr_renderer_begin_path(renderer);
        rr_renderer_round_rect(renderer, -15, -22, 30, 7, 3);
        rr_renderer_fill(renderer);
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(renderer, 6, -37, 4);
        rr_renderer_fill(renderer);
    }
    else
    {
        rr_renderer_set_stroke(renderer, 0xff222222);
        rr_renderer_set_line_width(renderer, 1.5f);
        rr_renderer_begin_path(renderer);
        rr_renderer_move_to(renderer, -6, 10);
        rr_renderer_quadratic_curve_to(renderer, 0, 15, 6, 10);
        rr_renderer_stroke(renderer);
    }
    rr_renderer_context_state_free(renderer, &state);
}

static void skin_preview_on_render(struct rr_ui_element *this,
                                   struct rr_game *game)
{
    struct rr_renderer *renderer = game->renderer;
    struct rr_renderer_context_state state;
    uint8_t santa_skin = game->cache.skin_id == rr_skin_id_santa;
    rr_renderer_context_state_init(renderer, &state);
    rr_renderer_scale(renderer, renderer->scale);

    rr_renderer_set_fill(renderer, 0xff172c3c);
    rr_renderer_begin_path(renderer);
    rr_renderer_round_rect(renderer, -this->abs_width / 2,
                           -this->abs_height / 2, this->abs_width,
                           this->abs_height, 11);
    rr_renderer_fill(renderer);
    rr_renderer_set_stroke(renderer, santa_skin ? 0xff88c9d0 : 0xff607487);
    rr_renderer_set_line_width(renderer, 1.5f);
    rr_renderer_begin_path(renderer);
    rr_renderer_round_rect(renderer, -this->abs_width / 2,
                           -this->abs_height / 2, this->abs_width,
                           this->abs_height, 11);
    rr_renderer_stroke(renderer);

    static float const flake_x[] = {-158, -91, -28, 57, 91, 166};
    static float const flake_y[] = {-22, 30, -30, 31, -22, 20};
    for (uint8_t i = 0; i < sizeof flake_x / sizeof flake_x[0]; ++i)
    {
        rr_renderer_set_fill(renderer, 0x80e5f5ff);
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(renderer, flake_x[i], flake_y[i], 2);
        rr_renderer_fill(renderer);
    }

    render_skin_preview_head(renderer, santa_skin);

    struct rr_renderer_context_state tree_state;
    rr_renderer_context_state_init(renderer, &tree_state);
    rr_renderer_translate(renderer, 151, 34);
    rr_renderer_scale(renderer, 0.28f);
    rr_renderer_set_fill(renderer, 0xff765039);
    rr_renderer_begin_path(renderer);
    rr_renderer_fill_rect(renderer, -5, -4, 10, 18);
    rr_renderer_set_fill(renderer, 0xff176c48);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, 0, -152);
    rr_renderer_line_to(renderer, -26, -92);
    rr_renderer_line_to(renderer, 26, -92);
    rr_renderer_line_to(renderer, 0, -152);
    rr_renderer_move_to(renderer, 0, -112);
    rr_renderer_line_to(renderer, -39, -43);
    rr_renderer_line_to(renderer, 39, -43);
    rr_renderer_line_to(renderer, 0, -112);
    rr_renderer_move_to(renderer, 0, -68);
    rr_renderer_line_to(renderer, -48, -4);
    rr_renderer_line_to(renderer, 48, -4);
    rr_renderer_line_to(renderer, 0, -68);
    rr_renderer_fill(renderer);
    rr_renderer_set_fill(renderer, 0xffffd66b);
    rr_renderer_begin_path(renderer);
    rr_renderer_arc(renderer, 0, -158, 7);
    rr_renderer_fill(renderer);
    rr_renderer_set_fill(renderer, 0xffff5359);
    rr_renderer_begin_path(renderer);
    rr_renderer_arc(renderer, -20, -40, 5);
    rr_renderer_arc(renderer, 18, -70, 5);
    rr_renderer_fill(renderer);
    rr_renderer_set_fill(renderer, 0xff5ed4ed);
    rr_renderer_begin_path(renderer);
    rr_renderer_arc(renderer, -10, -95, 5);
    rr_renderer_fill(renderer);
    rr_renderer_context_state_free(renderer, &tree_state);

    rr_renderer_set_text_align(renderer, 0);
    rr_renderer_set_text_baseline(renderer, 1);
    rr_renderer_set_text_size(renderer, 15);
    rr_renderer_set_fill(renderer, santa_skin ? 0xffffe0a1 : 0xffe5eff6);
    rr_renderer_fill_text(renderer, santa_skin ? "SANTA CLAUS" : "CLASSIC LOOK",
                          -88, -7);
    rr_renderer_set_text_size(renderer, 11);
    rr_renderer_set_fill(renderer, 0xffb5c8d6);
    rr_renderer_fill_text(renderer,
                          santa_skin ? "Red cap + snowy beard"
                                     : "Original Rysteria style",
                          -88, 14);

    rr_renderer_set_fill(renderer, 0xff146247);
    rr_renderer_begin_path(renderer);
    rr_renderer_arc(renderer, -83, 31, 3);
    rr_renderer_fill(renderer);
    rr_renderer_set_text_size(renderer, 10);
    rr_renderer_set_fill(renderer, 0xffa5e8a1);
    rr_renderer_fill_text(renderer, "PREVIEW", -75, 34);

    rr_renderer_context_state_free(renderer, &state);
}

static struct rr_ui_element *skin_preview_init()
{
    struct rr_ui_element *this = rr_ui_element_init();
    this->abs_width = this->width = 366;
    this->abs_height = this->height = 94;
    this->on_render = skin_preview_on_render;
    this->prevent_on_event = 1;
    return this;
}

struct rr_ui_element *rr_ui_skins_container_init()
{
    struct rr_ui_element *this = rr_ui_pad(
        rr_ui_set_background(
            rr_ui_set_justify(
                rr_ui_justify_all(
                    rr_ui_v_container_init(
                        rr_ui_container_init(), 14, 8,
                        rr_ui_text_init("Choose Your Skin", 26, 0xffffffff),
                        rr_ui_text_init("Preview your look", 15, 0xffc7d3de),
                        skin_preview_init(),
                        rr_ui_h_container_init(
                            rr_ui_container_init(), 0, 12,
                            skin_option_init(rr_skin_id_classic, "Classic"),
                            skin_option_init(rr_skin_id_santa, "Santa Claus"),
                            NULL),
                        rr_ui_text_init(
                            "Your selected look is shared with other players.",
                            14, 0xffa5e8a1),
                        NULL),
                    0),
                0, 0),
            0xe51a2634),
        10);
    this->animate = skins_container_animate;
    this->should_show = skins_container_should_show;
    return this;
}
