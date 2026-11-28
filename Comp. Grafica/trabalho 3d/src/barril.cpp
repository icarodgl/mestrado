#include "barril.h"
#include "tiro.h"
#include <math.h>
#include <stdio.h>
#include "texture.h"
#include <GL/glut.h> 

// ---------- Estáticos do Barril ----------
mesh   Barril::malhaBarril;
bool   Barril::malhaCarregada     = false;
float  Barril::escalaMalha        = 48.0f;
float  Barril::minYMalha          = 0.0f;
GLuint Barril::texturaBarril      = 0;
bool   Barril::texturaCarregada   = false;

Barril::~Barril() {
    delete inimigo;
    inimigo = nullptr;
}

void Barril::garanteTextura() {
    if (texturaCarregada) return;
    texturaBarril = loadBMP("src/assets/barril.bmp");
    if (texturaBarril == 0)
        fprintf(stderr, "Barril: FALHA ao carregar barril.bmp\n");
    else
        printf("Barril: textura OK texId=%u\n", texturaBarril);
    texturaCarregada = true;
}

void Barril::garanteMalha() {
    if (malhaCarregada) return;
    if (!malhaBarril.loadMesh("src/assets/barril.obj"))
        fprintf(stderr, "Falha ao carregar barril.obj\n");
    malhaBarril.inverterTextura();
    malhaCarregada = true;
}

void Barril::Configurar(Configuracao conf, const std::vector<mesh>* frames) {
    vida = conf.barril.vida;
    if (conf.barril.velocidade) velocidade = conf.barril.velocidade;
    maxDistBarril = conf.arena.altura;

    if (temInimigo && frames && !frames->empty()) {
        if (!inimigo) inimigo = new Inimigo();
        inimigo->Configurar(frames);
    }
}

void Barril::Move(GLfloat dt) {
    if (!isfinite(dt) || dt <= 0.0f) dt = 1;
    cy -= velocidade * dt;
    anguloRotacao += 150.0f * dt;
    if (anguloRotacao > 360.0f) anguloRotacao -= 360.0f;
    SetRotateColisorX(0);
    SetRotateColisorY(90);
    SetRotateColisorZ(-anguloRotacao);
}

void Barril::Desenha() {
    if (!malhaBarril.vertsPos.empty()) {
        glPushMatrix();
        glTranslatef(cx, cy, cz);
        glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
        glRotatef(-anguloRotacao, 0.0f, 1.0f, 0.0f);
        glScalef(escalaMalha, escalaMalha, escalaMalha);
        // glTranslatef(0.0f, 0, 0.0f);
        malhaBarril.draw(texturaBarril);
        glPopMatrix();
        if (temInimigo && inimigo)
        inimigo->Desenha();
    }


    DesenhaVida();
    DesenhaDebug();
}
void Barril::DesenhaVida() {
    if (vida <= 0) return;

    char texto[8];
    snprintf(texto, sizeof(texto), "%d", vida);

    glPushMatrix();
    glTranslatef(cx, cy+50, cz);

    // Billboard
    GLfloat mv[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, mv);
    mv[0] = 1; mv[1] = 0; mv[2]  = 0;
    mv[4] = 0; mv[5] = 1; mv[6]  = 0;
    mv[8] = 0; mv[9] = 0; mv[10] = 1;
    glLoadMatrixf(mv);

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glColor4f(1, 1, 1, 1);

    // centraliza
    int largura = 0;
    for (const char* c = texto; *c; ++c)
        largura += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, *c);
    glRasterPos3f(-largura * 0.5f, 0.0f, 0.0f);
    for (const char* c = texto; *c; ++c)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glPopMatrix();
}
void Barril::AtualizaInimigo(float dt, GLfloat lookX, GLfloat lookY, GLfloat lookZ) {
    if (!inimigo) return;

    float dx = lookX - cx;
    float dy = lookY - cy;
    float angulo = atan2f(dy, dx) * 180.0f / M_PI;

    inimigo->Atualiza(dt);
    inimigo->SetPosicao(cx-escalaMalha*1.5, cy, cz+45);
    inimigo->SetArmaLook(angulo);
}

bool Barril::Valido() {
    return (vida > 0 && cy > -(maxDistBarril)/2);
}

void Barril::Atingido() { vida--; }

Tiro* Barril::Atirar(GLfloat, GLfloat) { return nullptr; }