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

struct rr_ui_element *rr_ui_skins_container_init()
{
    struct rr_ui_element *this = rr_ui_pad(
        rr_ui_set_background(
            rr_ui_set_justify(
                rr_ui_justify_all(
                    rr_ui_v_container_init(
                        rr_ui_container_init(), 14, 8,
                        rr_ui_text_init("Choose Your Skin", 26, 0xffffffff),
                        rr_ui_text_init(
                            "Your choice is shared with other players.", 15,
                            0xffc7d3de),
                        rr_ui_h_container_init(
                            rr_ui_container_init(), 0, 12,
                            skin_option_init(rr_skin_id_classic, "Classic"),
                            skin_option_init(rr_skin_id_santa, "Santa Claus"),
                            NULL),
                        rr_ui_text_init(
                            "Santa's red hat and beard appear in the "
                            "Minecraft world.",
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
