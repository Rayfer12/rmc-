#include "Entity.h"
#include <cmath>

/* ================= PROJECTILE ================= */

Projectile::Projectile(Vector2 p, Vector2 d, float s, int dmg, bool r)
{
    pos = p;
    dir = d;
    speed = s;
    damage = dmg;
    room = r;

    // Falling projectiles are bigger (python-style)
    if (room)
        rec = { pos.x, pos.y, 30, 30 };
    else
        rec = { pos.x, pos.y, 20, 20 };
}

void Projectile::Update(float dt)
{
    pos.x += dir.x * speed * dt;
    pos.y += dir.y * speed * dt;
    rec.x = pos.x;
    rec.y = pos.y;
}

void Projectile::Draw()
{
    // EXACT python look: solid red squares
    if (room)
        DrawRectangleRec(rec, RED);
    else
        DrawRectangleRec(rec, WHITE);
}

/* ================= PLAYER ================= */

Player::Player(Vector2 start)
{
    pos = start;
    rec = { pos.x, pos.y, 32, 32 };

    aiPoints = {
        {40,40},{600,40},{1160,40},
        {1160,600},{600,600},{40,600}
    };
}

void Player::Shoot(Vector2 target)
{
    Vector2 d = { target.x - pos.x, target.y - pos.y };
    float len = sqrt(d.x * d.x + d.y * d.y);
    if (len == 0) return;
    d.x /= len; d.y /= len;

    bullets.emplace_back(pos, d, 600, 1);
}

void Player::Update(float dt, Vector2 bossPos)
{
    shootTimer += dt;

    if (IsKeyPressed(KEY_G))
        autoMode = !autoMode;

    if (!autoMode)
    {
        Vector2 v{ 0,0 };
        if (IsKeyDown(KEY_W)) v.y -= 1;
        if (IsKeyDown(KEY_S)) v.y += 1;
        if (IsKeyDown(KEY_A)) v.x -= 1;
        if (IsKeyDown(KEY_D)) v.x += 1;

        pos.x += v.x * speed * dt;
        pos.y += v.y * speed * dt;

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            Shoot(GetMousePosition());
    }
    else
    {
        Vector2 target = aiPoints[aiIndex];
        Vector2 d = { target.x - pos.x, target.y - pos.y };
        float len = sqrt(d.x * d.x + d.y * d.y);

        if (len < 5)
            aiIndex = (aiIndex + 1) % aiPoints.size();
        else
        {
            d.x /= len; d.y /= len;
            pos.x += d.x * speed * dt;
            pos.y += d.y * speed * dt;
        }

        if (shootTimer > 0.5f)
        {
            Shoot(bossPos);
            shootTimer = 0;
        }
    }

    for (auto& b : bullets)
        b.Update(dt);

    rec.x = pos.x;
    rec.y = pos.y;
}

void Player::Draw()
{
    DrawRectangleRec(rec, PURPLE);
    for (auto& b : bullets) b.Draw();
}

/* ================= BOSS ================= */

Boss::Boss(Vector2 start)
{
    pos = start;
    rec = { pos.x, pos.y, 50, 50 };
}

void Boss::ShootAtPlayer(Player& player)
{
    Vector2 d = { player.pos.x - pos.x, player.pos.y - pos.y };
    float len = sqrt(d.x * d.x + d.y * d.y);
    if (len == 0) return;
    d.x /= len; d.y /= len;

    bullets.emplace_back(pos, d, 400, 1);
}

void Boss::RoomAttack()
{
    patternFlip = !patternFlip;

    for (int i = 0; i < 24; i++)
    {
        // classic python gaps
        if ((i + (patternFlip ? 1 : 0)) % 3 == 0)
            continue;

        float x = 50.0f + i * 50.0f;
        bullets.emplace_back(Vector2{ x, 0 }, Vector2{ 0,1 }, 250, 1, true);
    }
}

void Boss::Update(float dt, Player& player)
{
    roomTimer += dt;
    shootTimer += dt;

    // follow player
    Vector2 d = { player.pos.x - pos.x, player.pos.y - pos.y };
    float len = sqrt(d.x * d.x + d.y * d.y);
    if (len != 0)
    {
        d.x /= len; d.y /= len;
        pos.x += d.x * speed * dt;
        pos.y += d.y * speed * dt;
    }

    // attacks
    if (shootTimer > 1.5f)
    {
        ShootAtPlayer(player);
        shootTimer = 0;
    }

    if (roomTimer > 5.0f)
    {
        RoomAttack();
        roomTimer = 0;
    }

    /* === PLAYER BULLETS → BOSS DAMAGE === */
    for (auto it = player.bullets.begin(); it != player.bullets.end(); )
    {
        if (CheckCollisionRecs(it->rec, rec))
        {
            health -= it->damage;
            it = player.bullets.erase(it);
        }
        else
            ++it;
    }

    /* === BOSS BULLETS → PLAYER DAMAGE === */
    for (auto it = bullets.begin(); it != bullets.end(); )
    {
        it->Update(dt);

        if (CheckCollisionRecs(it->rec, player.rec))
        {
            player.health -= it->damage;
            it = bullets.erase(it);
        }
        else if (it->pos.y > 700 || it->pos.x < -50 || it->pos.x > 1250)
            it = bullets.erase(it);
        else
            ++it;
    }

    rec.x = pos.x;
    rec.y = pos.y;
}

void Boss::Draw()
{
    DrawRectangleRec(rec, MAROON);
    for (auto& b : bullets) b.Draw();
}
