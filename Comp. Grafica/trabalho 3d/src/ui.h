#include <GL/gl.h>
#include <GL/glu.h>
#include <string>
#include <GL/freeglut_std.h>
#include "configuracao.h"

class MyGameUI
{
    int vida;
    int pontos;
    int nParaGanhar;
    GLfloat altura;
    GLfloat largura; 
    GLfloat vidaPosX = 200.0;
    GLfloat vidaPosY = 200.0;
 
private:
    GLfloat larguraTela = 800, alturaTela = 600;
    void DesenhaTexto(float x, float y, const std::string &texto, void *fonte) const
    {
        glRasterPos2f(x, y);
        for (char c : texto)
        {
            glutBitmapCharacter(fonte, c);
        }
    };
    void DesenhaTextoCentralizado(float y, const std::string &texto, void *fonte) const
{
    int w = 0;
    for (unsigned char c : texto)
        w += glutBitmapWidth(fonte, c);
    DesenhaTexto(larguraTela * 0.5f - w * 0.5f, y, texto, fonte);
}

void DesenhaVida()
{
    std::string txt = "Vidas: " + std::to_string(vida);
    glColor3f(1.0f, 1.0f, 1.0f);
    DesenhaTexto(20.0f, alturaTela - 30.0f, txt, GLUT_BITMAP_HELVETICA_18);
}

void DesenhaPontos() const
{
    std::string txt = "Pontos: " + std::to_string(pontos);
    glColor3f(1.0f, 1.0f, 1.0f);
    DesenhaTexto(larguraTela - 160.0f, alturaTela - 30.0f, txt, GLUT_BITMAP_HELVETICA_18);
}

void DesenhaBarrisParaGanhar() const
{
    std::string txt = "Faltam: " + std::to_string(nParaGanhar) + " Inimigos";
    glColor3f(1.0f, 1.0f, 1.0f);
    DesenhaTexto(larguraTela * 0.5f - 110.0f, alturaTela - 30.0f, txt, GLUT_BITMAP_HELVETICA_18);
}

void DesenhaGameOver()
{
    // overlay preto semi-transparente
    glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
    glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(larguraTela, 0);
        glVertex2f(larguraTela, alturaTela);
        glVertex2f(0, alturaTela);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    DesenhaTextoCentralizado(alturaTela * 0.55f, "Game Over!", GLUT_BITMAP_HELVETICA_18);
    DesenhaTextoCentralizado(alturaTela * 0.45f, "Aperte R para reiniciar", GLUT_BITMAP_HELVETICA_12);
}

void DesenhaGanhou()
{
    glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
    glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(larguraTela, 0);
        glVertex2f(larguraTela, alturaTela);
        glVertex2f(0, alturaTela);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    DesenhaTextoCentralizado(alturaTela * 0.55f, "WIN!", GLUT_BITMAP_HELVETICA_18);
    DesenhaTextoCentralizado(alturaTela * 0.45f, "Aperte R para reiniciar", GLUT_BITMAP_HELVETICA_12);
}

public:
    MyGameUI()
    {
        vida = 5;
        pontos = 0;
        nParaGanhar = 5;

    }
    void SetViewport(int w, int h) { larguraTela = (GLfloat)w; alturaTela = (GLfloat)h; }
    void Atingido()
    {
        if (vida > 0)
            vida -= 1;
    };
    void Ponto()
    {
        if (vida > 0)
            pontos += 1;
    }
    void BarrilDestruido(){
        if (vida > 0)
            nParaGanhar -= 1;
    }
    void Desenha()
    {
        DesenhaVida();
        DesenhaPontos();
        DesenhaBarrisParaGanhar();


        if (vida <= 0)
            DesenhaGameOver();
        else if (nParaGanhar <= 0)
            DesenhaGanhou();
    }
    void Reset(Configuracao conf){
        pontos = 0;
        if (conf.jogador.vida)
            vida = conf.jogador.vida;
        if (conf.barril.nParaGanhar)
            nParaGanhar = conf.barril.nParaGanhar;
    }
    void Configurar(Configuracao conf)
    {
        if (conf.jogador.vida)
            vida = conf.jogador.vida;
        if (conf.barril.nParaGanhar)
            nParaGanhar = conf.barril.nParaGanhar;
        if (conf.arena.altura){
            altura = conf.arena.altura;
            vidaPosY = conf.arena.altura/2;
        }
        if (conf.arena.largura){
            largura = conf.arena.largura;
            vidaPosX = conf.arena.largura/2;
        }
    }
    void Begin2D(int w, int h)
{
    // Salva estado atual
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, w, 0, h);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // UI não deve sofrer depth test/iluminação
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);

    // Habilita blending para texto suave (opcional)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    larguraTela = (GLfloat)w;
    alturaTela  = (GLfloat)h;
}

void End2D()
{
    glDisable(GL_BLEND);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}
};