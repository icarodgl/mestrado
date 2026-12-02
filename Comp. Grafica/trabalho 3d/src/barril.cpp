#include "barril.h"
#include "tiro.h"
#include <math.h>
#include <stdio.h>
#include "texture.h"
#include <GL/glut.h>
#include "assets.h"

Barril::~Barril()
{
    delete inimigo;
    inimigo = nullptr;
}

void Barril::Configurar(Configuracao conf)
{
    vida = conf.barril.vida;
    if (conf.barril.velocidade)
        velocidade = conf.barril.velocidade;
    maxDistBarril = conf.arena.altura;

    barrilAltura = conf.barril.altura;
    barrilLagura = conf.barril.largura;
    float a = escalaMalha * (barrilLagura * 1.8) / 100;
    setAlturaColisor(a);
    setRaioColisor(5 + escalaMalha * (barrilAltura) / 100);
    SetOffsetLocal(0.0f, 0.0f, -a);
    SetBaseLocal(0, 0, 0);
    if (temInimigo)
    {
        if (!inimigo)
            inimigo = new Inimigo();
        inimigo->Configurar();
    }
}

void Barril::Move(GLfloat dt)
{
    if (!isfinite(dt) || dt <= 0.0f)
        dt = 1;
    cy -= velocidade * dt;
    anguloRotacao += 150.0f * dt;
    if (anguloRotacao > 360.0f)
        anguloRotacao -= 360.0f;
    SetRotateColisorX(0);
    SetRotateColisorY(90);
    SetRotateColisorZ(anguloRotacao);
}

void Barril::Desenha()
{
    if (malhaBarril && !malhaBarril->vertsPos.empty())
    {
        glPushMatrix();
        glTranslatef(cx, cy, cz);
        glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
        glRotatef(-anguloRotacao, 0.0f, 1.0f, 0.0f);
        glScalef(escalaMalha * (barrilAltura / 100), escalaMalha * (barrilAltura / 100), escalaMalha * (barrilAltura / 100));

        // Material customizado — só do barril
        Material matBarril;
        matBarril.ambient[0] = matBarril.ambient[1] = matBarril.ambient[2] = 0.2f;
        matBarril.diffuse[0] = matBarril.diffuse[1] = matBarril.diffuse[2] = 1.0f;
        matBarril.specular[0] = matBarril.specular[1] = matBarril.specular[2] = 0.9f;
        matBarril.specular[3] = 1.0f;
        matBarril.shininess = 120.0f;

        malhaBarril->draw(texturaBarril, matBarril);

        glPopMatrix();

        if (temInimigo && inimigo)
        {
            inimigo->debugMode = debugMode;
            inimigo->Desenha();
        }
    }
    DesenhaVida();
    DesenhaDebug();
}
void Barril::DesenhaVida()
{
    if (vida <= 0)
        return;

    char texto[8];
    snprintf(texto, sizeof(texto), "%d", vida);

    glPushMatrix();
    glTranslatef(cx, cy + 50, cz);

    // Billboard
    GLfloat mv[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, mv);// lê a matriz 4x4 atual
    mv[0] = 1;  // 1ª coluna (eixo X)
    mv[1] = 0;  // 1ª coluna (eixo X)
    mv[2] = 0;  // 1ª coluna (eixo X)
    mv[4] = 0;  // 2ª coluna (eixo Y)
    mv[5] = 1;  // 2ª coluna (eixo Y)
    mv[6] = 0;  // 2ª coluna (eixo Y)
    mv[8] = 0;  // 3ª coluna (eixo Z)
    mv[9] = 0;  // 3ª coluna (eixo Z)
    mv[10] = 1; // 3ª coluna (eixo Z)
    glLoadMatrixf(mv);// aplica a matriz billboard

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glColor4f(1, 1, 1, 1);

    // centraliza
    int largura = 0;
    for (const char *c = texto; *c; ++c)
        largura += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, *c);
    // desenha    
    glRasterPos3f(-largura * 0.5f, 0.0f, 0.0f);
    for (const char *c = texto; *c; ++c)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glPopMatrix();
}
void Barril::AtualizaInimigo(float dt, GLfloat lookX, GLfloat lookY, GLfloat lookZ)
{
    if (!inimigo)
        return;

    inimigo->Atualiza(dt);
    inimigo->SetPosicao(cx - escalaMalha * 1.5, cy, cz + 45);

    float alvo[3] = {lookX, lookY, lookZ};
    inimigo->SetArmaLook(alvo);
}

bool Barril::Valido()
{
    return (vida > 0 && cy > -(maxDistBarril) / 2);
}

void Barril::Atingido() { vida--; }

// barril.cpp
Tiro *Barril::Atirar(GLfloat tempo, GLfloat velocidadeTiro)
{
    if (!temInimigo || !inimigo || !inimigo->Valido())
        return nullptr;
    return inimigo->Atirar(tempo, velocidadeTiro);
}