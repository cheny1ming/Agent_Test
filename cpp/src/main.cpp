#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <string>
#include "Mech.h"

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const char* WINDOW_TITLE = "像素机甲对战 - Pixel Mech Battle";

TTF_Font* gFont = nullptr;

void drawBackground(SDL_Renderer* renderer);
void drawHealthBars(SDL_Renderer* renderer, Mech* player1, Mech* player2);
void drawText(SDL_Renderer* renderer, const std::string& text, int x, int y, 
              SDL_Color color, int fontSize);
void drawWinner(SDL_Renderer* renderer, const std::string& winner);
void resetGame(Mech*& player1, Mech*& player2);

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL 初始化失败！错误: " << SDL_GetError() << std::endl;
        return 1;
    }

    if (TTF_Init() == -1) {
        std::cerr << "TTF 初始化失败！错误: " << TTF_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        WINDOW_TITLE,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        std::cerr << "窗口创建失败！错误: " << SDL_GetError() << std::endl;
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!renderer) {
        std::cerr << "渲染器创建失败！错误: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    gFont = TTF_OpenFont("/System/Library/Fonts/Monaco.dfont", 24);
    if (!gFont) {
        std::cerr << "字体加载失败！错误: " << TTF_GetError() << std::endl;
        gFont = TTF_OpenFont("/Library/Fonts/Courier New.ttf", 24);
        if (!gFont) {
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            TTF_Quit();
            SDL_Quit();
            return 1;
        }
    }

    Mech* player1 = new Mech(100, SCREEN_HEIGHT - 180, true);
    Mech* player2 = new Mech(640, SCREEN_HEIGHT - 180, false);
    
    bool running = true;
    bool gameOver = false;
    std::string winner = "";
    SDL_Event event;
    const Uint8* keys = SDL_GetKeyboardState(nullptr);

    while (running) {
        while (SDL_PollEvent(&event) != 0) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_r) {
                    resetGame(player1, player2);
                    gameOver = false;
                    winner = "";
                }
                if (!gameOver) {
                    if (event.key.keysym.sym == SDLK_SPACE) {
                        player1->attack();
                    }
                    if (event.key.keysym.sym == SDLK_RETURN) {
                        player2->attack();
                    }
                }
            }
        }

        if (!gameOver) {
            player1->handleInput(keys);
            player2->handleInput(keys);
            player1->update(player2);
            player2->update(player1);

            if (player1->getHealth() <= 0) {
                gameOver = true;
                winner = "玩家2";
            } else if (player2->getHealth() <= 0) {
                gameOver = true;
                winner = "玩家1";
            }
        }

        SDL_SetRenderDrawColor(renderer, 10, 10, 15, 255);
        SDL_RenderClear(renderer);

        drawBackground(renderer);
        player1->draw(renderer);
        player2->draw(renderer);
        drawHealthBars(renderer, player1, player2);

        if (gameOver) {
            drawWinner(renderer, winner);
        }

        SDL_RenderPresent(renderer);
    }

    delete player1;
    delete player2;
    TTF_CloseFont(gFont);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();

    return 0;
}

void drawBackground(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 10, 10, 21, 255);
    SDL_Rect topRect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT / 2};
    SDL_RenderFillRect(renderer, &topRect);
    
    SDL_SetRenderDrawColor(renderer, 26, 26, 46, 255);
    SDL_Rect bottomRect = {0, SCREEN_HEIGHT / 2, SCREEN_WIDTH, SCREEN_HEIGHT / 2};
    SDL_RenderFillRect(renderer, &bottomRect);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    for (int i = 0; i < 50; i++) {
        int x = (i * 123) % SCREEN_WIDTH;
        int y = (i * 45) % (SCREEN_HEIGHT - 200);
        int size = (i % 3) + 1;
        SDL_Rect star = {x, y, size, size};
        SDL_RenderFillRect(renderer, &star);
    }

    SDL_SetRenderDrawColor(renderer, 15, 15, 35, 255);
    SDL_Rect ground = {0, SCREEN_HEIGHT - 100, SCREEN_WIDTH, 100};
    SDL_RenderFillRect(renderer, &ground);

    SDL_SetRenderDrawColor(renderer, 26, 26, 58, 255);
    for (int i = 0; i < SCREEN_WIDTH; i += 40) {
        SDL_Rect line = {i, SCREEN_HEIGHT - 100, 20, 4};
        SDL_RenderFillRect(renderer, &line);
    }

    SDL_SetRenderDrawColor(renderer, 42, 42, 74, 255);
    SDL_RenderDrawRect(renderer, &ground);
}

void drawHealthBars(SDL_Renderer* renderer, Mech* player1, Mech* player2) {
    const int barWidth = 200;
    const int barHeight = 20;
    const int padding = 30;

    SDL_SetRenderDrawColor(renderer, 51, 51, 51, 255);
    SDL_Rect p1Bg = {padding, padding, barWidth, barHeight};
    SDL_RenderFillRect(renderer, &p1Bg);
    
    int p1HealthWidth = (player1->getHealth() * barWidth) / 100;
    SDL_SetRenderDrawColor(renderer, 0, 170, 255, 255);
    SDL_Rect p1Health = {padding, padding, p1HealthWidth, barHeight};
    SDL_RenderFillRect(renderer, &p1Health);
    
    SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &p1Bg);
    
    SDL_Color p1Color = {0, 255, 255, 255};
    drawText(renderer, "玩家1", padding, padding - 25, p1Color, 18);

    int p2X = SCREEN_WIDTH - padding - barWidth;
    SDL_SetRenderDrawColor(renderer, 51, 51, 51, 255);
    SDL_Rect p2Bg = {p2X, padding, barWidth, barHeight};
    SDL_RenderFillRect(renderer, &p2Bg);
    
    int p2HealthWidth = (player2->getHealth() * barWidth) / 100;
    SDL_SetRenderDrawColor(renderer, 255, 68, 68, 255);
    SDL_Rect p2Health = {p2X, padding, p2HealthWidth, barHeight};
    SDL_RenderFillRect(renderer, &p2Health);
    
    SDL_SetRenderDrawColor(renderer, 255, 102, 102, 255);
    SDL_RenderDrawRect(renderer, &p2Bg);
    
    SDL_Color p2Color = {255, 102, 102, 255};
    std::string p2Text = "玩家2";
    int textWidth = 0;
    TTF_SizeText(gFont, p2Text.c_str(), &textWidth, nullptr);
    drawText(renderer, p2Text, SCREEN_WIDTH - padding - textWidth, padding - 25, p2Color, 18);
}

void drawText(SDL_Renderer* renderer, const std::string& text, int x, int y, 
              SDL_Color color, int fontSize) {
    if (!gFont) return;
    
    SDL_Surface* surface = TTF_RenderText_Solid(gFont, text.c_str(), color);
    if (!surface) return;
    
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture) {
        SDL_FreeSurface(surface);
        return;
    }
    
    SDL_Rect destRect = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, nullptr, &destRect);
    
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

void drawWinner(SDL_Renderer* renderer, const std::string& winner) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
    SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(renderer, &overlay);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

    std::string winnerText = winner + " 获胜！";
    SDL_Color winColor = (winner == "玩家1") ? 
        SDL_Color{0, 255, 255, 255} : SDL_Color{255, 102, 102, 255};
    
    int textWidth = 0;
    TTF_SizeText(gFont, winnerText.c_str(), &textWidth, nullptr);
    drawText(renderer, winnerText, (SCREEN_WIDTH - textWidth) / 2, SCREEN_HEIGHT / 2 - 30, winColor, 48);
    
    std::string restartText = "按 R 键重新开始";
    SDL_Color whiteColor = {255, 255, 255, 255};
    TTF_SizeText(gFont, restartText.c_str(), &textWidth, nullptr);
    drawText(renderer, restartText, (SCREEN_WIDTH - textWidth) / 2, SCREEN_HEIGHT / 2 + 30, whiteColor, 24);
}

void resetGame(Mech*& player1, Mech*& player2) {
    delete player1;
    delete player2;
    player1 = new Mech(100, SCREEN_HEIGHT - 180, true);
    player2 = new Mech(640, SCREEN_HEIGHT - 180, false);
}
