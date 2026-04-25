#include "raylib.h"
#include "raymath.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

typedef struct  s_player
{
    Texture2D       *texture;
    Rectangle       hitbox;
    float           vel_x;
    float           vel_y;
    float           speed;
    float           max_speed;
    float           air_friction;
    float           gravity;
    float           jump_force;
    unsigned int    max_jump_frames;
    unsigned int    jump_frames;
    bool            is_jumping;
    bool            is_on_floor;
}   t_player;

typedef struct  s_platform
{
    Rectangle   rec;
    Color       col;
}   t_platform;

void    ft_init_player(t_player *player, double pos_x, double pos_y, Texture2D *texture)
{
    player->vel_x = 0.0f;
    player->vel_y = 0.0f;
    player->hitbox.width = 50.0f;
    player->hitbox.height = 60.0f;
    player->hitbox.x = pos_x;
    player->hitbox.y = pos_y;
    player->speed = 6.0f;
    player->max_speed = 60.0f;
    player->air_friction = 1.8f;
    player->gravity = 1.9f;
    player->jump_force = 10.0f;
    player->is_on_floor = false;
    player->max_jump_frames = 10;
    player->jump_frames = 0;
    player->is_jumping = false;
    player->texture = texture;
}

t_platform  *ft_check_player_collide_platforms(t_player *player, t_platform *platforms, unsigned int nb_platforms)
{
    unsigned int    i;

    i = 0;
    while (i < nb_platforms)
    {
        if (CheckCollisionRecs(player->hitbox, platforms[i].rec) == true)
            return (&platforms[i]);
        i++;
    }
    return (NULL);
}

void    ft_draw_player(t_player *player)
{
    //DrawRectangleRec(player->hitbox, BLUE);
    if (player->vel_x > 0.0f)
    {
    DrawTexturePro(*player->texture, (Rectangle){0, 0, 100, 100},
            player->hitbox, (Vector2){0}, 0.0f, WHITE);
    }
    else
    {
    DrawTexturePro(*player->texture, (Rectangle){100, 0, 100, 100},
            player->hitbox, (Vector2){0}, 0.0f, WHITE);
    }
}

void    ft_update_player(t_player *player, t_platform *platforms, unsigned int nb_platforms)
{
    if (IsKeyDown(KEY_D))
        player->vel_x += player->speed;
    if (IsKeyDown(KEY_A))
        player->vel_x -= player->speed;

    player->vel_x /= player->air_friction;

    if (player->vel_x > player->max_speed)
        player->vel_x = player->max_speed;
    if (player->vel_x < 0.0f - player->max_speed)
        player->vel_x = 0.0f - player->max_speed;

    player->hitbox.x += player->vel_x;

    t_platform *plat_coll = ft_check_player_collide_platforms(player, platforms, nb_platforms);
    if (plat_coll)
    {
        if (player->vel_x > 0.0f)
            player->hitbox.x = plat_coll->rec.x - player->hitbox.width;
        else
            player->hitbox.x = plat_coll->rec.x + plat_coll->rec.width;
        player->vel_x = 0.0f;
    }

    player->vel_y += player->gravity;
    if (IsKeyPressed(KEY_SPACE) && player->is_on_floor == true)
    {
        player->is_jumping = true;
        player->jump_frames = 0;
    }
    if (player->is_jumping == true)
    {
        if (IsKeyDown(KEY_SPACE))
        {
            player->vel_y = 0.0f - player->jump_force;
            player->jump_frames++;
            if (player->jump_frames > player->max_jump_frames)
                player->is_jumping = false;
        }
        else
            player->is_jumping = false;
    }

    player->hitbox.y += player->vel_y;

    plat_coll = ft_check_player_collide_platforms(player, platforms, nb_platforms);
    player->is_on_floor = false;
    if (plat_coll)
    {
        if (player->vel_y > 0.0f)
        {
            player->hitbox.y = plat_coll->rec.y - player->hitbox.height;
            player->is_on_floor = true;
        }
        else
        {
            player->hitbox.y = plat_coll->rec.y + plat_coll->rec.height;
            player->is_jumping = false;
        }
        player->vel_y = 0.0f;
    }
}

void    ft_init_platform(t_platform *plat, float x, float y, float width, float height, Color col)
{
    plat->rec.x = x;
    plat->rec.y = y;
    plat->rec.width = width;
    plat->rec.height = height;
    plat->col = col;
}

void    ft_draw_all_platforms(t_platform *platforms, unsigned int nb_platforms)
{
    unsigned int    i;

    i = 0;
    while (i < nb_platforms)
    {
        DrawRectangleRec(platforms[i].rec, platforms[i].col);
        i++;
    }
}

int main(void)
{
    InitWindow(1280, 720, "Bad Jam 2");
    SetTargetFPS(60);

    Texture2D   Player_texture = LoadTexture("res/voleur.png");

    t_player    Player;
    ft_init_player(&Player, 350.0f, 350.0f, &Player_texture);

    unsigned int    nb_platforms = 4;
    t_platform      platforms[nb_platforms];

    ft_init_platform(&platforms[0], 100.0f, 450.0f, 950.0f, 200.0f, GREEN);
    ft_init_platform(&platforms[1], 600.0f, 300.0f, 300.0f, 150.0f, YELLOW);
    ft_init_platform(&platforms[2], 550.0f, 350.0f, 50.0f, 20.0f, GREEN);
    ft_init_platform(&platforms[3], 900.0f, 350.0f, 50.0f, 20.0f, GREEN);

    Camera2D camera = { 0 };
    camera.target = (Vector2){ Player.hitbox.x + (Player.hitbox.width / 2), Player.hitbox.y + (Player.hitbox.height / 2)};
    camera.offset = (Vector2){1280 / 2, 720 / 2};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    while (!WindowShouldClose())
    {
        ft_update_player(&Player, platforms, nb_platforms);
        camera.target = (Vector2){ Player.hitbox.x - Player.hitbox.width / 2, Player.hitbox.y - Player.hitbox.height / 2};

        BeginDrawing();
        BeginMode2D(camera);
            ClearBackground(DARKGRAY);
            ft_draw_all_platforms(platforms, nb_platforms);
            ft_draw_player(&Player);
        EndMode2D();
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
