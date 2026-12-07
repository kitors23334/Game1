#pragma once
#include <SFML/Graphics.hpp>
#include "GameObject.h"
#include "Constants.h"
#include "Math.h"
#include <algorithm>
#include <cmath>


class GameObject
{
protected:

public:

};

class Ball : public GameObject {
public:
    sf::Vector2f position;
    sf::Vector2f velocity;
    float ballSpeedX = 1.2f * 250;
    float ballSpeedY = 1.1f * 250;
    float BallRadius = 15.f;
    sf::CircleShape BallOb;
};

struct Game;
void InitBall(Ball& ball, const Game& game);
void DrawBall(Ball& ball, sf::RenderWindow& window);

class Brick : public GameObject {
public:
    Position2D position;
    sf::RectangleShape BrickOb;
    bool isActive = true;

    int hitPoints = 1;
    int hitCount = 0;

    void DrawBrick(Brick& brick, sf::RenderWindow& window) {
        brick.BrickOb.setPosition(brick.position.x, brick.position.y);
        window.draw(brick.BrickOb);
    }
    bool HandleBallBrickBounce(Ball& ball, Brick& brick) {
        if (!brick.isActive) return false;

        float cx = brick.position.x;
        float cy = brick.position.y;
        float cw = brick.BrickOb.getSize().x;
        float ch = brick.BrickOb.getSize().y;

        float closestX = std::max(cx - cw / 2.f, std::min(ball.position.x, cx + cw / 2.f));
        float closestY = std::max(cy - ch / 2.f, std::min(ball.position.y, cy + ch / 2.f));

        float dx = ball.position.x - closestX;
        float dy = ball.position.y - closestY;

        float distSq = dx * dx + dy * dy;
        float radius = ball.BallRadius;

        // Если нет столкновения
        if (distSq > radius * radius) {
            return false;
        }

        if (brick.hitCount > 0 && distSq < 0.1f) {
            return false;
        }

        brick.hitCount++;
        score += 1;

        if (std::abs(dx) < std::abs(dy)) {
            // сверху снизу
            ball.ballSpeedY *= -1.f;
            if (ball.position.y < cy)
                ball.position.y = closestY - radius;
            else
                ball.position.y = closestY + radius;
        }
        else {
            // слева справа
            ball.ballSpeedX *= -1.f;
            if (ball.position.x < cx)
                ball.position.x = closestX - radius;
            else
                ball.position.x = closestX + radius;
        }

        return (brick.hitCount >= brick.hitPoints);
    }
};

class DurableBrick : public Brick {
public:
    Position2D position;
    sf::RectangleShape DurableBrickOb;
    bool isActive = true;

    int hitPoints = 3;
    int hitCount = 0;

    void DrawDurableBrick(DurableBrick& durablebrick, sf::RenderWindow& window) {
        durablebrick.DurableBrickOb.setPosition(durablebrick.position.x, durablebrick.position.y);
        window.draw(durablebrick.DurableBrickOb);
    }
    bool HandleBallDurableBrickBounce(Ball& ball, DurableBrick& durablebrick) {
        if (!durablebrick.isActive) return false;

        float scx = durablebrick.position.x;
        float scy = durablebrick.position.y;
        float scw = durablebrick.DurableBrickOb.getSize().x;
        float sch = durablebrick.DurableBrickOb.getSize().y;

        float closestX = std::max(scx - scw / 2.f, std::min(ball.position.x, scx + scw / 2.f));
        float closestY = std::max(scy - sch / 2.f, std::min(ball.position.y, scy + sch / 2.f));

        float sdx = ball.position.x - closestX;
        float sdy = ball.position.y - closestY;

        float distSq = sdx * sdx + sdy * sdy;
        float radius = ball.BallRadius;

        // Если нет столкновения
        if (distSq > radius * radius) {
            return false;
        }

        if (durablebrick.hitCount > 0 && distSq < 0.1f) {
            return false;
        }

        durablebrick.hitCount++;
        score += 1;

        if (std::abs(sdx) < std::abs(sdy)) {
            // сверху снизу
            ball.ballSpeedY *= -1.f;
            if (ball.position.y < scy)
                ball.position.y = closestY - radius;
            else
                ball.position.y = closestY + radius;
        }
        else {
            // слева справа
            ball.ballSpeedX *= -1.f;
            if (ball.position.x < scx)
                ball.position.x = closestX - radius;
            else
                ball.position.x = closestX + radius;
        }

        return (durablebrick.hitCount >= durablebrick.hitPoints);
    }
};

struct Game;
void InitBall(Ball& ball, const Game& game);
void DrawBall(Ball& ball, sf::RenderWindow& window);

void UpdateColor(Brick& brick);
void DurableUpdateColor(DurableBrick& durablebrick);

void InitBrick(Brick& brick, Game& game);
void InitDurableBrick(DurableBrick& durablebrick, Game& game);

void InitDurableBrick(DurableBrick& durablebrick, Game& game);
