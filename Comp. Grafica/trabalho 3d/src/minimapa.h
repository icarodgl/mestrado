#ifndef MINIMAPA_H
#define MINIMAPA_H

#include <GL/gl.h>
#include "configuracao.h"

class Minimapa
{
private:
    float arenaLargura = 500.0f;
    float arenaAltura  = 150.0f;
    float fracaoLargura = 0.25f;

    int   vpX = 0, vpY = 0, vpW = 0, vpH = 0;

public:
    void Configurar(const Configuracao &conf);

    // Salva viewport/projeção atuais, configura câmera ortográfica de cima
    // e devolve o viewport do minimapa. Chame Begin() antes de redesenhar a cena.
    void Begin(int w, int h);

    // Restaura viewport e projeção.
    void End(int w, int h);

    // Overlay de marcadores coloridos (verde jogador, vermelho inimigo).
    // Chamar APÓS Begin() + render da cena + marcadores.
    void DesenhaMarcadores(const float posJogador[2],
                           const float *inimigosXY, int nInimigos);
};

#endif