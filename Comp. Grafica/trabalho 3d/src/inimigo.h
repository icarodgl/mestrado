#ifndef INIMIGO_H
#define INIMIGO_H

#include <GL/gl.h>
#include "objloader.h"
#include "animation.h"
#include <vector>
#include "assets.h"
#include "colidivel_cilindro.h" 
#include "tiro.h"
class Inimigo : public ColidivelCilindro { 
private:
    Animation m_anim;
    float   armaAngulo = 0.0f;
    float armaPitch  = 0.0f; 
    float  escala = 10.0;
    float  escalaArma = 8.0;
    float tempoUltimoTiro = 0.0f;
    float intervaloTiro   = 1500.0f;
public:
    Inimigo();

    void Configurar();
    void Atualiza(float dt);
    void SetPosicao(GLfloat x, GLfloat y, GLfloat z);
    void SetArmaLook(const float alvo[3]);
    void Desenha() const;
    void DesenhaArma()const;
    bool GetPoseCano(float &px, float &py, float &pz,
                     float &dx, float &dy, float &dz) const;
    Tiro *Atirar(GLfloat tempoAtualMs, GLfloat velocidadeTiro);
    void SetIntervaloTiro(float ms) { intervaloTiro = ms; }
    // Estado
    bool Valido() const { return vivo; }
    void Atingido() { vivo = false; }

    // Acesso à posição (já vem de ColidivelCilindro, mas mantenha os getters)
    GLfloat GetX() const { return cx; }
    GLfloat GetY() const { return cy; }
    GLfloat GetZ() const { return cz; }
 
private:
    bool vivo = true;
};

#endif