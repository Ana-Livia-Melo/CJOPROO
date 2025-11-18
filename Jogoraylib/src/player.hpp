//--------------------------------------------------------------------------------
// Player: Representa o cavalo controlado pelo jogador
//--------------------------------------------------------------------------------
#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "raylib.h"

// Estrutura que representa o jogador (o cavalo)
struct Player {
    Vector2 position;    // Posição do jogador na tela (x, y)
    float velocityY;     // Velocidade vertical do jogador
    float gravity;       // Gravidade aplicada ao jogador
    float jumpStrength;  // Força do pulo
    bool isOnGround;     // Indica se o jogador está no chão

    int jumpCount;       // Contador de pulos (para pulos múltiplos)
    bool invincible;     // Indica se o jogador está invencível
    float invincibleTimer; // Timer da invencibilidade

    Texture2D texture;   
    bool hasTexture;     

    // Dimensões do sprite escalado
    float spriteWidth;
    float spriteHeight;

    // Inicializa o jogador
    void Init(float x, float y, const char* texPath, float obstacleW, float obstacleH) {
        position = {x, y};

        // Começa parado  
        velocityY = 0.0f;
        
        // Gravidade padrão e força do pulo
        gravity = 1200.0f;     
        jumpStrength = 500.0f;

        // Começa no chão
        isOnGround = true;     
        jumpCount = 0;         
        invincible = false;    // Não é invencível
        invincibleTimer = 0;   // Timer zerado

        // Carrega a textura se existir
        if (texPath && texPath[0] != '\0') {
            texture = LoadTexture(texPath);
            hasTexture = true;
        } else {
            hasTexture = false;
        }

        // Define tamanho visual do jogador (maior que obstáculos)
        spriteWidth  = obstacleW * 1.9f;
        spriteHeight = obstacleH * 1.6f;
    }

    // Atualiza a lógica do jogador a cada frame
    void Update() {
        float dt = GetFrameTime(); // Delta time (tempo desde o último frame)

        // Pulo do jogador
        if (IsKeyPressed(KEY_SPACE)) {
            if (isOnGround || jumpCount < 3) {  
                velocityY = -jumpStrength; 
                isOnGround = false;
                jumpCount++;
            }
        }

        // Aplica gravidade
        velocityY += gravity * dt;
        position.y += velocityY * dt;

        // Define o chão e ajusta para deixar o cavalo mais baixo na tela
        float groundY = GetScreenHeight() - 50 - spriteHeight + 30.0f;
        if (position.y >= groundY) {
            position.y = groundY;
            velocityY = 0;
            isOnGround = true; // Está no chão novamente
            jumpCount = 0;     // Reseta contagem de pulos
        }

        // Atualiza timer da invencibilidade
        if (invincible) {
            invincibleTimer -= dt;
            if (invincibleTimer <= 0)
                invincible = false; 
        }
    }

    // Desenha o jogador na tela
    void Draw() const {
        if (hasTexture) {
            // Define área da textura a ser desenhada
            Rectangle source = {0, 0, (float)texture.width, (float)texture.height};
            // Define destino do sprite na tela
            Rectangle dest   = {position.x, position.y, spriteWidth, spriteHeight};
            DrawTexturePro(texture, source, dest, {0,0}, 0, WHITE);
        }

        // Se estiver invencível, desenha contorno amarelo
        if (invincible) {
            DrawRectangleLines(
                position.x - 3, position.y - 3,
                spriteWidth + 6, spriteHeight + 6,
                Fade(YELLOW, 0.7f)
            );
        }
    }

    // Retorna a "hitbox" do jogador (área de dano), bem menor que o sprite
    Rectangle GetBounds() const {
        float scaleX = 0.2f; 
        float scaleY = 0.2f; 
        float offsetX = (spriteWidth - spriteWidth * scaleX) / 2.0f; 
        float offsetY = (spriteHeight - spriteHeight * scaleY);       
        return {
            position.x + offsetX,
            position.y + offsetY,
            spriteWidth * scaleX,
            spriteHeight * scaleY
        };
    }
};

#endif
