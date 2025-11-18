//--------------------------------------------------------------------------------
// Representa um "feno" coletável no jogo
//--------------------------------------------------------------------------------
#ifndef HAY_HPP
#define HAY_HPP

#include "raylib.h"
#include <cstdlib>

// Estrutura que representa um "feno" coletável no jogo
struct Hay {
    Vector2 position;   
    float width;        
    float height;       
    bool active;        

    // Inicializa a graminha em uma posição x, y
    void Init(float x, float y) {
        position = {x, y};
        width = 30.0f;     
        height = 30.0f;   
        active = true;    
    }

    // Desenha a graminha com um efeito de “feno arrepiado”
    void Draw() const {
        // Se o feno não estiver ativo, não desenha nada
        if (!active) return;

        // Cor do feno mais escura para detalhes
        Color darkGold = {184, 134, 11, 255};

        // Corpo principal do feno (quadrado dourado)
        DrawRectangle((int)position.x, (int)position.y, 
                      (int)width, (int)height, GOLD);

        // Linhas aleatórias para dar um efeito de fios de feno
        for (int i = 0; i < 6; ++i) {

            // Cada linha tem início e fim em pontos randômicos dentro do quadrado
            DrawLine(
                (int)(position.x + GetRandomValue(0, (int)width)),
                (int)(position.y + GetRandomValue(0, (int)height)),
                (int)(position.x + GetRandomValue(0, (int)width)),
                (int)(position.y + GetRandomValue(0, (int)height)),
                darkGold
            );
        }
    }

    // Retorna o retângulo de colisão do feno (para detectar coleta)
    Rectangle GetBounds() const {
        return Rectangle{ position.x, position.y, width, height };
    }
};

#endif 
