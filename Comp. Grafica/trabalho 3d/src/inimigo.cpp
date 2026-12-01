#include "inimigo.h"
#include "texture.h"
#include <math.h>
#include <stdio.h>
#include "assets.h"

Inimigo::Inimigo()
    : ColidivelCilindro(0, 0, 0, 20.0f, 80.0f)
{
    SetOffsetLocal(0, 0, 0);
    SetEixoLocal(0, 0, 0);
    SetBaseLocal(0, 0, 0);
}

void Inimigo::Configurar()
{
    Assets &A = Assets::Get();
    m_anim.setFrames(&A.FramesInimigo());
    m_anim.setFPS(20.0f);
    m_anim.setLoop(true);
}

void Inimigo::Atualiza(float dt) { m_anim.update(dt); }

void Inimigo::SetPosicao(GLfloat x, GLfloat y, GLfloat z)
{
    cx = x;
    cy = y;
    cz = z;
}

void Inimigo::SetArmaLook(const float alvo[3])
{
    // Origem da arma = mão do inimigo, aproximada por (cx, cy, cz + 45)
    // (mesmo ponto em que você já posiciona o inimigo no mundo)
    float ox = cx;
    float oy = cy;
    float oz = cz + 45.0f;

    float dx = alvo[0] - ox;
    float dy = alvo[1] - oy;
    float dz = alvo[2] - oz;

    // ---- Yaw: rotação no plano XY do MUNDO ----
    // A arma "para" no plano horizontal é a projeção de (dx, dy)
    armaAngulo = atan2f(dy, dx) * 180.0f / M_PI;
    armaAngulo+=90; // acertinho leve.
    float maxAng = 60.0;
    if (armaAngulo > maxAng)
        armaAngulo = maxAng;
    if (armaAngulo < -maxAng)
        armaAngulo = -maxAng;


    // ---- Pitch: inclinação vertical ----
    // Distância horizontal no plano XY:
    float distXY = sqrtf(dx * dx + dy * dy);
    armaPitch = atan2f(dz, distXY) * 180.0f / M_PI;

    // Clamps de segurança (mesma faixa do Personagem: -60/+60)
    if (armaPitch > maxAng)
        armaPitch = maxAng;
    if (armaPitch < -maxAng)
        armaPitch = -maxAng;
}
void Inimigo::DesenhaArma() const
{
    const mesh &mArma = Assets::Get().MalhaArma();
    if (mArma.vertsPos.empty()) return;

    const mesh *malhaAtiva = m_anim.getCurrentMesh();
    if (!malhaAtiva || malhaAtiva->vertsPos.size() < 7767) return;

    const pos &mao = malhaAtiva->vertsPos[7767 - 1];

    GLuint texArma = Assets::Get().TexArma();

    glPushMatrix();

    // posiciona no mundo + apoia o modelo do inimigo
    glTranslatef(cx, cy, cz);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);   // Blender Y-up -> Z-up
    glScalef(escala, escala, escala);

    // pivô = mão
    glTranslatef(mao.x, mao.y, mao.z);

    // glRotatef(180.0f, 0.0f, 0.0f, 1.0f);
    // yaw/pitch em relação ao mundo — aplicados DEPOIS do flip local
    glRotatef(armaAngulo, 0.0f, 1.0f, 0.0f);
    glRotatef(-armaPitch,  1.0f, 0.0f, 0.0f);

    // escala da arma + offset do cano
    glScalef(escalaArma, escalaArma, escalaArma);
    // (mantenha o offset do cano, se houver)

    Material matArma;
    matArma.ambient[0]  = matArma.ambient[1]  = matArma.ambient[2]  = 0.2f;
    matArma.diffuse[0]  = matArma.diffuse[1]  = matArma.diffuse[2]  = 1.0f;
    matArma.specular[0] = matArma.specular[1] = matArma.specular[2] = 1.0f;
    matArma.specular[3] = 1.0f;
    matArma.shininess   = 120.0f;

    mArma.draw(texArma, matArma);
    glPopMatrix();
}

void Inimigo::Desenha() const
{
    if (!vivo)
        return;
    if (m_anim.empty())
        return;

    GLuint texIni = Assets::Get().TexInimigo();

    // ---- 1) Corpo do inimigo ----
    glPushMatrix();
    glTranslatef(cx, cy, cz);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glScalef(escala, escala, escala);
    m_anim.draw(texIni);
    glPopMatrix();

    DesenhaArma();
    DesenhaDebug();
}

bool Inimigo::GetPoseCano(float &px, float &py, float &pz,
                          float &dx, float &dy, float &dz) const
{
    const mesh &mArma = Assets::Get().MalhaArma();
    if (mArma.vertsPos.empty())
        return false;

    const mesh *malhaAtiva = m_anim.getCurrentMesh();
    if (!malhaAtiva || malhaAtiva->vertsPos.size() < 7767)
        return false;

    const pos &mao = malhaAtiva->vertsPos[7767 - 1];

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // MESMA cadeia do DesenhaArma
    glTranslatef(cx, cy, cz);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glScalef(escala, escala, escala);

    glTranslatef(mao.x, mao.y, mao.z);

    glRotatef(armaAngulo, 0.0f, 1.0f, 0.0f);
    glRotatef(-armaPitch,  1.0f, 0.0f, 0.0f);

    glScalef(escalaArma, escalaArma, escalaArma);

    // se você quiser a "boca do cano" em vez do pivô, avance um pouco:
    glTranslatef(0.0f, 0.05f, 1.1f);

    GLfloat mv[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, mv);
    glPopMatrix();

    px = mv[12]; py = mv[13]; pz = mv[14];
    dx = mv[8];  dy = mv[9];  dz = mv[10];

    float len = sqrtf(dx * dx + dy * dy + dz * dz);
    if (len < 1e-6f) { dx = 0; dy = 1; dz = 0; return true; }
    dx /= len; dy /= len; dz /= len;
    return true;
}
Tiro *Inimigo::Atirar(GLfloat tempoAtualMs, GLfloat velocidadeTiro)
{
    if (!vivo) return nullptr;

    // Cadência: só atira se passou tempo suficiente
    if (tempoAtualMs - tempoUltimoTiro < intervaloTiro)
        return nullptr;

    // Pose do cano
    float px, py, pz, dx, dy, dz;
    if (!GetPoseCano(px, py, pz, dx, dy, dz))
        return nullptr;

    tempoUltimoTiro = tempoAtualMs;
    return new Tiro(px, py, pz, dx, dy, dz, velocidadeTiro);
}