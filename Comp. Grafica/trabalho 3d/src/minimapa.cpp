#include "minimapa.h"
#include "personagem.h"
#include "barril.h"
#include <GL/glu.h>
#include <math.h>

void Minimapa::Configurar(const Configuracao &conf)
{
    if (conf.arena.largura > 0)
        arenaLargura = (float)conf.arena.largura;
    if (conf.arena.altura > 0)
        arenaAltura = (float)conf.arena.altura;
}

void Minimapa::Begin(int w, int h)
{
    vpW = (int)(w * fracaoLargura);
    vpH = (int)(h * fracaoAltura);
    vpX = w - vpW - 10; // canto inferior direito, margem 10
    vpY = 10;

    // Salva estado 3D
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);

    // Viewport no canto inferior direito
    glViewport(vpX, vpY, vpW, vpH);

    // Projeção ortográfica em 2D, coordenadas = mundo da arena
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-arenaLargura * 0.5f, arenaLargura * 0.5f,
            -arenaAltura * 0.5f, arenaAltura * 0.5f,
            -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    // Sem gluLookAt: estamos em 2D puro. Y do mundo sobe na tela.
}

void Minimapa::End(int w, int h)
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glViewport(0, 0, w, h);
}

void Minimapa::Desenhar(const Personagem &p,
                        const Barril *const barris[], int nBarris)
{
    // ---------- Contorno da arena ----------
    glColor3f(0.9f, 0.9f, 0.9f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-arenaLargura * 0.5f, -arenaAltura * 0.5f);
        glVertex2f( arenaLargura * 0.5f, -arenaAltura * 0.5f);
        glVertex2f( arenaLargura * 0.5f,  arenaAltura * 0.5f);
        glVertex2f(-arenaLargura * 0.5f,  arenaAltura * 0.5f);
    glEnd();

    // ---------- Barris (laranja) + inimigo (vermelho) ----------
    for (int i = 0; i < nBarris; ++i)
    {
        if (!barris[i]) continue;

        float bx, by, bz;
        barris[i]->GetPosition(bx, by, bz);

        // Barril: raio 60
        glColor3f(1.0f, 0.55f, 0.0f);
        glBegin(GL_TRIANGLE_FAN);
            glVertex2f(bx, by);
            for (int a = 0; a <= 12; ++a) {
                float ang = a * (2.0f * M_PI / 12.0f);
                glVertex2f(bx + 60.0f * cosf(ang),
                           by + 60.0f * sinf(ang));
            }
        glEnd();

        // Inimigo em cima do barril: um círculo menor (ex.: 30) só se vivo
        if (barris[i]->TemInimigoVivo()) {
            glColor3f(1.0f, 0.2f, 0.2f);
            glBegin(GL_TRIANGLE_FAN);
                glVertex2f(bx, by);
                for (int a = 0; a <= 12; ++a) {
                    float ang = a * (2.0f * M_PI / 12.0f);
                    glVertex2f(bx + 30.0f * cosf(ang),
                               by + 30.0f * sinf(ang));
                }
            glEnd();
        }
    }

    // ---------- Jogador (verde, raio 30, com seta) ----------
    GLfloat px, py, pz;
    p.getPos(px, py, pz);

    float dirX = -sinf(p.getAngulo() * (float)M_PI / 180.0f);
    float dirY =  cosf(p.getAngulo() * (float)M_PI / 180.0f);

    // Círculo verde, raio 30
    glColor3f(0.1f, 1.0f, 0.2f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(px, py);
        for (int a = 0; a <= 12; ++a) {
            float ang = a * (2.0f * M_PI / 12.0f);   // 2π, não 4π
            glVertex2f(px + 30.0f * cosf(ang),
                       py + 30.0f * sinf(ang));
        }
    glEnd();

    glColor3f(1.0f, 0.2f, 0.2f);
    float perpX = -dirY, perpY = dirX;
    glBegin(GL_TRIANGLES);
        glVertex2f(px + dirX * 45.0f, py + dirY * 45.0f);   // ponta
        glVertex2f(px + perpX * 10.0f, py + perpY * 10.0f);
        glVertex2f(px - perpX * 10.0f, py - perpY * 10.0f);
    glEnd();
}