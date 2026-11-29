#ifndef TIRO_H
#define TIRO_H
#include <GL/gl.h>
#include <GL/glu.h>
#include "colidivel_cilindro.h"
#include "configuracao.h"
#include "objloader.h"
#include "assets.h"

class Tiro : public ColidivelCilindro
{
    GLfloat alturaMax  = 500;
    GLfloat larguraMax = 500;
    GLuint textura    = 0;

    GLfloat gVel;
    bool valido = true;

    // Direção normalizada no mundo
    GLfloat dirX, dirY, dirZ;

    const mesh *malhaBala   = nullptr;
    float       escalaMalha = 1.0f;
    float       minYMalha   = 0.0f;

void GetMatrizMundo(float M[16]) const override {
    float yawRad   = atan2f(-dirX, dirY);
    float pitchRad = asinf(fmaxf(-1.0f, fminf(1.0f, dirZ)));
    float yawDeg   = yawRad   * 180.0f / M_PI;
    float pitchDeg = pitchRad * 180.0f / M_PI;

    glPushMatrix();
    glLoadIdentity();
    glTranslatef(cx, cy, cz + altura * 0.5f); 
    glRotatef(yawDeg,   0, 0, 1);
    glRotatef(pitchDeg, 1, 0, 0);
    glRotatef(90.0f,    0, 1, 0);
    glScalef(escalaMalha, escalaMalha, escalaMalha);
    glTranslatef(0.0f, -minYMalha, 0.0f);
    glGetFloatv(GL_MODELVIEW_MATRIX, M);
    glPopMatrix();
}
public:
    // Construtor único: direção VETORIAL (normalizada internamente)
    Tiro(GLfloat x, GLfloat y, GLfloat z,
         GLfloat dx, GLfloat dy, GLfloat dz,
         GLfloat velocidade)
        : ColidivelCilindro(x, y, z, /*r=*/1.0f, /*h=*/5.0f)
    {
        float len = sqrtf(dx*dx + dy*dy + dz*dz);
        if (len < 1e-6f) { dx = 0; dy = 1; dz = 0; len = 1; }
        dirX = dx / len;
        dirY = dy / len;
        dirZ = dz / len;
        gVel = velocidade;

        SetEscalaColisor(1.0f);
        SetEixoLocal(0.0f, 1.0f, 0.0f);

        Assets &A   = Assets::Get();
        malhaBala   = &A.MalhaBala();
        textura     = A.TexBala();
        escalaMalha = A.EscalaBala();
        minYMalha   = A.MinYBala();
        SetBaseLocal(0, minYMalha, 0);
    }
    void Desenha();
    void Move(GLfloat deltaTime);
    bool IsValido();
    void Atingido(){valido = false;}
    void Configurar(Configuracao conf) {
        alturaMax  = conf.arena.altura;
        larguraMax = conf.arena.largura;
    }

};
#endif