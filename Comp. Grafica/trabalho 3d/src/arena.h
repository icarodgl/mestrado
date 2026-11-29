#ifndef ARENA_H
#define ARENA_H

#include <GL/gl.h>
#include "configuracao.h"

class Arena
{
private:
    float largura      = 500.0f;
    float profundidade = 150.0f;
    float alturaParede = 30.0f;

    float escalaArvore = 80.0f;
    int   numArvores   = 12;
    float escalaCone   = 20.0f;
    int   numCones     = 12;

    // Aponta para Assets::m_texSkybox (não copia o array C)
    const GLuint *texturasSkybox = nullptr;
    const GLuint *texturasSkyboxNoite = nullptr;
    // Offsets de apoio no chão (calculados 1x a partir do Assets)
    float minYMalhaArvore = 0.0f;
    float minYMalhaCone   = 0.0f;

    void DesenhaCone(float x, float y) const;
    void DesenhaArvore(float x, float y, float angulo) const;
    void DesenhaLinhaDeConesArena() const;
    void DesenhaArvoresParedes() const;
    void DesenhaSkybox() const;

public:
    Arena() = default;
    void Configurar(const Configuracao &conf);
    void Desenha() const;
    void GetCentroArena(float &cx, float &cy) const { cx = 0.0f; cy = 0.0f; }
};

#endif