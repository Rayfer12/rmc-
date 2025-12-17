#pragma once
#include "raylib.h"
#include <vector>

struct Projectile
{
    Vector2 pos;
    Vector2 dir;
    float speed;
    bool room;
    int damage;
    Rectangle rec;

    Projectile(Vector2 p, Vector2 d, float s, int dmg, bool r = false);
    void Update(float dt);
    void Draw();
};

struct Player
{
    Vector2 pos;
    Rectangle rec;
    float speed = 300;
    int health = 6;
    bool autoMode = false;
    float shootTimer = 0;

    int aiIndex = 0;
    std::vector<Vector2> aiPoints;
    std::vector<Projectile> bullets;

    Player(Vector2 start);
    void Update(float dt, Vector2 bossPos);
    void Shoot(Vector2 target);
    void Draw();
};

struct Boss
{
    Vector2 pos;
    Rectangle rec;
    float speed = 100;
    int health = 15;   

    float roomTimer = 0;
    float shootTimer = 0;
    bool patternFlip = false;

    std::vector<Projectile> bullets;

    Boss(Vector2 start);
    void Update(float dt, Player& player);
    void ShootAtPlayer(Player& player);
    void RoomAttack();
    void Draw();
};
