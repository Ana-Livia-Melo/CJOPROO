//--------------------------------------------------------------------------------
// Score do jogo
//--------------------------------------------------------------------------------

#ifndef SCORE_HPP
#define SCORE_HPP

#include "raylib.h"

// Estrutura que controla a pontuação do jogo
struct Score {
    int value;      
    bool gameWon;      
    const int pointsPerObstacle = 100; 
    const int maxScore = 1000;         

    // Inicializa o Score (chamado no início do jogo)
    void Init() {
        value = 0;
        
        // Marca que o jogo ainda não foi vencido
        gameWon = false; 
    }

    // Reseta o Score (pode ser chamado quando o jogo reinicia)
    void Reset() {
        // Zera a pontuação
        value = 0;       

        // Marca que o jogo ainda não foi vencido
        gameWon = false; 
    }

    // Adiciona pontos quando o jogador passa por um obstáculo
    void AddObstacle() {
        value += pointsPerObstacle; // Soma os pontos do obstáculo
        // Verifica se atingiu a pontuação máxima
        if (value >= maxScore) {    
            value = maxScore;
            
             // Marca que o jogador venceu o jogo
            gameWon = true;        
        }
    }
};

#endif
