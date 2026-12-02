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

#include <Client/Assets/RenderFunctions.h>

#include <math.h>
#include <stdlib.h>

#include <Client/Assets/Render.h>
#include <Client/Renderer/Renderer.h>
#include <Shared/StaticData.h>

// head, body, legs, tail, IN THAT ORDER

struct rr_renderer_spritesheet mob_sprites[rr_mob_id_max];
struct rr_renderer_spritesheet friendly_mob_sprites[2];

static void draw_voxel_block(struct rr_renderer *renderer, float x, float y,
                             float width, float height, uint32_t color)
{
    rr_renderer_set_fill(renderer, color);
    rr_renderer_begin_path(renderer);
    rr_renderer_fill_rect(renderer, x, y, width, height);
}

static void draw_world_voxel_mob(struct rr_renderer *renderer, uint8_t id,
                                 float animation_tick)
{
    float bob = sinf(animation_tick) * 2;
    switch (id)
    {
    case rr_mob_id_mossling:
        draw_voxel_block(renderer, -15, 17 + bob, 12, 8, 0xff24452b);
        draw_voxel_block(renderer, 3, 17 + bob, 12, 8, 0xff24452b);
        draw_voxel_block(renderer, -22, -18 + bob, 44, 38, 0xff588c3b);
        draw_voxel_block(renderer, -26, -25 + bob, 52, 9, 0xff8eb64b);
        draw_voxel_block(renderer, -12, -6 + bob, 6, 8, 0xff202820);
        draw_voxel_block(renderer, 6, -6 + bob, 6, 8, 0xff202820);
        draw_voxel_block(renderer, -4, 9 + bob, 8, 4, 0xffd0e58c);
        break;
    case rr_mob_id_frostkin:
        draw_voxel_block(renderer, -16, 16 + bob, 12, 9, 0xff526d9a);
        draw_voxel_block(renderer, 4, 16 + bob, 12, 9, 0xff526d9a);
        draw_voxel_block(renderer, -20, -17 + bob, 40, 35, 0xff80b8d5);
        draw_voxel_block(renderer, -24, -27 + bob, 48, 12, 0xffd9f3f5);
        draw_voxel_block(renderer, -11, -7 + bob, 6, 7, 0xff283a57);
        draw_voxel_block(renderer, 5, -7 + bob, 6, 7, 0xff283a57);
        draw_voxel_block(renderer, -5, 6 + bob, 10, 5, 0xffe6f4f4);
        break;
    case rr_mob_id_dune_scuttler:
        draw_voxel_block(renderer, -29, -2 + bob, 10, 6, 0xff79542e);
        draw_voxel_block(renderer, 19, -2 + bob, 10, 6, 0xff79542e);
        draw_voxel_block(renderer, -22, 10 + bob, 8, 13, 0xff79542e);
        draw_voxel_block(renderer, 14, 10 + bob, 8, 13, 0xff79542e);
        draw_voxel_block(renderer, -22, -12 + bob, 44, 24, 0xffc28c45);
        draw_voxel_block(renderer, -14, -23 + bob, 28, 12, 0xffe0b768);
        draw_voxel_block(renderer, -10, -18 + bob, 5, 6, 0xff432e24);
        draw_voxel_block(renderer, 5, -18 + bob, 5, 6, 0xff432e24);
        draw_voxel_block(renderer, -5, 3 + bob, 10, 5, 0xff68422d);
        break;
    case rr_mob_id_bloom_warden:
        draw_voxel_block(renderer, -16, 16 + bob, 12, 9, 0xff31513b);
        draw_voxel_block(renderer, 4, 16 + bob, 12, 9, 0xff31513b);
        draw_voxel_block(renderer, -21, -17 + bob, 42, 35, 0xff39784a);
        draw_voxel_block(renderer, -25, -25 + bob, 50, 9, 0xff67a84c);
        draw_voxel_block(renderer, -13, -7 + bob, 7, 7, 0xffffe0a6);
        draw_voxel_block(renderer, 6, -7 + bob, 7, 7, 0xffffe0a6);
        draw_voxel_block(renderer, -4, 9 + bob, 8, 5, 0xff294c3a);
        draw_voxel_block(renderer, -8, -34 + bob, 9, 9, 0xffe77783);
        draw_voxel_block(renderer, 3, -34 + bob, 9, 9, 0xffe77783);
        break;
    case rr_mob_id_cinderling:
        draw_voxel_block(renderer, -18, 15 + bob, 13, 10, 0xff512b36);
        draw_voxel_block(renderer, 5, 15 + bob, 13, 10, 0xff512b36);
        draw_voxel_block(renderer, -23, -18 + bob, 46, 37, 0xff923c35);
        draw_voxel_block(renderer, -18, -27 + bob, 36, 10, 0xffd25332);
        draw_voxel_block(renderer, -12, -7 + bob, 7, 8, 0xffffd063);
        draw_voxel_block(renderer, 5, -7 + bob, 7, 8, 0xffffd063);
        draw_voxel_block(renderer, -6, 5 + bob, 12, 11, 0xffffa43a);
        break;
    case rr_mob_id_prism_sentinel:
        draw_voxel_block(renderer, -18, 17 + bob, 13, 8, 0xff43365f);
        draw_voxel_block(renderer, 5, 17 + bob, 13, 8, 0xff43365f);
        draw_voxel_block(renderer, -23, -20 + bob, 46, 39, 0xff6552a5);
        draw_voxel_block(renderer, -16, -29 + bob, 32, 10, 0xff907de0);
        draw_voxel_block(renderer, -13, -8 + bob, 8, 8, 0xff82edee);
        draw_voxel_block(renderer, 5, -8 + bob, 8, 8, 0xff82edee);
        draw_voxel_block(renderer, -5, 5 + bob, 10, 9, 0xff58c7d2);
        break;
    case rr_mob_id_star_golem:
        draw_voxel_block(renderer, -20, 18 + bob, 14, 10, 0xff302848);
        draw_voxel_block(renderer, 6, 18 + bob, 14, 10, 0xff302848);
        draw_voxel_block(renderer, -27, -20 + bob, 54, 41, 0xff514271);
        draw_voxel_block(renderer, -22, -31 + bob, 44, 12, 0xff76609a);
        draw_voxel_block(renderer, -14, -9 + bob, 9, 9, 0xffffd96c);
        draw_voxel_block(renderer, 5, -9 + bob, 9, 9, 0xffffd96c);
        draw_voxel_block(renderer, -5, 7 + bob, 10, 7, 0xffc39df0);
        draw_voxel_block(renderer, -5, -39 + bob, 10, 8, 0xffffd96c);
        break;
    case rr_mob_id_brambleback:
        draw_voxel_block(renderer, -20, 14 + bob, 14, 11, 0xff394b2e);
        draw_voxel_block(renderer, 6, 14 + bob, 14, 11, 0xff394b2e);
        draw_voxel_block(renderer, -25, -14 + bob, 50, 31, 0xff526b37);
        draw_voxel_block(renderer, -21, -25 + bob, 42, 12, 0xff748c42);
        draw_voxel_block(renderer, -15, -3 + bob, 7, 7, 0xffffdc8c);
        draw_voxel_block(renderer, 8, -3 + bob, 7, 7, 0xffffdc8c);
        draw_voxel_block(renderer, -30, -23 + bob, 8, 12, 0xffa4aa69);
        draw_voxel_block(renderer, 22, -23 + bob, 8, 12, 0xffa4aa69);
        draw_voxel_block(renderer, -4, 9 + bob, 8, 5, 0xff303e2a);
        break;
    case rr_mob_id_mire_lantern:
        draw_voxel_block(renderer, -18, 12 + bob, 36, 12, 0xff294c45);
        draw_voxel_block(renderer, -13, -12 + bob, 26, 27, 0xff367d72);
        draw_voxel_block(renderer, -8, -29 + bob, 16, 18, 0xff55a897);
        draw_voxel_block(renderer, -15, -35 + bob, 30, 8, 0xff8bd1a2);
        draw_voxel_block(renderer, -10, -27 + bob, 5, 7, 0xffffe889);
        draw_voxel_block(renderer, 5, -27 + bob, 5, 7, 0xffffe889);
        draw_voxel_block(renderer, -4, 4 + bob, 8, 5, 0xff20413e);
        break;
    case rr_mob_id_sandglass_burrower:
        draw_voxel_block(renderer, -28, 4 + bob, 12, 7, 0xff765432);
        draw_voxel_block(renderer, 16, 4 + bob, 12, 7, 0xff765432);
        draw_voxel_block(renderer, -23, -12 + bob, 46, 22, 0xffb98a4f);
        draw_voxel_block(renderer, -18, -24 + bob, 36, 13, 0xffd8b46c);
        draw_voxel_block(renderer, -13, -19 + bob, 6, 7, 0xff382e2a);
        draw_voxel_block(renderer, 7, -19 + bob, 6, 7, 0xff382e2a);
        draw_voxel_block(renderer, -7, -5 + bob, 14, 9, 0xffe6c982);
        draw_voxel_block(renderer, -16, 11 + bob, 9, 12, 0xff765432);
        draw_voxel_block(renderer, 7, 11 + bob, 9, 12, 0xff765432);
        break;
    case rr_mob_id_ashen_drifter:
        draw_voxel_block(renderer, -25, 16 + bob, 14, 8, 0xff43393a);
        draw_voxel_block(renderer, 11, 16 + bob, 14, 8, 0xff43393a);
        draw_voxel_block(renderer, -22, -18 + bob, 44, 36, 0xff514247);
        draw_voxel_block(renderer, -17, -28 + bob, 34, 11, 0xff765052);
        draw_voxel_block(renderer, -12, -8 + bob, 7, 8, 0xffffa35b);
        draw_voxel_block(renderer, 5, -8 + bob, 7, 8, 0xffffa35b);
        draw_voxel_block(renderer, -5, 5 + bob, 10, 9, 0xffbd5944);
        draw_voxel_block(renderer, -32, 24 + bob, 16, 6, 0xff665355);
        draw_voxel_block(renderer, 16, 24 + bob, 16, 6, 0xff665355);
        break;
    case rr_mob_id_cloud_hopper:
        draw_voxel_block(renderer, -33, -5 + bob, 14, 16, 0xff8bc4d5);
        draw_voxel_block(renderer, 19, -5 + bob, 14, 16, 0xff8bc4d5);
        draw_voxel_block(renderer, -18, -16 + bob, 36, 34, 0xffa9dcec);
        draw_voxel_block(renderer, -22, -27 + bob, 44, 12, 0xffe7f5f2);
        draw_voxel_block(renderer, -12, -7 + bob, 6, 7, 0xff536c83);
        draw_voxel_block(renderer, 6, -7 + bob, 6, 7, 0xff536c83);
        draw_voxel_block(renderer, -5, 8 + bob, 10, 5, 0xff6fa4ba);
        draw_voxel_block(renderer, -14, 17 + bob, 9, 7, 0xff7185a6);
        draw_voxel_block(renderer, 5, 17 + bob, 9, 7, 0xff7185a6);
        break;
    default:
        if (id >= rr_mob_id_sir_wobbletoes)
        {
            uint32_t seed = ((uint32_t)id + 1) * 2654435761u;
            uint32_t body = 0xff000000 |
                            (((0x60 + (seed & 0x7f)) & 0xff) << 16) |
                            (((0x60 + ((seed >> 8) & 0x7f)) & 0xff) << 8) |
                            (0x60 + ((seed >> 16) & 0x7f));
            uint32_t accent = 0xff000000 | (~body & 0x00ffffff);
            float width = 34 + (id % 4) * 4;
            draw_voxel_block(renderer, -15, 15 + bob, 11, 10, accent);
            draw_voxel_block(renderer, 4, 15 + bob, 11, 10, accent);
            draw_voxel_block(renderer, -width / 2, -15 + bob, width, 31, body);
            draw_voxel_block(renderer, -17, -29 + bob, 34, 15, accent);
            draw_voxel_block(renderer, -11, -9 + bob, 6, 7, 0xff202020);
            draw_voxel_block(renderer, 5, -9 + bob, 6, 7, 0xff202020);
            draw_voxel_block(renderer, -5, 5 + bob, 10, 5, body);
            if (id % 3 == 0)
            {
                draw_voxel_block(renderer, -26, -35 + bob, 10, 12, body);
                draw_voxel_block(renderer, 16, -35 + bob, 10, 12, body);
            }
            else if (id % 3 == 1)
                draw_voxel_block(renderer, -5, -39 + bob, 10, 11, accent);
            else
                draw_voxel_block(renderer, -24, -23 + bob, 8, 8, accent);
        }
        break;
    }
}

void render_sprite(struct rr_renderer *renderer, uint8_t id, uint32_t pos,
                   uint8_t flags)
{
    if (flags & 1)
    {
        if (flags & 2)
        {
            if (id == rr_mob_id_trex)
                render_sprite_from_cache(renderer, &friendly_mob_sprites[0],
                                         pos);
            else if (id == rr_mob_id_meteor)
                render_sprite_from_cache(renderer, &friendly_mob_sprites[1],
                                         pos);
            else
                render_sprite_from_cache(renderer, &mob_sprites[id], pos);
        }
        else
            render_sprite_from_cache(renderer, &mob_sprites[id], pos);
    }
    else
        mob_sprites[id].sprites[pos].render(renderer);
}

void rr_renderer_draw_mob(struct rr_renderer *renderer, uint8_t id,
                          float raw_animation_tick, float turning_value,
                          uint8_t flags)
{
    float animation_tick = sinf(raw_animation_tick);
    struct rr_renderer_context_state original_state;
    struct rr_renderer_context_state state;

    rr_renderer_context_state_init(renderer, &original_state);
    if (id >= rr_mob_id_mossling)
    {
        draw_world_voxel_mob(renderer, id, raw_animation_tick);
        rr_renderer_context_state_free(renderer, &original_state);
        return;
    }
    // rr_renderer_rotate(renderer, M_PI / 2);
    /*
    function change(line) {
    const split = line.split("renderer,");
    if (split.length === 1)
        return line;
    let part = split[1].split(',').map(x => parseFloat(x));
    let final = [];
    for (let n = 0; n < part.length; n += 2)
        final.push(-part[n+1],part[n]);
    return split[0] + "renderer," + final.map(x=>x.toFixed(2)).join(',') + ");";
    }
    function convert(file) {
    console.log(file.split(";\n").map(x =>
    change(x)).join(";\n").replaceAll(";;",";"))}
    */
    switch (id)
    {
    case rr_mob_id_pachycephalosaurus:
        rr_renderer_scale(renderer, 0.75);
    case rr_mob_id_triceratops:
    case rr_mob_id_trex:
    case rr_mob_id_edmontosaurus:
        rr_renderer_scale(renderer, 0.2f);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, animation_tick * 10.0f, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, animation_tick * -10.0f, 0);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, -75, 0);
        rr_renderer_rotate(renderer, turning_value);
        rr_renderer_translate(renderer, -80, 0);
        render_sprite(renderer, id, 4, flags);
        rr_renderer_context_state_free(renderer, &state);

        render_sprite(renderer, id, 1, flags);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, 145, 0);
        render_sprite(renderer, id, 0, flags);
        rr_renderer_context_state_free(renderer, &state);
        break;
    case rr_mob_id_fern:
        rr_renderer_scale(renderer, 0.3f);
    case rr_mob_id_tree:
    case rr_mob_id_meteor:
    case rr_mob_id_beehive:
        rr_renderer_scale(renderer, 0.4f);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_pteranodon:
        rr_renderer_scale(renderer, 0.15f);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f);
        rr_renderer_translate(renderer, 0, 160);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.1f);
        rr_renderer_translate(renderer, 0, -160);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_dakotaraptor:
    case rr_mob_id_ornithomimus:
        rr_renderer_scale(renderer, 0.16f);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, 0, -65);
        rr_renderer_rotate(renderer, animation_tick * 0.1f);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, 0, 65);
        rr_renderer_rotate(renderer, animation_tick * -0.1f);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, -120, 0);
        rr_renderer_rotate(renderer, turning_value);
        rr_renderer_translate(renderer, -75, 0);
        render_sprite(renderer, id, 4, flags);
        rr_renderer_context_state_free(renderer, &state);

        render_sprite(renderer, id, 1, flags);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer,
                              id == rr_mob_id_ornithomimus ? 175 : 125, 0);

        render_sprite(renderer, id, 0, flags);
        rr_renderer_context_state_free(renderer, &state);
        break;
    case rr_mob_id_ankylosaurus:
        rr_renderer_scale(renderer, 0.2f);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, -155, 0);
        rr_renderer_rotate(renderer, turning_value);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        render_sprite(renderer, id, 1, flags);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_translate(renderer, 145, 0);
        render_sprite(renderer, id, 0, flags);
        rr_renderer_context_state_free(renderer, &state);
        break;
    case rr_mob_id_quetzalcoatlus:
        rr_renderer_scale(renderer, 0.2f);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f);
        rr_renderer_translate(renderer, -75, 125);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.1f);
        rr_renderer_translate(renderer, -75, -125);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        render_sprite(renderer, id, 1, flags);

        rr_renderer_translate(renderer, 165, 0);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_ant:
        rr_renderer_scale(renderer, 0.35f);
        rr_renderer_translate(renderer, -35, 0);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_translate(renderer, 70, 0);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_hornet:
    case rr_mob_id_honeybee:
        rr_renderer_scale(renderer, 0.2f);
        /*
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f - M_PI / 6);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.1f);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f + M_PI / 6);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f - M_PI / 6 + M_PI);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.1f + M_PI);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.1f + M_PI / 6 + M_PI);
        rr_renderer_translate(renderer, 0, 75);
        rr_renderer_rotate(renderer, M_PI / 2);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        */

        rr_renderer_translate(renderer, -90, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_translate(renderer, 90, 0);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.2f + 2 * M_PI / 3);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 4, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.2f - 2 * M_PI / 3);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 4, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_translate(renderer, 80, 0);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_dragonfly:
        rr_renderer_scale(renderer, 0.2);
        rr_renderer_translate(renderer, -90, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_translate(renderer, 90, 0);
        render_sprite(renderer, id, 1, flags);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.2f);
        rr_renderer_translate(renderer, 0, -100);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_scale2(renderer, 1, -1);
        rr_renderer_rotate(renderer, animation_tick * -0.2f);
        rr_renderer_translate(renderer, 0, -100);
        render_sprite(renderer, id, 3, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_translate(renderer, 90, 0);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_spider:
        rr_renderer_scale(renderer, 0.2);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.05f + M_PI / 4);
        rr_renderer_translate(renderer, 100, 0);
        rr_renderer_scale2(renderer, 1, -1);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.05f + 5 * M_PI / 12);
        rr_renderer_translate(renderer, 100, 0);
        rr_renderer_scale2(renderer, 1, -1);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.05f + 7 * M_PI / 12);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.05f + 3 * M_PI / 4);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.05f - M_PI / 4);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.05f - 5 * M_PI / 12);
        rr_renderer_translate(renderer, 100, 0);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * 0.05f - 7 * M_PI / 12);
        rr_renderer_translate(renderer, 100, 0);
        rr_renderer_scale2(renderer, 1, -1);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);
        rr_renderer_context_state_init(renderer, &state);
        rr_renderer_rotate(renderer, animation_tick * -0.05f - 3 * M_PI / 4);
        rr_renderer_translate(renderer, 100, 0);
        rr_renderer_scale2(renderer, 1, -1);
        render_sprite(renderer, id, 2, flags);
        rr_renderer_context_state_free(renderer, &state);

        // rr_renderer_translate(renderer, -120, 0);
        // render_sprite(renderer, id, 1, flags);
        rr_renderer_translate(renderer, 10, 0);
        render_sprite(renderer, id, 0, flags);
        break;
    case rr_mob_id_house_centipede:
        if (!(flags & 4))
        {
            rr_renderer_translate(renderer, 58.7, 0);
            render_sprite(renderer, id, 0, flags);
        }
        else
        {
            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_rotate(renderer, animation_tick * 0.1f + M_PI / 2);
            rr_renderer_translate(renderer, 55, 0);
            render_sprite(renderer, id, 2, flags);
            rr_renderer_context_state_free(renderer, &state);
            rr_renderer_context_state_init(renderer, &state);
            rr_renderer_rotate(renderer, animation_tick * 0.1f - M_PI / 2);
            rr_renderer_translate(renderer, 55, 0);
            rr_renderer_scale2(renderer, 1, -1);
            render_sprite(renderer, id, 2, flags);
            rr_renderer_context_state_free(renderer, &state);
            render_sprite(renderer, id, 1, flags);
        }
        break;
    }

    rr_renderer_context_state_free(renderer, &original_state);
}

static void friendly_mask(struct rr_renderer *renderer)
{
    rr_renderer_add_color_filter(renderer, 0xffffff45, 0.3);
}

void rr_renderer_mob_cache_init()
{
    rr_renderer_spritesheet_init(
        &mob_sprites[0], NULL, 336, 192, rr_triceratops_head_draw, 336, 192,
        rr_triceratops_body_draw, 240, 240, rr_triceratops_leg1_draw, 240, 240,
        rr_triceratops_leg2_draw, 336, 192, rr_triceratops_tail_draw, 0);

    rr_renderer_spritesheet_init(
        &mob_sprites[1], NULL, 240, 144, rr_t_rex_head_draw, 336, 192,
        rr_t_rex_body_draw, 240, 240, rr_t_rex_leg1_draw, 240, 240,
        rr_t_rex_leg2_draw, 336, 192, rr_t_rex_tail_draw, 0);

    rr_renderer_spritesheet_init(
        &friendly_mob_sprites[0], friendly_mask, 240, 144, rr_t_rex_head_draw,
        336, 192, rr_t_rex_body_draw, 240, 240, rr_t_rex_leg1_draw, 240, 240,
        rr_t_rex_leg2_draw, 336, 192, rr_t_rex_tail_draw, 0);

    rr_renderer_spritesheet_init(&mob_sprites[2], NULL, 672, 672, rr_fern_draw,
                                 0);

    rr_renderer_spritesheet_init(&mob_sprites[3], NULL, 384, 384, rr_tree_draw,
                                 0);

    rr_renderer_spritesheet_init(
        &mob_sprites[4], NULL, 336, 192, rr_pteranodon_body_draw, 288, 432,
        rr_pteranodon_wing1_draw, 288, 432, rr_pteranodon_wing2_draw, 0);

    rr_renderer_spritesheet_init(
        &mob_sprites[5], NULL, 240, 144, rr_dakotaraptor_head_draw, 336, 192,
        rr_dakotaraptor_body_draw, 240, 144, rr_dakotaraptor_wing1_draw, 240,
        144, rr_dakotaraptor_wing2_draw, 336, 192, rr_dakotaraptor_tail_draw,
        0);

    rr_renderer_spritesheet_init(&mob_sprites[6], NULL, 240, 144,
                                 rr_pachycephalosaurus_head_draw, 336, 192,
                                 rr_pachycephalosaurus_body_draw, 240, 240,
                                 rr_pachycephalosaurus_leg1_draw, 240, 240,
                                 rr_pachycephalosaurus_leg2_draw, 336, 192,
                                 rr_pachycephalosaurus_tail_draw, 0);

    rr_renderer_spritesheet_init(
        &mob_sprites[7], NULL, 240, 144, rr_ornithomimus_head_draw, 336, 192,
        rr_ornithomimus_body_draw, 240, 144, rr_ornithomimus_wing1_draw, 240,
        144, rr_ornithomimus_wing2_draw, 336, 192, rr_ornithomimus_tail_draw,
        0);

    rr_renderer_spritesheet_init(
        &mob_sprites[8], NULL, 144, 144, rr_ankylosaurus_head_draw, 336, 192,
        rr_ankylosaurus_body_draw, 336, 192, rr_ankylosaurus_tail_draw, 0);

    rr_renderer_spritesheet_init(&mob_sprites[9], NULL, 240, 144,
                                 rr_meteor_draw, 0);

    rr_renderer_spritesheet_init(&friendly_mob_sprites[1], friendly_mask,
                                 240, 144, rr_meteor_draw, 0);

    rr_renderer_spritesheet_init(
        &mob_sprites[10], NULL, 336, 192, rr_quetzalcoatlus_head_draw, 336, 192,
        rr_quetzalcoatlus_body_draw, 336, 192, rr_quetzalcoatlus_wing1_draw,
        336, 192, rr_quetzalcoatlus_wing2_draw, 0);

    rr_renderer_spritesheet_init(
        &mob_sprites[11], NULL, 240, 144, rr_edmontosaurus_head_draw, 339, 192,
        rr_edmontosaurus_body_draw, 240, 240, rr_edmontosaurus_leg1_draw, 240,
        240, rr_edmontosaurus_leg2_draw, 336, 192, rr_edmontosaurus_tail_draw,
        0);
    // garden
    rr_renderer_spritesheet_init(&mob_sprites[12], NULL, 192, 192,
                                 rr_ant_head_draw, 192, 192, rr_ant_thorax_draw,
                                 192, 192, rr_ant_abdomen_draw, 192, 192,
                                 rr_ant_leg_draw, 0);

    rr_renderer_spritesheet_init(
        &mob_sprites[13], NULL, 192, 192, rr_hornet_head_draw, 192, 192,
        rr_hornet_thorax_draw, 192, 192, rr_hornet_abdomen_draw, 192, 192,
        rr_hornet_leg_draw, 192, 192, rr_hornet_wing_draw, 0);

    rr_renderer_spritesheet_init(
        &mob_sprites[14], NULL, 192, 192, rr_dragonfly_head_draw, 192, 192,
        rr_dragonfly_thorax_draw, 192, 192, rr_dragonfly_abdomen_draw, 192, 192,
        rr_dragonfly_wing_draw, 0);

    rr_renderer_spritesheet_init(
        &mob_sprites[15], NULL, 192, 192, rr_honeybee_head_draw, 192, 192,
        rr_honeybee_thorax_draw, 192, 192, rr_honeybee_abdomen_draw, 192, 192,
        rr_honeybee_leg_draw, 192, 192, rr_honeybee_wing_draw, 0);

    rr_renderer_spritesheet_init(&mob_sprites[16], NULL, 384, 384,
                                 rr_beehive_draw, 0);

    rr_renderer_spritesheet_init(
        &mob_sprites[17], NULL, 240, 240, rr_spider_head_draw, 240, 240,
        rr_spider_abdomen_draw, 240, 240, rr_spider_leg_draw, 0);

    rr_renderer_spritesheet_init(&mob_sprites[18], NULL, 240, 240,
                                 rr_house_centipede_head_draw, 240, 240,
                                 rr_house_centipede_body_draw, 240, 240,
                                 rr_house_centipede_leg_draw, 0);
}