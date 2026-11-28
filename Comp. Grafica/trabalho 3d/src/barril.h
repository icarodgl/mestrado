#ifndef BARRIL_H
#define BARRIL_H

#include <GL/gl.h>
#include "configuracao.h"
#include "objloader.h"
#include "tiro.h"
#include "colidivel_cilindro.h"
#include "inimigo.h"
#include <vector>

class Barril : public ColidivelCilindro {
private:
    GLfloat velocidade;
    GLfloat anguloRotacao;
    int vida;
    float maxDistBarril = 2000;

    static mesh malhaBarril;
    static bool malhaCarregada;
    static float escalaMalha;
    static float minYMalha;
    static GLuint texturaBarril;
    static bool   texturaCarregada;

    void garanteMalha();
    void garanteTextura();
    void DesenhaVida();

    bool     temInimigo;
    Inimigo* inimigo = nullptr;

public:
    ~Barril();

    // _temInimigo: shadowing corrigido
    Barril(GLfloat _x, GLfloat _y, bool _temInimigo)
        : ColidivelCilindro(_x, _y, 0, 50.0f, 140.0f)
    {
        cx = _x; cy = _y; cz = 45.0;
        temInimigo = _temInimigo;
        vida = 3;
        velocidade = 1.0f;
        anguloRotacao = 0.0f;
        SetEscalaColisor(1.0f);

        SetOffsetLocal(0.0f, 0.0f, -140.0f);
        SetBaseLocal(0, minYMalha, 0);
        garanteMalha();
        garanteTextura();
    }

    void Configurar(Configuracao conf, const std::vector<mesh>* frames);

    void Move(GLfloat dt);
    void Desenha();
    bool Valido();
    void Atingido();
    Tiro* Atirar(GLfloat tempo, GLfloat velocidadeTiro);

    void GetPosition(GLfloat &x, GLfloat &y, GLfloat &z) { x=cx; y=cy; z=cz; }

    void AtualizaInimigo(float dt, GLfloat lookX, GLfloat lookY, GLfloat lookZ);
};

#endif