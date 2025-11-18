//---------------------------------------------------------------------------------------
// Arquivo main.cpp
// Projeto: Jogo simples de corrida e salto com cavalo usando Raylib
//---------------------------------------------------------------------------------------


//--------------------------------------------------------------------------------------
// Descrição: Este é um jogo 2D simples feito com a biblioteca raylib. O jogador controla
// um cavalo que corre continuamente, desviando de obstáculos e
// coletando feno (hay) para ganhar vidas. O jogo possui três estados: tela de
// título (início), jogando e game over. Obstáculos se movem da direita para a
// esquerda; quando o cavalo passa por um obstáculo, o score aumenta. Colidir
// com um obstáculo reduz vidas e ativa um curto período de invencibilidade.
// O objetivo é sobreviver e acumular pontos até vencer (condição de vitória
// está dentro do objeto Score).

// Controles básicos:
//- ENTER ou SPACE: inicia o jogo a partir da tela de título
//- R: voltar ao menu (após game over)
//---------------------------------------------------------------------------------------

#include "raylib.h"                 
#include "player.hpp"               
#include "obstacle.hpp"            
#include "score.hpp"                
#include "hay.hpp"                  
#include <cmath>                    
#include <cstdlib>                 

// Game states
// Define os três estados principais do jogo:
// 1. Tela inicial
// 2. Jogando
// 3. Game Over
enum GameState { STATE_TITLE, STATE_PLAYING, STATE_GAMEOVER };

// Função auxiliar para desenhar uma textura no tamanho natural,
// ajustando escala se for maior que a tela.
static void DrawTextureAtNaturalSize(Texture2D tex, int screenW, int screenH) {
    if (tex.id == 0) return;

    float texW = (float)tex.width;  
    float texH = (float)tex.height;  

    float scale = 1.0f;         

    // Se a imagem for maior que a tela, reduzir a escala proporcionalmente
    if (texW > screenW || texH > screenH) {
        float sx = (float)screenW / texW;  
        float sy = (float)screenH / texH; 
        scale = (sx < sy) ? sx : sy;       
    }

    // Define área da textura e destino já escalado
    Rectangle src = { 0.0f, 0.0f, texW, texH };
    Rectangle dst = {
        (float)(screenW/2) - (texW*scale)/2.0f, 
        (float)(screenH/2) - (texH*scale)/2.0f, 
        texW * scale,
        texH * scale
    };

    Vector2 origin = { 0.0f, 0.0f };

    DrawTexturePro(tex, src, dst, origin, 0.0f, WHITE);
}

// Desenha o cenário colorido fofinho
static void DrawCuteBackground(int screenW, int screenH) {
    ClearBackground((Color){190, 230, 255, 255}); 

    // Sol
    DrawCircle(screenW - 100, 80, 44, (Color){255, 235, 125, 255});
    DrawCircleLines(screenW - 100, 80, 44, (Color){255, 220, 80, 100});

    // Montanhas e chão
    DrawCircle(-100, screenH - 40, 260, (Color){200, 255, 200, 255});
    DrawCircle(screenW/2, screenH + 80, 360, (Color){170, 240, 170, 255});
    DrawCircle(screenW + 200, screenH - 20, 300, (Color){185, 245, 185, 255});
    DrawRectangle(0, screenH - 120, screenW, 120, (Color){150, 220, 150, 255});

    // Pequena função para desenhar nuvens
    auto drawCloud = [&](int cx, int cy, float scale){
        DrawCircle(cx, cy, 18*scale, WHITE);
        DrawCircle(cx+18*scale, cy-6*scale, 22*scale, WHITE);
        DrawCircle(cx+36*scale, cy, 18*scale, WHITE);
        DrawRectangle(cx - 18*scale, cy, 36*scale, 12*scale, WHITE);
    };

    // Nuvens espalhadas pelo cenário
    drawCloud(140, 80, 1.2f);
    drawCloud(300, 60, 0.9f);
    drawCloud(520, 110, 1.1f);
}

int main() {
    const int screenWidth = 1000;    
    const int screenHeight = 480;    
    InitWindow(screenWidth, screenHeight, "Horse Jump");
    InitAudioDevice();              
    SetTargetFPS(60);                

    // Assets (imagens, fontes, sons) 
    Texture2D inicioTex = {0};       
    bool hasInicioTex = false;       

    // Carrega imagem da tela inicial 
    if (FileExists("assets/inicio.png")) {
        inicioTex = LoadTexture("assets/inicio.png");
        hasInicioTex = true;
    }

    // Fonte personalizada
    Font menuFont = GetFontDefault();
    bool hasCustomFont = false;
    if (FileExists("assets/Ranchers-Regular.ttf")) {
        menuFont = LoadFont("assets/Ranchers-Regular.ttf");
        hasCustomFont = true;
    }

    // Música da tela inicial
    Music musicaInicio = {0};
    bool hasMusic = false;
    if (FileExists("assets/inicial.mp3")) {
        musicaInicio = LoadMusicStream("assets/inicial.mp3");
        hasMusic = true;
    }

    // Sons
    Sound somGalopando = {0};
    Sound somRelinchar = {0};
    bool hasSomGalopando = false, hasSomRelinchar = false;

    if (FileExists("assets/galopando.mp3")) {
        somGalopando = LoadSound("assets/galopando.mp3");
        hasSomGalopando = true;
    }
    if (FileExists("assets/relinchando.mp3")) {
        somRelinchar = LoadSound("assets/relinchando.mp3");
        hasSomRelinchar = true;
    }

    const float groundY = (float)screenHeight - 50.0f;

    // Obstáculos
    const int MAX_OBST = 4;           
    Obstacle obstacles[MAX_OBST];    
    float baseSpeed = 200.0f;         

    // Inicializa cada obstáculo com valores aleatórios
    for (int i = 0; i < MAX_OBST; ++i) {

        float x = (float)screenWidth + i * 250.0f + (float)GetRandomValue(0, 200);
        float w = (float)GetRandomValue(30, 60);

        int tipo = GetRandomValue(0, 2); 
        float h;
        float bottomY;

        if (tipo == 2) {
            h = (float)GetRandomValue(20, 40);
            float offset = (float)GetRandomValue(40, 120);
            bottomY = groundY - offset;

            // Impede o obstáculo de ficar muito alto
            if (bottomY < 50.0f + h) bottomY = 50.0f + h;
        }
        else {
            h = (float)GetRandomValue(40, 100);
            bottomY = groundY;
        }

        obstacles[i].Init(x, bottomY, baseSpeed, w, h); 
    }

    // Player (cavalo)
    Player horse;
    float startX = 120.0f;                     
    float startY = groundY + 30.0f;           

    // Calcula tamanho do cavalo baseado nos obstáculos existentes
    float maxObsW = 0, maxObsH = 0;

    for (int i = 0; i < MAX_OBST; ++i) {
        if (obstacles[i].width > maxObsW) maxObsW = obstacles[i].width;
        if (obstacles[i].height > maxObsH) maxObsH = obstacles[i].height;
    }

    float horseW = maxObsW * 1.8f;
    float horseH = maxObsH * 1.4f;

    // Caminho da textura do cavalo
    const char* horsePath = "assets/horse.png";

    // Se existir, usa a textura. Caso contrário, usa um cavalo sem sprite
    if (FileExists(horsePath))
        horse.Init(startX, startY - horseH, horsePath, horseW, horseH);
    else
        horse.Init(startX, startY - horseH, "", horseW, horseH);

    // Hay (feno)
    Hay hay;
    hay.active = false;

    // Score
    Score scoreObj;
    scoreObj.Init();

    int lives = 5;                     // Vidas do jogador
    GameState state = STATE_TITLE;     
    float titleTimer = 0.0f;           
    bool inicioTocando = false;        
    bool fastObstacles = false;       

    // ------------------------------
    // LOOP PRINCIPAL DO JOGO
    // ------------------------------
    while (!WindowShouldClose()) {

        float dt = GetFrameTime();     // Tempo entre frames

        if (hasMusic) UpdateMusicStream(musicaInicio);

        // ------------------------------
        // ESTADO: TELA INICIAL
        // ------------------------------
        if (state == STATE_TITLE) {

            // Começa a música somente uma vez
            if (!inicioTocando && hasMusic) {
                PlayMusicStream(musicaInicio);
                inicioTocando = true;
            }

            // Começar o jogo
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {

                state = STATE_PLAYING;

                // Reseta posição do cavalo
                horse.position.x = startX;
                horse.position.y = startY - horse.spriteHeight;
                horse.velocityY = 0.0f;
                horse.isOnGround = false;
                horse.invincible = false;
                horse.invincibleTimer = 0.0f;
                horse.jumpCount = 0;

                // Reinicia parâmetros do jogo
                lives = 5;
                scoreObj.Reset();
                baseSpeed = 200.0f;
                hay.active = false;

                if (hasMusic) StopMusicStream(musicaInicio);

                // Reinicializa obstáculos
                for (int i = 0; i < MAX_OBST; ++i) {

                    float x = (float)screenWidth + i * 250.0f + (float)GetRandomValue(0, 200);
                    float w = (float)GetRandomValue(30, 60);

                    int tipo = GetRandomValue(0, 2);
                    float h;
                    float bottomY;

                    if (tipo == 2) {
                        h = (float)GetRandomValue(20, 40);
                        float offset = (float)GetRandomValue(40, 120);
                        bottomY = groundY - offset;

                        if (bottomY < 50.0f + h) bottomY = 50.0f + h;
                    }
                    else {
                        h = (float)GetRandomValue(40, 100);
                        bottomY = groundY;
                    }

                    obstacles[i].ResetTo(x, bottomY, w, h, baseSpeed);
                }
            }
        }

        // ------------------------------
        // ESTADO: JOGANDO
        // ------------------------------
        else if (state == STATE_PLAYING) {

            // Atualiza cavalo (gravidade, pulos etc.)
            horse.Update(); 

            float speedMultiplier = (fastObstacles ? 1.0f : 0.5f);

            // Atualiza todos os obstáculos
            for (int i = 0; i < MAX_OBST; ++i) {

                obstacles[i].Update(dt, speedMultiplier);

                // Se o cavalo passou o obstáculo → ganha ponto
                if (!obstacles[i].passed &&
                    (obstacles[i].position.x + obstacles[i].width) < horse.position.x) {

                    obstacles[i].passed = true;
                    scoreObj.AddObstacle();
                }

                // Reposiciona obstáculo quando ele sai da tela
                if (obstacles[i].position.x + obstacles[i].width < 0) {
                    obstacles[i].MoveAhead((float)screenWidth, 200.0f, 500.0f);
                }
            }

            // Sistema do feno
            if (!hay.active && GetRandomValue(0, 1000) < 5)
                hay.Init((float)screenWidth + 50.0f, groundY - 30.0f);

            if (hay.active) {

                hay.position.x -= baseSpeed * speedMultiplier * dt;

                // Se saiu da tela, desativa
                if (hay.position.x < -hay.width)
                    hay.active = false;
            }

            // Colisão com obstáculos
            for (int i = 0; i < MAX_OBST; ++i) {

                if (!horse.invincible &&
                    CheckCollisionRecs(horse.GetBounds(), obstacles[i].GetBounds())) {

                    // Perde vida
                    lives--;    
                    
                    // Fica invencível por 1.5s
                    horse.invincible = true;     
                    horse.invincibleTimer = 1.5f;

                    if (hasSomRelinchar)
                        PlaySound(somRelinchar);
                }
            }

            // Colisão com feno (ganha vida)
            if (hay.active && CheckCollisionRecs(horse.GetBounds(), hay.GetBounds())) {
                lives++;
                hay.active = false;
            }

            // Derrota ou vitória, muda para tela de GAME OVER
            if (lives <= 0 || scoreObj.gameWon)
                state = STATE_GAMEOVER;
        }

        // ------------------------------
        // ESTADO: GAME OVER
        // ------------------------------
        else if (state == STATE_GAMEOVER) {

            if (IsKeyPressed(KEY_R))
                state = STATE_TITLE;
        }

        titleTimer += dt; 

        // ------------------------------
        // DESENHO NA TELA
        // ------------------------------
        BeginDrawing();

            if (state == STATE_TITLE) {

                // imagem da tela inicial
                if (hasInicioTex)
                    DrawTextureAtNaturalSize(inicioTex, screenWidth, screenHeight);
                else
                    DrawCuteBackground(screenWidth, screenHeight);

                // Texto animado “Pressione ENTER...”
                const char *title = "Pressione ENTER ou SPACE para jogar";
                float sway = std::sin(titleTimer * 2.0f) * 6.0f;
                int titleSize = 30;

                Vector2 titleDim =
                    MeasureTextEx(menuFont, title, (float)titleSize, 2.0f);

                DrawTextEx(menuFont, title,
                    { (float)(screenWidth/2) - titleDim.x/2.0f,
                      100.0f + sway },
                    (float)titleSize, 2.0f, MAROON);
            }

            else {

                DrawCuteBackground(screenWidth, screenHeight);

                for (int i = 0; i < MAX_OBST; ++i)
                    obstacles[i].Draw();

                horse.Draw();

                if (hay.active)
                    hay.Draw();

                // Score e vidas
                DrawText(TextFormat("Score: %d", scoreObj.value), 10, 10, 20, DARKBLUE);
                DrawText(TextFormat("Lives: %d", lives), 10, 36, 20, DARKBLUE);

                if (horse.invincible)
                    DrawText("INVINCIBLE", 200, 10, 20, ORANGE);

                // Mensagem de vitória ou game over
                if (scoreObj.gameWon)
                    DrawText("Parabéns! Passou os obstáculos!", 180, 220, 24, GREEN);
                else if (state == STATE_GAMEOVER)
                    DrawText("GAME OVER! Pressione R para retornar", 250, 220, 22, RED);
            }

        EndDrawing();
    }

    // Libera todos os recursos carregados
    if (hasInicioTex) UnloadTexture(inicioTex);
    if (hasCustomFont) UnloadFont(menuFont);
    if (hasMusic) UnloadMusicStream(musicaInicio);
    if (hasSomGalopando) UnloadSound(somGalopando);
    if (hasSomRelinchar) UnloadSound(somRelinchar);

     // Fecha sistema de áudio
    CloseAudioDevice();
    CloseWindow();

    // Fim do programa
    return 0; 
}
