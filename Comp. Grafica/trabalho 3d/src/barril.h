#ifndef BARRIL_H
#define BARRIL_H
#include "assets.h"
#include <GL/gl.h>
#include "configuracao.h"
#include "objloader.h"
#include "tiro.h"
#include "colidivel_cilindro.h"
#include "inimigo.h"
#include <vector>

class Barril : public ColidivelCilindro
{
private:
    GLfloat velocidade;
    GLfloat anguloRotacao;
    int vida;
    float maxDistBarril = 2000;

    const mesh *malhaBarril = nullptr;
    float escalaMalha;
    float minYMalha;
    GLuint texturaBarril = 0;

    void DesenhaVida();

    bool temInimigo;
    Inimigo *inimigo = nullptr;

public:
    ~Barril();

    // _temInimigo: shadowing corrigido
    Barril(GLfloat _x, GLfloat _y, bool _temInimigo)
        : ColidivelCilindro(_x, _y, 0, 50.0f, 140.0f)
    {
        cx = _x;
        cy = _y;
        cz = 45.0;
        temInimigo = _temInimigo;
        vida = 3;
        velocidade = 1.0f;
        anguloRotacao = 0.0f;
        SetEscalaColisor(1.0f);

        Assets &A = Assets::Get();
        malhaBarril = &A.MalhaBarril();
        texturaBarril = A.TexBarril();
        escalaMalha = A.EscalaBarril();
        // minYMalha       = A.MinYBarril();

        SetOffsetLocal(0.0f, 0.0f, -140.0f);
        SetBaseLocal(0, 0, 0);
    }

    void Configurar(Configuracao conf);

    void Move(GLfloat dt);
    void Desenha();
    bool Valido();
    void Atingido();
    Tiro *Atirar(GLfloat tempo, GLfloat velocidadeTiro);

    void GetPosition(GLfloat &x, GLfloat &y, GLfloat &z) const
    {
        x = cx;
        y = cy;
        z = cz;
    }

    void AtualizaInimigo(float dt, GLfloat lookX, GLfloat lookY, GLfloat lookZ);
    bool TestaColisao(const ColidivelCilindro &alvo)
    {

        bool barrilAtingido = ColideCilindro3D(*this, alvo);
        if (barrilAtingido)
        {
            Atingido();
            return true;
        }

        if (inimigo)
        {
            bool InimigoAtingido = ColideCilindro3D(*inimigo, alvo);
            if (InimigoAtingido)
            {
                inimigo->Atingido();
                return true;
            }
        }
        return false;
    }
    bool TemInimigoVivo() const
    {
        return (inimigo && inimigo->Valido());
    }
};

#endif