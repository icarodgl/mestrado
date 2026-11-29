#include "inimigo.h"
#include "texture.h"
#include <math.h>
#include <stdio.h>
#include "assets.h"

Inimigo::Inimigo() {}

void Inimigo::Configurar() {
    Assets &A       = Assets::Get();
    m_anim.setFrames(&A.FramesInimigo());
    m_anim.setFPS(20.0f);
    m_anim.setLoop(true);
}

void Inimigo::Atualiza(float dt) {m_anim.update(dt); }

void Inimigo::SetPosicao(GLfloat x, GLfloat y, GLfloat z) { cx = x; cy = y; cz = z; }
void Inimigo::SetArmaLook(GLfloat a) { armaAngulo = a; }

void Inimigo::Desenha() const
{
    if (m_anim.empty()) return;
    GLuint tex = Assets::Get().TexInimigo();

    glPushMatrix();
    glTranslatef(cx, cy, cz);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glScalef(escala, escala, escala);
    m_anim.draw(tex);
    glPopMatrix();
}