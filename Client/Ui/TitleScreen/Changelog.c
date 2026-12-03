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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <Client/Game.h>
#include <Client/InputData.h>
#include <Client/Renderer/Renderer.h>
#include <Client/Ui/Engine.h>

#include <Shared/Utilities.h>

static uint8_t changelog_container_should_show(struct rr_ui_element *this,
                                               struct rr_game *game)
{
    return game->menu_open == rr_game_menu_changelog;
}

static void changelog_container_animate(struct rr_ui_element *this,
                                        struct rr_game *game)
{
    this->width = this->abs_width;
    this->height = this->abs_height;
    rr_renderer_translate(
        game->renderer, -(this->x + this->abs_width / 2) * 2 * this->animation,
        0);
}

static void changelog_toggle_button_on_render(struct rr_ui_element *this,
                                              struct rr_game *game)
{
    struct rr_renderer *renderer = game->renderer;
    rr_ui_button_background(this, game);
    rr_renderer_set_text_baseline(renderer, 1);
    rr_renderer_set_text_align(renderer, 1);
    renderer->state.filter.amount = 0;
    rr_renderer_set_fill(renderer, 0xffffffff);
    rr_renderer_set_stroke(renderer, 0xff222222);
    rr_renderer_set_text_size(renderer, this->abs_height / 2);
    rr_renderer_set_line_width(renderer, this->abs_height / 2 * 0.12);
    rr_renderer_begin_path(renderer);
    rr_renderer_stroke_text(renderer, "Updates", 0, 0);
    rr_renderer_fill_text(renderer, "Updates", 0, 0);
}

static void changelog_toggle_button_on_event(struct rr_ui_element *this,
                                             struct rr_game *game)
{
    if (game->pressed != this ||
        !(game->input_data->mouse_buttons_up_this_tick & 1))
        return;
    game->menu_open = game->menu_open == rr_game_menu_changelog
                          ? rr_game_menu_none
                          : rr_game_menu_changelog;
    game->cursor = rr_game_cursor_pointer;
}

static void changelog_divider_on_render(struct rr_ui_element *this,
                                        struct rr_game *game)
{
    struct rr_renderer *renderer = game->renderer;
    if (this->container->resizeable)
    {
        struct rr_ui_container_metadata *data = this->container->data;
        if (this->abs_width <
            this->container->abs_width - data->outer_spacing * 2)
            this->abs_width =
                this->container->abs_width - data->outer_spacing * 2;
    }
    rr_renderer_scale(renderer, renderer->scale);
    rr_renderer_set_stroke(renderer, this->fill);
    rr_renderer_set_line_width(renderer, this->abs_height / 2);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, -this->abs_width / 2, 0);
    rr_renderer_line_to(renderer, this->abs_width / 2, 0);
    rr_renderer_stroke(renderer);
}

static struct rr_ui_element *changelog_divider_init()
{
    struct rr_ui_element *this = rr_ui_element_init();
    this->abs_height = this->height = 10;
    this->abs_width = this->width = 100;
    rr_ui_set_background(this, 0x40000000);
    this->on_render = changelog_divider_on_render;
    return this;
}

static uint8_t changelog_button_should_show(struct rr_ui_element *this,
                                            struct rr_game *game)
{
    return 1;
}

struct rr_ui_element *rr_ui_changelog_toggle_button_init()
{
    struct rr_ui_element *this = rr_ui_element_init();
    rr_ui_set_background(this, 0xe51d2b39);
    this->abs_width = this->width = 128;
    this->abs_height = this->height = 44;
    this->on_event = changelog_toggle_button_on_event;
    this->on_render = changelog_toggle_button_on_render;
    this->should_show = changelog_button_should_show;
    return this;
}

struct rr_ui_element *rr_ui_changelog_container_init()
{
    struct rr_ui_element *this = rr_ui_pad(
        rr_ui_set_background(
            rr_ui_v_pad(
                rr_ui_set_justify(
                    rr_ui_v_container_init(
                        rr_ui_container_init(), 10, 10,
                        rr_ui_text_init("Latest Updates", 30,
                                        0xffffffff),
                        rr_ui_scroll_container_init(
                            rr_ui_justify_all(
                                rr_ui_v_container_init(
                                    rr_ui_container_init(), 10, 10,
                                rr_ui_text_init("RECENT UPDATE", 18,
                                                0xffa5e8a1),
                                rr_ui_text_init("December 2, 2026", 14,
                                                0xffc7d3de),
                                changelog_divider_init(),
                                rr_ui_text_init("WORLD & BIOMES", 18,
                                                0xff87d7e8),
                                    rr_ui_text_init(
                                        "Expanded the world to 300 x 300 with "
                                        "rarity regions up to Cosmas and a "
                                        "rarity map.",
                                        16, 0xffffffff),
                                    rr_ui_text_init(
                                        "Added biome-specific ground colors "
                                        "and centered the spawn in the green "
                                        "plains.",
                                        16, 0xffffffff),
                                    rr_ui_text_init(
                                        "Narrowed the bridges across rivers.",
                                        16, 0xffffffff),
                                changelog_divider_init(),
                                rr_ui_text_init("MOBS & LOOT", 18,
                                                0xff87d7e8),
                                    rr_ui_text_init(
                                        "Added 50 funny original mobs with "
                                        "regional spawns and unique stats.",
                                        16, 0xffffffff),
                                    rr_ui_text_init(
                                        "Added 100 collectible loot items, "
                                        "two unique drops for each new mob.",
                                        16, 0xffffffff),
                                rr_ui_text_init(
                                    "Defeated mobs unlock in the gallery; "
                                    "collected loot is available for "
                                    "crafting.",
                                    16, 0xffffffff),
                                    changelog_divider_init(),
                                rr_ui_text_init("PREVIOUS UPDATES", 18,
                                                0xffa5e8a1),
                                rr_ui_text_init("July 29, 2023", 16,
                                                0xffc7d3de),
                                    rr_ui_static_space_init(10),
                                    rr_ui_text_init("Petals now act as one "
                                                    "entity before being shot",
                                                    16, 0xffffffff),
                                    rr_ui_text_init("Buffed peas", 16,
                                                    0xffffffff),
                                    changelog_divider_init(),
                                    rr_ui_text_init("July 28, 2023", 16,
                                                    0xffc7d3de),
                                    rr_ui_static_space_init(10),
                                    rr_ui_text_init("Pteranodon now does not "
                                                    "shoot while chasing",
                                                    16, 0xffffffff),
                                    rr_ui_text_init(
                                        "Death cameras now follows seed and "
                                        "other alive players",
                                        16, 0xffffffff),
                                    changelog_divider_init(),
                                    rr_ui_text_init("July 27, 2023", 16,
                                                    0xffc7d3de),
                                    rr_ui_static_space_init(10),
                                    rr_ui_text_init(
                                        "Create seed. drops from fern", 16,
                                        0xffffffff),
                                    rr_ui_text_init("Change drop rates", 16,
                                                    0xffffffff),
                                    changelog_divider_init(),
                                    rr_ui_text_init("February 13, 2023", 16,
                                                    0xffc7d3de),
                                    rr_ui_static_space_init(10),
                                    rr_ui_text_init(
                                        "We have began working on a new game "
                                        "called rrolf.io",
                                        16, 0xffffffff),
                                    rr_ui_text_init("I heard it's about dinos",
                                                    16, 0xffffffff),
                                    NULL),
                                -1),
                            300),
                        NULL),
                    -1, -1),
                80),
            0xe51a2634),
        10);
    this->animate = changelog_container_animate;
    this->should_show = changelog_container_should_show;
    return this;
}
