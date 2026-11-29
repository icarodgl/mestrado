#include "minimapa.h"
#include <GL/glu.h>
#include <math.h>

void Minimapa::Configurar(const Configuracao &conf)
{
    if (conf.arena.largura > 0) arenaLargura = (float)conf.arena.largura;
    if (conf.arena.altura  > 0) arenaAltura  = (float)conf.arena.altura;
}

void Minimapa::Begin(int w, int h)
{
    vpW = (int)(w * fracaoLargura);
    vpH = (int)(vpW * (arenaAltura / arenaLargura));
    vpX = w - vpW - 10;
    vpY = 10;

    glMatrixMode(GL_PROJECTION); glPushMatrix();
    glMatrixMode(GL_MODELVIEW);  glPushMatrix();
    glDisable(GL_DEPTH_TEST);    // opcional: quer ver tudo (nada some)
    glDisable(GL_LIGHTING);      // se quiser cores planas no mapa
    glViewport(vpX, vpY, vpW, vpH);

    // Projeção ortográfica que cobre EXATAMENTE a arena em X e Y
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-arenaLargura * 0.5f, arenaLargura * 0.5f,
            -arenaAltura  * 0.5f, arenaAltura  * 0.5f,
            500.0, 950.0);

    // Câmera de cima: eye acima do centro, olhando para baixo
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0.0f, 0.0f, 1000.0f,    // eye
              0.0f, 0.0f, 0.0f,       // look
              0.0f, 1.0f, 0.0f);      // up
}

void Minimapa::End(int w, int h)
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION); glPopMatrix();
    glMatrixMode(GL_MODELVIEW);  glPopMatrix();
    glViewport(0, 0, w, h);
}

void Minimapa::DesenhaMarcadores(const float posJogador[2],
                                 const float *inimigosXY, int nInimigos)
{
    // Jogador: verde
    glColor3f(0.1f, 1.0f, 0.2f);
    glPointSize(8.0f);
    glBegin(GL_POINTS);
    glVertex3f(posJogador[0], posJogador[1], 100.0f);
    glEnd();

    // Inimigos/barris: vermelho
    if (nInimigos > 0 && inimigosXY) {
        glColor3f(1.0f, 0.2f, 0.2f);
        glPointSize(6.0f);
        glBegin(GL_POINTS);
        for (int i = 0; i < nInimigos; ++i)
            glVertex3f(inimigosXY[2*i], inimigosXY[2*i+1], 100.0f);
        glEnd();
    }
}