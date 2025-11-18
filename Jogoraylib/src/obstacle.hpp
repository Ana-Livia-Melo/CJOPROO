//--------------------------------------------------------------------------------
// Obstáculos do jogo 
//--------------------------------------------------------------------------------
#ifndef OBSTACLE_HPP
#define OBSTACLE_HPP

#include "raylib.h"

// Classe responsável por representar cada obstáculo do jogo
class Obstacle {
public:
    Vector2 position;   
    float width;        
    float height;      
    float speed;        
    bool passed;       

    // Inicializa os valores do obstáculo
    void Init(float x, float y, float spd, float w, float h) {
        position = { x, y }; 
        speed = spd;        
        width = w;            
        height = h;           
        passed = false;   // Ainda não foi ultrapassado pelo jogador
    }

    // Atualiza o obstáculo: move para a esquerda continuamente
    void Update(float dt, float speedMultiplier = 1.0f) {
        // O obstáculo sempre anda para a esquerda
        position.x -= speed * speedMultiplier * dt;  
        
    }

    // Desenha o obstáculo (visual estilo madeira)
    void Draw() const {
        // Cores usadas
        Color brown = {139, 69, 19, 255};      
        Color darkBrown = {110, 60, 15, 255};  

        // Corpo principal do obstáculo
        DrawRectangle((int)position.x, (int)position.y - (int)height, 
                      (int)width, (int)height, brown);

        // Bordas laterais escuras (efeito 3D)
        DrawRectangle((int)position.x, (int)position.y - (int)height, 
                      6, (int)height, darkBrown);

        DrawRectangle((int)(position.x + width - 6), (int)position.y - (int)height, 
                      6, (int)height, darkBrown);

        // Grades internas (estilo estrutura de cerca)
        int numGrills = 3;    
        int grillHeight = 6;  
        for (int i = 0; i < numGrills; ++i) {
            float y = position.y - height + 10 + i * (height / (numGrills + 1));
            DrawRectangle((int)position.x + 8, (int)y, 
                          (int)width - 16, grillHeight, darkBrown);
        }

        // Contorno preto para destacar o obstáculo
        DrawRectangleLines((int)position.x, (int)position.y - (int)height, 
                           (int)width, (int)height, BLACK);
    }

    // Retorna o retângulo de colisão do obstáculo
    Rectangle GetBounds() const {
        return Rectangle{ position.x, position.y - height, width, height };
    }

    // Reinicia o obstáculo com novos valores (para reaparecer no jogo)
    void ResetTo(float x, float y, float w, float h, float spd) {
        position.x = x;   
        position.y = y;   
        width = w;         
        height = h;        
        speed = spd;      
        passed = false;    
    }

    // Move o obstáculo para frente da tela para reaproveitá-lo
    void MoveAhead(float screenWidth, float minSpacing, float maxSpacing) {
        // Coloca ele fora da tela em uma nova posição X aleatória
        float newX = screenWidth + (float)GetRandomValue((int)minSpacing, (int)maxSpacing);
        position.x = newX;
        passed = false; 
    }
};

#endif 
