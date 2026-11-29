#ifndef INIMIGO_H
#define INIMIGO_H

#include <GL/gl.h>
#include "objloader.h"
#include "animation.h"
#include <vector>
#include "assets.h"

class Inimigo {
private:
    Animation m_anim;
    GLfloat cx = 0, cy = 0, cz = 0;
    float   armaAngulo = 0.0f;
    float  escala = 10;

public:
    Inimigo();
    ~Inimigo() = default;   // não deleta estáticos

    // Liga ao vetor de frames compartilhado (chamado pelo Barril)
    void Configurar();

    void Atualiza(float dt);
    void SetPosicao(GLfloat x, GLfloat y, GLfloat z);
    void SetArmaLook(GLfloat anguloGrausMundo);
    void Desenha() const;

    GLfloat GetX() const { return cx; }
    GLfloat GetY() const { return cy; }
    GLfloat GetZ() const { return cz; }
};

#endif