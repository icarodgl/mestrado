#ifndef MINIMAPA_H
#define MINIMAPA_H

#include <GL/gl.h>
#include "configuracao.h"

class Personagem;
class Barril;

class Minimapa
{
private:
    float arenaLargura = 200.0f;
    float arenaAltura  = 150.0f;

    // PDF: "1/4 da largura = 1/16 da área"
    // Para 1/16 da área com 1/4 da largura, a altura também precisa ser 1/4.
    float fracaoLargura = 0.25f;
    float fracaoAltura  = 0.25f;

    int vpX = 0, vpY = 0, vpW = 0, vpH = 0;

public:
    void Configurar(const Configuracao &conf);

    // Salva estado 3D (projeção/modelview), configura ortográfica 2D
    // com viewport no canto inferior direito. Chame Draw* entre Begin/End.
    void Begin(int w, int h);
    void End(int w, int h);

    // Desenha o conteúdo do minimapa (chamar entre Begin e End).
    void Desenhar(const Personagem &p,
                  const Barril *const barris[], int nBarris);
};

#endif