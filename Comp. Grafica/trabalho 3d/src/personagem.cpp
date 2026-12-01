#include <math.h>
#include <stdio.h>
#include <vector>
#include "personagem.h"
#include "tiro.h"
#include "utils.h"
#include "objloader.h"
#include <GL/gl.h>
#include <GL/glut.h>
#include "animation.h"
#include "texture.h"
#include "assets.h"
using namespace std;


// Helpers que substituem os antigos garante*
static const mesh &malhaPersonagemRef() { return Assets::Get().MalhaPersonagem(); }
static const mesh &malhaArmaRef()       { return Assets::Get().MalhaArma(); }
static GLuint      texturaArmaId()      { return Assets::Get().TexArma(); }
static GLuint      texturaPersonagemId()      { return Assets::Get().TexPersonagem(); }
static float       malhaEscalaVal()     { return Assets::Get().EscalaPersonagem(); }
static float       malhaMinYVal()       { return Assets::Get().MinYPersonagem(); }
static float       escalaArmaVal()      { return Assets::Get().EscalaArma(); }


void Personagem::AtualizaLanterna()
{
    mesh malhaArma = malhaArmaRef();
    if (malhaArma.vertsS.empty())
        return;

    // ---------- 1) Descobre a malha ativa (igual ao Atirar/DesenhaArma) ----------
    const mesh *malhaAtiva = nullptr;
    switch (direcaoAtual)
    {
    case DIR_FRENTE:
        malhaAtiva = animAndandoFrente.getCurrentMesh();
        break;
    case DIR_TRAS:
        malhaAtiva = animAndandoTras.getCurrentMesh();
        break;
    case DIR_ESQ:
        malhaAtiva = animAndandoEsq.getCurrentMesh();
        break;
    case DIR_DIR:
        malhaAtiva = animAndandoDir.getCurrentMesh();
        break;
    default:
        malhaAtiva = animParado.getCurrentMesh();
        break;
    }
    if (!malhaAtiva || malhaAtiva->vertsPos.size() < 196)
        return;

    const pos &mao = malhaAtiva->vertsPos[196 - 1];

    // ---------- 2) Empilha a MESMA cadeia do Atirar/DesenhaArma ----------
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glTranslatef(gX, gY, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(theta + 180.0f, 0.0f, 1.0f, 0.0f);
    glScalef(escalaArmaVal(), escalaArmaVal(), escalaArmaVal());
    glTranslatef(0.0f, -escalaArmaVal(), 0.0f);

    glTranslatef(mao.x, mao.y, mao.z);

    glRotatef(thetaArma, 0.0f, 1.0f, 0.0f);      // yaw
    glRotatef(thetaArmaPitch, 1.0f, 0.0f, 0.0f); // pitch

    glScalef(escalaArmaVal(), escalaArmaVal(), escalaArmaVal());
    glTranslatef(0.0f, 0.0f, 1.2f);

    GLfloat mv[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, mv);
    glPopMatrix();

    // ---------- 3) Extrai posição e direção do cano ----------
    GLfloat posX = mv[12], posY = mv[13], posZ = mv[14];

    GLfloat dirX = mv[8], dirY = mv[9], dirZ = mv[10];
    float len = sqrtf(dirX * dirX + dirY * dirY + dirZ * dirZ);
    if (len > 1e-6f)
    {
        dirX /= len;
        dirY /= len;
        dirZ /= len;
    }
    else
    {
        dirX = 0;
        dirY = 1;
        dirZ = 0;
    }

    // ---------- 4) Configura GL_LIGHT7 como spot do cano ----------
    const GLenum L = GL_LIGHT7;

    GLfloat pos[4] = {posX, posY, posZ, 1.0f}; // w=1 => spot/point
    GLfloat spotDir[3] = {dirX, dirY, dirZ};
    GLfloat spotCutoff = 22.0f; // abertura do facho (graus)
    GLfloat spotExp = 12.0f;    // concentração do facho

    GLfloat ambient[4] = {0.00f, 0.00f, 0.00f, 1.0f};
    GLfloat diffuse[4] = {1.00f, 0.97f, 0.82f, 1.0f}; // tom levemente amarelado
    GLfloat specular[4] = {1.00f, 1.00f, 1.00f, 1.0f};

    if (lanternaAcesa)
    {
        glEnable(L);

        glLightfv(L, GL_POSITION, pos);
        glLightfv(L, GL_AMBIENT, ambient);
        glLightfv(L, GL_DIFFUSE, diffuse);
        glLightfv(L, GL_SPECULAR, specular);

        // atenuação: alcance moderado (ajuste ao seu mundo)
        glLightf(L, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(L, GL_LINEAR_ATTENUATION, 0.0025f);
        glLightf(L, GL_QUADRATIC_ATTENUATION, 0.0f);

        // forma de spot
        glLightfv(L, GL_SPOT_DIRECTION, spotDir);
        glLightf(L, GL_SPOT_CUTOFF, spotCutoff);
        glLightf(L, GL_SPOT_EXPONENT, spotExp);
    }
    else
    {
        glDisable(L);
    }
}


void Personagem::DesenhaArma()
{
    const mesh &m = malhaArmaRef();
    if (m.vertsPos.empty()) return;

    // ---- Malha ativa da animação ----
    const mesh *malhaAtiva = nullptr;
    switch (direcaoAtual)
    {
    case DIR_FRENTE:
        malhaAtiva = animAndandoFrente.getCurrentMesh();
        break;
    case DIR_TRAS:
        malhaAtiva = animAndandoTras.getCurrentMesh();
        break;
    case DIR_ESQ:
        malhaAtiva = animAndandoEsq.getCurrentMesh();
        break;
    case DIR_DIR:
        malhaAtiva = animAndandoDir.getCurrentMesh();
        break;
    default:
        malhaAtiva = animParado.getCurrentMesh();
        break;
    }
    if (!malhaAtiva || malhaAtiva->vertsPos.size() < 100)
        return;

    // ---- Vértice 100 = posição da mão (1-based no .obj) ----
    // ombro  face# 1014 : vert# (196 201 202)

    const pos &mao = malhaAtiva->vertsPos[196 - 1];

    // ---- Mesma transformação do corpo ----
    glPushMatrix();

    glTranslatef(gX, gY, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);       // deita Blender Y-up
    glRotatef(theta + 180, 0.0f, 1.0f, 0.0f); // gira com o corpo
    glScalef(malhaEscalaVal(), malhaEscalaVal(), malhaEscalaVal());
    glTranslatef(0.0f, -malhaMinYVal(), 0.0f);

    // ---- Ancora no vértice 100 (coordenadas Blender) ----
    glTranslatef(mao.x, mao.y, mao.z);

    // ---- Mira do mouse ----
    glRotatef(thetaArma, 0.0f, 1.0f, 0.0f);      // yaw
    glRotatef(thetaArmaPitch, 1.0f, 0.0f, 0.0f); // pitch

    // ---- Corrige pivô da arma + escala ----
    glTranslatef(0.0f, 0.0f, 0.0f); // põe o cabo (minY) na mão
    glScalef(escalaArmaVal(), escalaArmaVal(), escalaArmaVal());

        Material matArma;
        matArma.ambient[0]    = matArma.ambient[1]    = matArma.ambient[2]    = 0.2f;
        matArma.diffuse[0]    = matArma.diffuse[1]    = matArma.diffuse[2]    = 1.0f;
        matArma.specular[0]   = matArma.specular[1]   = matArma.specular[2]   = 1.0f;
        matArma.specular[3]   = 1.0f;
        matArma.shininess     = 120.0f;

    m.draw(texturaArmaId(),matArma);
    glPopMatrix();
}

void Personagem::GaranteAnimacao()
{
    if (animCarregada)
        return;

    animParado.load("src/assets/mirando.obj", 0, 0);
    animParado.setFPS(1.0f);
    animParado.setLoop(true);

    animAndandoFrente.load("src/assets/andando_frente/passo%d.obj", 1, 24);
    animAndandoFrente.setFPS(24.0f);
    animAndandoFrente.setLoop(true);

    animAndandoTras.load("src/assets/andando_tras/passo%d.obj", 1, 11);
    animAndandoTras.setFPS(12.0f);
    animAndandoTras.setLoop(true);

    animAndandoEsq.load("src/assets/andando_esq/passo%d.obj", 1, 5);
    animAndandoEsq.setFPS(12.0f);
    animAndandoEsq.setLoop(true);

    animAndandoDir.load("src/assets/andando_dir/passo%d.obj", 1, 5);
    animAndandoDir.setFPS(12.0f);
    animAndandoDir.setLoop(true);

    animCarregada = true;
}
void Personagem::AtualizaAnimacaoAnim(float dt)
{
    if (!animCarregada)
        return;

    // Atualiza todas as animações ativas (só a "atual" precisa de dt,
    // mas resetar as outras evita saltos ao trocar de direção)
    switch (direcaoAtual)
    {
    case DIR_FRENTE:
        animAndandoFrente.update(dt);
        break;
    case DIR_TRAS:
        animAndandoTras.update(dt);
        break;
    case DIR_ESQ:
        animAndandoEsq.update(dt);
        break;
    case DIR_DIR:
        animAndandoDir.update(dt);
        break;
    case DIR_NENHUMA:
    default:
        animParado.update(dt);
        // reseta as outras para começarem do frame 0 ao retomar
        animAndandoFrente.reset();
        animAndandoTras.reset();
        animAndandoEsq.reset();
        animAndandoDir.reset();
        break;
    }

    emMovimento = (direcaoAtual != DIR_NENHUMA);

    // guarda posição para o próximo frame (não mais usado para decidir animação)
    ultimoX = gX;
    ultimoY = gY;
}
void Personagem::DesenhaPersonagem(GLfloat x, GLfloat y)
{

    // Verifica se há animação carregada
    if (animParado.empty() && animAndandoFrente.empty())
        return;

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(theta + 180, 0.0f, 1.0f, 0.0f);
    glScalef(malhaEscalaVal(), malhaEscalaVal(), malhaEscalaVal());
    glTranslatef(0.0f, -malhaMinYVal(), 0.0f);

    switch (direcaoAtual)
    {
    case DIR_FRENTE:
        animAndandoFrente.draw(texturaPersonagemId());
        break;
    case DIR_TRAS:
        animAndandoTras.draw(texturaPersonagemId());
        break;
    case DIR_ESQ:
        animAndandoEsq.draw(texturaPersonagemId());
        break;
    case DIR_DIR:
        animAndandoDir.draw(texturaPersonagemId());
        break;
    case DIR_NENHUMA:
    default:
        animParado.draw(texturaPersonagemId());
        break;
    }

    glPopMatrix();

    // SetPosColisor(gX, gY, 0.0);
}
void Personagem::GirarArma(int x, int y)
{
    GLfloat dx = x - gX;
    GLfloat dy = y - gY;
    GLfloat angulo = (atan2f(dy, dx) * 180.0f / M_PI) - 90;
    if (angulo > 60 or angulo < -60)
        return;
    thetaArma = angulo;
}

void Personagem::Mover(GLfloat dir)
{

    GLfloat rad = this->theta * M_PI / 180.0f;
    GLfloat vx = -sinf(rad) * (dir * velocidade);
    GLfloat vy = cosf(rad) * (dir * velocidade);

    // arena Altura
    if ((gY > ((0 - raioCabeca)) and vy > 0) or (gY < -((alturaArena / 2) - raioCabeca) and vy < 0))
        return;

    // arena Largura
    if ((gX > ((larguraArena / 2) - raioCabeca) and vx > 0) or (gX < -((larguraArena / 2) - raioCabeca) and vx < 0))
        return;

    gX += vx;
    gY += vy;
    gZ = 0.0;

    SetPosColisor(gX, gY, gZ); 
}
void Personagem::MoverLado(GLfloat dir)
{
    GLfloat rad = this->theta * M_PI / 180.0f;
    GLfloat vx =   cosf(rad)* (dir * velocidade);
    GLfloat vy = sinf(rad) * (dir * velocidade);

    // Limites da arena no eixo X (considerando o raio da cabeça)
    if ((gX >  (larguraArena - raioCabeca) && dir > 0) ||
        (gX < -(larguraArena - raioCabeca) && dir < 0))
        return;
    gX += vx;
    gY += vy;
    gZ = 0.0;
    SetPosColisor(gX, gY, gZ);
}
Tiro *Personagem::Atirar(GLfloat VelocidadeTiro)
{
    const float zFallback = 50.0f;

    if (malhaArmaRef().vertsPos.empty())
        return new Tiro(gX, gY, zFallback, 0, 1, 0, VelocidadeTiro);

    // malha ativa (igual ao DesenhaArma)
    const mesh *malhaAtiva = nullptr;
    switch (direcaoAtual)
    {
    case DIR_FRENTE:
        malhaAtiva = animAndandoFrente.getCurrentMesh();
        break;
    case DIR_TRAS:
        malhaAtiva = animAndandoTras.getCurrentMesh();
        break;
    case DIR_ESQ:
        malhaAtiva = animAndandoEsq.getCurrentMesh();
        break;
    case DIR_DIR:
        malhaAtiva = animAndandoDir.getCurrentMesh();
        break;
    default:
        malhaAtiva = animParado.getCurrentMesh();
        break;
    }
    if (!malhaAtiva || malhaAtiva->vertsPos.size() < 196)
        return new Tiro(gX, gY, zFallback, 0, 1, 0, VelocidadeTiro);

    const pos &mao = malhaAtiva->vertsPos[196 - 1]; // só para a cadeia

    // ===== MESMA cadeia de DesenhaArma, lida no final =====
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glTranslatef(gX, gY, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(theta + 180.0f, 0.0f, 1.0f, 0.0f);
    glScalef(malhaEscalaVal(), malhaEscalaVal(), malhaEscalaVal());
    glTranslatef(0.0f, -malhaMinYVal(), 0.0f);

    // ---- pivô da ARMA (não do tiro) ----
    glTranslatef(mao.x, mao.y, mao.z);

    glRotatef(thetaArma, 0.0f, 1.0f, 0.0f);      // yaw
    glRotatef(thetaArmaPitch, 1.0f, 0.0f, 0.0f); // pitch

    // se quiser colocar o pivô da arma no minY do OBJ da arma:
    // glTranslatef(0.0f, -armaMinY, 0.0f);

    glScalef(escalaArmaVal(), escalaArmaVal(), escalaArmaVal());
    glTranslatef(0.0f, 0.05f, 1.1f);

    GLfloat mv[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, mv);
    glPopMatrix();

    // origem = pivô da arma no mundo
    float sX = mv[12], sY = mv[13], sZ = mv[14];

    // // direção = eixo do cano da arma (coluna Y da MODELVIEW)
    // float dx = mv[4], dy = mv[5], dz = mv[6];

    // direção = eixo do cano da arma (coluna Z da MODELVIEW, pois o OBJ aponta em +Z)
    float dx = mv[8], dy = mv[9], dz = mv[10];
    {
        float len = sqrtf(dx * dx + dy * dy + dz * dz);
        if (len < 1e-6f)
        {
            dx = 0;
            dy = 1;
            dz = 0;
            len = 1.0f;
        }
        dx /= len;
        dy /= len;
        dz /= len;
    }

    return new Tiro(sX, sY, sZ, dx, dy, dz, VelocidadeTiro);
}


GLfloat Personagem::CalculaBalancoPasso(GLfloat amplitude) const
{
    return sinf(fasePasso) * amplitude * 0.06;
}

void Personagem::AtualizaAnimacao(GLfloat dt)
{
    const GLfloat dx = gX - ultimoX;
    const GLfloat dy = gY - ultimoY;
    const float dist = sqrtf(dx * dx + dy * dy);

    if (dist > 0.01f)
    {
        emMovimento = true;
        tempoSemMover = 0.0f;
    }
    else
    {
        tempoSemMover += dt * 1000;
        if (tempoSemMover > 0.1f)
            emMovimento = false; // histerese de 100ms
    }

    fasePasso += dist * 0.05f; // balanço 2D antigo (pode manter para a arma)
    ultimoX = gX;
    ultimoY = gY;
}

void Personagem::SetDirecaoMovimento(int dx, int dy)
{
    if (dx == 0 && dy == 0)
        direcaoAtual = DIR_NENHUMA;
    else if (dy > 0)
        direcaoAtual = DIR_FRENTE;
    else if (dy < 0)
        direcaoAtual = DIR_TRAS;
    else if (dx < 0)
        direcaoAtual = DIR_ESQ;
    else if (dx > 0)
        direcaoAtual = DIR_DIR;
}

void Personagem::Desenha()
{
    DesenhaPersonagem(gX, gY);
    DesenhaArma();
    DesenhaDebug();
    AtualizaLanterna();
}

// personagem.cpp
bool Personagem::GetPoseCano(float &px, float &py, float &pz,
                             float &dx, float &dy, float &dz) const
{
    if (malhaArmaRef().vertsPos.empty())
        return false;

    const mesh *malhaAtiva = nullptr;
    switch (direcaoAtual)
    {
    case DIR_FRENTE:
        malhaAtiva = animAndandoFrente.getCurrentMesh();
        break;
    case DIR_TRAS:
        malhaAtiva = animAndandoTras.getCurrentMesh();
        break;
    case DIR_ESQ:
        malhaAtiva = animAndandoEsq.getCurrentMesh();
        break;
    case DIR_DIR:
        malhaAtiva = animAndandoDir.getCurrentMesh();
        break;
    default:
        malhaAtiva = animParado.getCurrentMesh();
        break;
    }
    if (!malhaAtiva || malhaAtiva->vertsPos.size() < 196)
        return false;

    const pos &mao = malhaAtiva->vertsPos[196 - 1];

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glTranslatef(gX, gY, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(theta + 180.0f, 0.0f, 1.0f, 0.0f);
    glScalef(malhaEscalaVal(), malhaEscalaVal(), malhaEscalaVal());
    glTranslatef(0.0f, -malhaMinYVal(), 0.0f);

    glTranslatef(mao.x, mao.y, mao.z);

    glRotatef(thetaArma, 0.0f, 1.0f, 0.0f);
    glRotatef(thetaArmaPitch, 1.0f, 0.0f, 0.0f);

    glScalef(escalaArmaVal(), escalaArmaVal(), escalaArmaVal());
    glTranslatef(0.0f, 0.2f, 0.3f);

    GLfloat mv[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, mv);
    glPopMatrix();

    px = mv[12];
    py = mv[13];
    pz = mv[14];
    dx = mv[8];
    dy = mv[9];
    dz = mv[10];

    float len = sqrtf(dx * dx + dy * dy + dz * dz);
    if (len < 1e-6f)
    {
        dx = 0;
        dy = 1;
        dz = 0;
    }
    else
    {
        dx /= len;
        dy /= len;
        dz /= len;
    }
    return true;
}
