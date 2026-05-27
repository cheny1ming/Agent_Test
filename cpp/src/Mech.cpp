#include "Mech.h"
#include <cmath>

extern const int SCREEN_WIDTH = 800;
extern const int SCREEN_HEIGHT = 600;

Mech::Mech(int xPos, int yPos, bool isPlayer1Flag) 
    : x(xPos), y(yPos), width(60), height(80), health(100), speed(5), 
      facingRight(isPlayer1Flag), isAttacking(false), isDefending(false),
      attackCooldown(0), attackDamage(15), attackRange(80), attackDuration(0),
      vy(0), isJumping(false), grounded(true), isPlayer1(isPlayer1Flag),
      hurtFlash(0) {}

Mech::~Mech() {}

void Mech::update(Mech* opponent) {
    if (attackCooldown > 0) attackCooldown--;
    if (attackDuration > 0) {
        attackDuration--;
        if (attackDuration == 0) isAttacking = false;
    }
    if (hurtFlash > 0) hurtFlash--;

    vy += 0.8;
    y += vy;

    int groundY = SCREEN_HEIGHT - 100 - height;
    if (y >= groundY) {
        y = groundY;
        vy = 0;
        grounded = true;
        isJumping = false;
    }

    if (x < 0) x = 0;
    if (x > SCREEN_WIDTH - width) x = SCREEN_WIDTH - width;

    if (isAttacking && attackDuration == 15) {
        checkAttackHit(opponent);
    }
}

void Mech::handleInput(const Uint8* keys) {
    if (isPlayer1) {
        if (keys[SDL_SCANCODE_A]) {
            x -= speed;
            facingRight = false;
        }
        if (keys[SDL_SCANCODE_D]) {
            x += speed;
            facingRight = true;
        }
        if (keys[SDL_SCANCODE_W]) {
            jump();
        }
        isDefending = keys[SDL_SCANCODE_S];
    } else {
        if (keys[SDL_SCANCODE_LEFT]) {
            x -= speed;
            facingRight = false;
        }
        if (keys[SDL_SCANCODE_RIGHT]) {
            x += speed;
            facingRight = true;
        }
        if (keys[SDL_SCANCODE_UP]) {
            jump();
        }
        isDefending = keys[SDL_SCANCODE_DOWN];
    }
}

void Mech::attack() {
    if (attackCooldown == 0 && !isDefending) {
        isAttacking = true;
        attackDuration = 20;
        attackCooldown = 40;
    }
}

void Mech::jump() {
    if (grounded && !isJumping) {
        vy = -15;
        grounded = false;
        isJumping = true;
    }
}

void Mech::takeDamage(int amount) {
    health -= amount;
    hurtFlash = 20;
    if (health < 0) health = 0;
}

void Mech::draw(SDL_Renderer* renderer) {
    if (hurtFlash > 0) {
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        double alpha = 128 + sin(SDL_GetTicks() * 0.05) * 60;
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, static_cast<Uint8>(alpha));
    }

    int px = 4;
    
    if (!facingRight) {
        float oldScaleX, oldScaleY;
        SDL_RenderGetScale(renderer, &oldScaleX, &oldScaleY);
        SDL_RenderSetScale(renderer, -1.0f, 1.0f);
        drawPixelMech(renderer, px);
        SDL_RenderSetScale(renderer, oldScaleX, oldScaleY);
    } else {
        drawPixelMech(renderer, px);
    }

    if (isDefending) {
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        if (isPlayer1) {
            SDL_SetRenderDrawColor(renderer, 0, 170, 255, 100);
        } else {
            SDL_SetRenderDrawColor(renderer, 255, 68, 68, 100);
        }
        SDL_Rect shieldRect = {x - 10, y - 10, width + 20, height + 20};
        SDL_RenderFillRect(renderer, &shieldRect);
    }

    if (isAttacking) {
        drawAttack(renderer);
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}

void Mech::drawPixelMech(SDL_Renderer* renderer, int px) {
    if (isPlayer1) {
        SDL_SetRenderDrawColor(renderer, 0, 170, 255, 255);
        SDL_Rect head = {x + 8*px, y + 3*px, 10*px, 12*px};
        SDL_RenderFillRect(renderer, &head);
        
        SDL_SetRenderDrawColor(renderer, 0, 102, 170, 255);
        SDL_Rect headDark = {x + 9*px, y + 3*px, 8*px, 4*px};
        SDL_RenderFillRect(renderer, &headDark);
        
        SDL_SetRenderDrawColor(renderer, 102, 221, 255, 255);
        SDL_Rect eye = {x + 9*px, y + 4*px, 2*px, 2*px};
        SDL_RenderFillRect(renderer, &eye);
        
        SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
        SDL_Rect visor = {x + 12*px, y + 5*px, 4*px, 2*px};
        SDL_RenderFillRect(renderer, &visor);
        
        SDL_SetRenderDrawColor(renderer, 0, 170, 255, 255);
        SDL_Rect body = {x + 6*px, y + 15*px, 14*px, 16*px};
        SDL_RenderFillRect(renderer, &body);
        
        SDL_SetRenderDrawColor(renderer, 0, 102, 170, 255);
        SDL_Rect bodyTop = {x + 7*px, y + 16*px, 12*px, 4*px};
        SDL_Rect bodyBottom = {x + 7*px, y + 25*px, 12*px, 4*px};
        SDL_RenderFillRect(renderer, &bodyTop);
        SDL_RenderFillRect(renderer, &bodyBottom);
        
        SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
        SDL_Rect core = {x + 10*px, y + 20*px, 6*px, 3*px};
        SDL_RenderFillRect(renderer, &core);
        
        SDL_SetRenderDrawColor(renderer, 0, 170, 255, 255);
        SDL_Rect armLeft = {x + 1*px, y + 16*px, 5*px, 12*px};
        SDL_Rect armRight = {x + 20*px, y + 16*px, 5*px, 12*px};
        SDL_RenderFillRect(renderer, &armLeft);
        SDL_RenderFillRect(renderer, &armRight);
        
        SDL_SetRenderDrawColor(renderer, 0, 102, 170, 255);
        SDL_Rect armLeftTop = {x + 1*px, y + 17*px, 5*px, 2*px};
        SDL_Rect armRightTop = {x + 20*px, y + 17*px, 5*px, 2*px};
        SDL_RenderFillRect(renderer, &armLeftTop);
        SDL_RenderFillRect(renderer, &armRightTop);
        
        SDL_SetRenderDrawColor(renderer, 0, 170, 255, 255);
        SDL_Rect legLeft = {x + 7*px, y + 31*px, 5*px, 14*px};
        SDL_Rect legRight = {x + 14*px, y + 31*px, 5*px, 14*px};
        SDL_RenderFillRect(renderer, &legLeft);
        SDL_RenderFillRect(renderer, &legRight);
        
        SDL_SetRenderDrawColor(renderer, 0, 102, 170, 255);
        SDL_Rect legLeftFoot = {x + 7*px, y + 41*px, 5*px, 4*px};
        SDL_Rect legRightFoot = {x + 14*px, y + 41*px, 5*px, 4*px};
        SDL_RenderFillRect(renderer, &legLeftFoot);
        SDL_RenderFillRect(renderer, &legRightFoot);
        
        SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
        SDL_Rect antenna = {x + 11*px, y + 1*px, 4*px, 3*px};
        SDL_RenderFillRect(renderer, &antenna);
    } else {
        SDL_SetRenderDrawColor(renderer, 255, 68, 68, 255);
        SDL_Rect head = {x + 8*px, y + 3*px, 10*px, 12*px};
        SDL_RenderFillRect(renderer, &head);
        
        SDL_SetRenderDrawColor(renderer, 170, 34, 34, 255);
        SDL_Rect headDark = {x + 9*px, y + 3*px, 8*px, 4*px};
        SDL_RenderFillRect(renderer, &headDark);
        
        SDL_SetRenderDrawColor(renderer, 255, 136, 136, 255);
        SDL_Rect eye = {x + 9*px, y + 4*px, 2*px, 2*px};
        SDL_RenderFillRect(renderer, &eye);
        
        SDL_SetRenderDrawColor(renderer, 255, 170, 0, 255);
        SDL_Rect visor = {x + 12*px, y + 5*px, 4*px, 2*px};
        SDL_RenderFillRect(renderer, &visor);
        
        SDL_SetRenderDrawColor(renderer, 255, 68, 68, 255);
        SDL_Rect body = {x + 6*px, y + 15*px, 14*px, 16*px};
        SDL_RenderFillRect(renderer, &body);
        
        SDL_SetRenderDrawColor(renderer, 170, 34, 34, 255);
        SDL_Rect bodyTop = {x + 7*px, y + 16*px, 12*px, 4*px};
        SDL_Rect bodyBottom = {x + 7*px, y + 25*px, 12*px, 4*px};
        SDL_RenderFillRect(renderer, &bodyTop);
        SDL_RenderFillRect(renderer, &bodyBottom);
        
        SDL_SetRenderDrawColor(renderer, 255, 170, 0, 255);
        SDL_Rect core = {x + 10*px, y + 20*px, 6*px, 3*px};
        SDL_RenderFillRect(renderer, &core);
        
        SDL_SetRenderDrawColor(renderer, 255, 68, 68, 255);
        SDL_Rect armLeft = {x + 1*px, y + 16*px, 5*px, 12*px};
        SDL_Rect armRight = {x + 20*px, y + 16*px, 5*px, 12*px};
        SDL_RenderFillRect(renderer, &armLeft);
        SDL_RenderFillRect(renderer, &armRight);
        
        SDL_SetRenderDrawColor(renderer, 170, 34, 34, 255);
        SDL_Rect armLeftTop = {x + 1*px, y + 17*px, 5*px, 2*px};
        SDL_Rect armRightTop = {x + 20*px, y + 17*px, 5*px, 2*px};
        SDL_RenderFillRect(renderer, &armLeftTop);
        SDL_RenderFillRect(renderer, &armRightTop);
        
        SDL_SetRenderDrawColor(renderer, 255, 68, 68, 255);
        SDL_Rect legLeft = {x + 7*px, y + 31*px, 5*px, 14*px};
        SDL_Rect legRight = {x + 14*px, y + 31*px, 5*px, 14*px};
        SDL_RenderFillRect(renderer, &legLeft);
        SDL_RenderFillRect(renderer, &legRight);
        
        SDL_SetRenderDrawColor(renderer, 170, 34, 34, 255);
        SDL_Rect legLeftFoot = {x + 7*px, y + 41*px, 5*px, 4*px};
        SDL_Rect legRightFoot = {x + 14*px, y + 41*px, 5*px, 4*px};
        SDL_RenderFillRect(renderer, &legLeftFoot);
        SDL_RenderFillRect(renderer, &legRightFoot);
        
        SDL_SetRenderDrawColor(renderer, 255, 170, 0, 255);
        SDL_Rect antenna = {x + 11*px, y + 1*px, 4*px, 3*px};
        SDL_RenderFillRect(renderer, &antenna);
    }
}

void Mech::drawAttack(SDL_Renderer* renderer) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    
    if (isPlayer1) {
        SDL_SetRenderDrawColor(renderer, 0, 255, 255, 180);
    } else {
        SDL_SetRenderDrawColor(renderer, 255, 170, 0, 180);
    }
    
    int attackX = facingRight ? x + width : x - attackRange;
    
    for (int i = 0; i < 3; i++) {
        int effectY = y + 20 + static_cast<int>(sin(SDL_GetTicks() * 0.02 + i) * 5);
        SDL_Rect effectRect = {attackX + i * 20, effectY, 15, 40};
        SDL_RenderFillRect(renderer, &effectRect);
    }
    
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}

void Mech::checkAttackHit(Mech* opponent) {
    int attackX = facingRight ? x + width : x - attackRange;
    
    if (isColliding(attackX, y, attackRange, height, opponent)) {
        if (opponent->isDefending) {
            opponent->takeDamage(attackDamage / 3);
        } else {
            opponent->takeDamage(attackDamage);
        }
    }
}

bool Mech::isColliding(int boxX, int boxY, int boxW, int boxH, Mech* mech) {
    return boxX < mech->x + mech->width &&
           boxX + boxW > mech->x &&
           boxY < mech->y + mech->height &&
           boxY + boxH > mech->y;
}
