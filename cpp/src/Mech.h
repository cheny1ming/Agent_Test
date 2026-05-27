#ifndef MECH_H
#define MECH_H

#include <SDL2/SDL.h>

class Mech {
public:
    Mech(int x, int y, bool isPlayer1);
    ~Mech();
    
    void update(Mech* opponent);
    void draw(SDL_Renderer* renderer);
    void handleInput(const Uint8* keys);
    
    void attack();
    void jump();
    void takeDamage(int amount);
    
    int getHealth() const { return health; }
    void setHealth(int value) { health = value; }
    
    bool isPlayerOne() const { return isPlayer1; }
    
    int x, y;
    int width, height;
    
private:
    int health;
    int speed;
    bool facingRight;
    bool isAttacking;
    bool isDefending;
    int attackCooldown;
    int attackDamage;
    int attackRange;
    int attackDuration;
    int vy;
    bool isJumping;
    bool grounded;
    bool isPlayer1;
    int hurtFlash;
    
    void drawPixelMech(SDL_Renderer* renderer, int px);
    void drawAttack(SDL_Renderer* renderer);
    void checkAttackHit(Mech* opponent);
    bool isColliding(int boxX, int boxY, int boxW, int boxH, Mech* mech);
};

#endif // MECH_H
