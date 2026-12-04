// Copyright (C) 2026 Rysteria

#include <Client/Ui/Ui.h>

#include <stdio.h>
#include <stdlib.h>

#include <Client/Assets/RenderFunctions.h>
#include <Client/Game.h>
#include <Client/InputData.h>
#include <Client/Renderer/Renderer.h>
#include <Client/Storage.h>
#include <Client/Ui/Engine.h>
#include <Shared/pb.h>
#include <Shared/StaticData.h>

struct shop_product_metadata
{
    uint8_t type;
    uint8_t skin_id;
    uint8_t petal_id;
    uint8_t rarity;
    uint64_t price;
    char const *name;
    char const *description;
};

static uint8_t shop_container_should_show(struct rr_ui_element *this,
                                          struct rr_game *game)
{
    return game->menu_open == rr_game_menu_shop;
}

static void shop_container_animate(struct rr_ui_element *this,
                                   struct rr_game *game)
{
    this->width = this->abs_width;
    this->height = this->abs_height;
    rr_renderer_translate(game->renderer,
                          -(this->x + this->abs_width / 2) * 2 *
                              this->animation,
                          0);
}

static void shop_toggle_button_on_render(struct rr_ui_element *this,
                                         struct rr_game *game)
{
    struct rr_renderer *renderer = game->renderer;
    rr_ui_set_background(this,
                         game->menu_open == rr_game_menu_shop
                             ? 0xff286b4f
                             : 0xe51d2b39);
    rr_ui_button_background(this, game);
    rr_renderer_set_text_baseline(renderer, 1);
    rr_renderer_set_text_align(renderer, 1);
    renderer->state.filter.amount = 0;
    rr_renderer_set_fill(renderer, 0xffffffff);
    rr_renderer_set_stroke(renderer, 0xff222222);
    rr_renderer_set_text_size(renderer, this->abs_height / 2);
    rr_renderer_set_line_width(renderer, this->abs_height / 2 * 0.12f);
    rr_renderer_stroke_text(renderer, "Shop", 0, 0);
    rr_renderer_fill_text(renderer, "Shop", 0, 0);
}

static void shop_toggle_button_on_event(struct rr_ui_element *this,
                                        struct rr_game *game)
{
    game->cursor = rr_game_cursor_pointer;
    if (game->pressed == this &&
        (game->input_data->mouse_buttons_up_this_tick & 1))
        game->menu_open = game->menu_open == rr_game_menu_shop
                              ? rr_game_menu_none
                              : rr_game_menu_shop;
}

struct rr_ui_element *rr_ui_shop_toggle_button_init()
{
    struct rr_ui_element *this = rr_ui_element_init();
    rr_ui_set_background(this, 0xe51d2b39);
    this->abs_width = this->width = 84;
    this->abs_height = this->height = 44;
    this->on_event = shop_toggle_button_on_event;
    this->on_render = shop_toggle_button_on_render;
    return this;
}

static void shop_product_on_render(struct rr_ui_element *this,
                                   struct rr_game *game)
{
    struct shop_product_metadata *product = this->data;
    struct rr_renderer *renderer = game->renderer;
    uint8_t owned = product->type == 0
                        ? game->cache.owned_skins[product->skin_id]
                        : 1;
    uint8_t equipped = product->type == 0
                           ? game->cache.skin_id == product->skin_id
                           : 0;
    uint8_t affordable = game->cache.r_currency >= product->price;

    uint32_t background = equipped ? 0xff286b4f : 0xe51d2b39;
    if (game->focused == this && !equipped)
        background = affordable && !owned ? 0xff31536b : 0xff263d4d;
    rr_ui_set_background(this, background);
    rr_ui_button_background(this, game);

    rr_renderer_set_text_align(renderer, 1);
    rr_renderer_set_text_baseline(renderer, 1);
    rr_renderer_set_fill(renderer, 0xffffffff);
    rr_renderer_set_stroke(renderer, 0xff222222);

    if (product->type == 1)
    {
        struct rr_renderer_context_state state;
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_scale(renderer, renderer->scale * 0.48f);
        rr_renderer_translate(renderer, 0, -12);
        rr_renderer_draw_petal(renderer, product->petal_id, product->rarity);
        rr_renderer_context_state_free(renderer, &state);
    }

    rr_renderer_set_text_size(renderer, 20);
    rr_renderer_set_line_width(renderer, 2.0f);
    rr_renderer_stroke_text(renderer, product->name, 0, -48);
    rr_renderer_fill_text(renderer, product->name, 0, -48);

    rr_renderer_set_text_size(renderer, 13);
    rr_renderer_set_line_width(renderer, 1.4f);
    rr_renderer_set_fill(renderer, 0xffc7d3de);
    rr_renderer_stroke_text(renderer, product->description, 0, -20);
    rr_renderer_fill_text(renderer, product->description, 0, -20);

    char status[32];
    if (equipped)
        snprintf(status, sizeof status, "EQUIPPED");
    else if (owned && product->type == 0)
        snprintf(status, sizeof status, "OWNED - EQUIP");
    else if (affordable)
        snprintf(status, sizeof status, "BUY FOR %llu R", (unsigned long long)product->price);
    else
        snprintf(status, sizeof status, "NEED %llu R", (unsigned long long)product->price);

    rr_renderer_set_text_size(renderer, 15);
    rr_renderer_set_line_width(renderer, 1.6f);
    rr_renderer_set_fill(renderer, owned || affordable ? 0xffa5e8a1
                                                        : 0xffffc66b);
    rr_renderer_stroke_text(renderer, status, 0, 42);
    rr_renderer_fill_text(renderer, status, 0, 42);
}

static void shop_product_on_event(struct rr_ui_element *this,
                                  struct rr_game *game)
{
    struct shop_product_metadata *product = this->data;
    game->cursor = rr_game_cursor_pointer;
    if (game->pressed != this ||
        !(game->input_data->mouse_buttons_up_this_tick & 1))
        return;

    if (product->type == 0)
    {
        if (game->cache.owned_skins[product->skin_id])
        {
            rr_game_select_skin(game, product->skin_id);
            return;
        }
        if (game->cache.r_currency >= product->price)
        {
            game->cache.r_currency -= product->price;
            game->cache.owned_skins[product->skin_id] = 1;
            rr_game_select_skin(game, product->skin_id);
            rr_game_cache_data(game);
        }
        return;
    }

    if (!game->socket_ready || game->cache.r_currency < product->price)
        return;
    struct proto_bug encoder;
    proto_bug_init(&encoder, RR_OUTGOING_PACKET);
    proto_bug_write_uint8(&encoder, game->socket.quick_verification, "qv");
    proto_bug_write_uint8(&encoder, rr_serverbound_shop_purchase, "header");
    proto_bug_write_uint8(&encoder, product->petal_id, "shop petal id");
    proto_bug_write_uint8(&encoder, product->rarity, "shop petal rarity");
    rr_websocket_send(&game->socket, encoder.current - encoder.start);
}

static struct rr_ui_element *shop_skin_init(uint8_t skin_id,
                                            uint64_t price,
                                            char const *name,
                                            char const *description)
{
    struct rr_ui_element *this = rr_ui_element_init();
    struct shop_product_metadata *product = malloc(sizeof *product);
    product->type = 0;
    product->skin_id = skin_id;
    product->price = price;
    product->name = name;
    product->description = description;
    this->data = product;
    this->abs_width = this->width = 220;
    this->abs_height = this->height = 140;
    this->on_render = shop_product_on_render;
    this->on_event = shop_product_on_event;
    return this;
}

static struct rr_ui_element *shop_petal_init(uint8_t petal_id,
                                             uint8_t rarity,
                                             uint64_t price,
                                             char const *name,
                                             char const *description)
{
    struct rr_ui_element *this = rr_ui_element_init();
    struct shop_product_metadata *product = malloc(sizeof *product);
    product->type = 1;
    product->petal_id = petal_id;
    product->rarity = rarity;
    product->price = price;
    product->name = name;
    product->description = description;
    this->data = product;
    this->abs_width = this->width = 220;
    this->abs_height = this->height = 140;
    this->on_render = shop_product_on_render;
    this->on_event = shop_product_on_event;
    return this;
}

static void shop_balance_get_text(struct rr_ui_element *this,
                                  struct rr_game *game)
{
    struct rr_ui_dynamic_text_metadata *data = this->data;
    snprintf(data->text, 32, "Balance: %llu R", (unsigned long long)game->cache.r_currency);
}

struct rr_ui_element *rr_ui_shop_container_init()
{
    struct rr_ui_element *balance = rr_ui_dynamic_text_init(
        16, 0xffc7d3de, shop_balance_get_text);

    struct rr_ui_element *products = rr_ui_h_container_init(
        rr_ui_container_init(), 0, 12,
        shop_skin_init(rr_skin_id_classic, 0, "Classic",
                       "The original Rysteria flower"),
        shop_skin_init(rr_skin_id_santa, 500, "Santa Claus",
                       "Festive red cap and snowy beard"),
        shop_petal_init(rr_petal_id_basic, 0, 25, "Basic", "Common petal"),
        shop_petal_init(rr_petal_id_basic, 1, 100, "Rare Basic",
                        "Unusual basic petal"),
        shop_petal_init(rr_petal_id_basic, 2, 500, "Epic Basic",
                        "Epic basic petal"),
        NULL);

    struct rr_ui_element *content = rr_ui_set_justify(
        rr_ui_v_container_init(
            rr_ui_container_init(), 12, 12,
            rr_ui_text_init("Cosmetic Shop", 26, 0xffffffff),
            rr_ui_text_init("Earn R in battle and by crafting", 15, 0xffc7d3de),
            balance,
            products,
            NULL),
        0, 0);

    struct rr_ui_element *this = rr_ui_pad(
        rr_ui_set_background(content, 0xe51a2634), 12);
    this->animate = shop_container_animate;
    this->should_show = shop_container_should_show;
    return this;
}
