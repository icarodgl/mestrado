#include "arena.h"
#include "assets.h"
#include "texture.h"
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include "lighting.h"
// ------------------------------------------------------------------
// Configurar
// ------------------------------------------------------------------
void Arena::Configurar(const Configuracao &conf)
{
    if (conf.arena.largura > 0)
        largura = (float)conf.arena.largura;
    if (conf.arena.altura > 0)
        profundidade = (float)conf.arena.altura;

    alturaParede = (conf.jogador.raioCabeca > 0)
                       ? (float)conf.jogador.raioCabeca
                       : 30.0f;

    
    Assets &A = Assets::Get();
    texturasSkybox = A.SkyboxFaces();
    texturasSkyboxNoite = A.SkyboxFacesNoite();

    // Offsets de apoio no chão (calculados uma vez pelo Assets)
    minYMalhaArvore = A.MinYArvore();
    minYMalhaCone = A.MinYCone();
}

// ------------------------------------------------------------------
// Skybox
// ------------------------------------------------------------------
void Arena::DesenhaSkybox() const
{
    const GLuint *skybox = lighting_is_night_mode() ? texturasSkyboxNoite
                                                    : texturasSkybox;
    if (!skybox)
        return;

    float s = 2000.0f;

    GLboolean ilum = glIsEnabled(GL_LIGHTING);
    if (ilum)
        glDisable(GL_LIGHTING);

    glDepthMask(GL_FALSE);
    texture_enable();
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

    int rotFace[6] = {
        270, // +X (right)
        90,  // -X (left)
        270, // +Y (top)
        0,   // -Y (baixo)
        0,   // +Z (front)
        180  // -Z (trás)
    };

    auto texUV = [&](int f, float u, float v)
    {
        float du = u - 0.5f, dv = v - 0.5f;
        float su = du, sv = dv;
        switch (rotFace[f])
        {
        case 90:
            su = -dv;
            sv = du;
            break;
        case 180:
            su = -du;
            sv = -dv;
            break;
        case 270:
            su = dv;
            sv = -du;
            break;
        default:
            break;
        }
        glTexCoord2f(su + 0.5f, sv + 0.5f);
    };

    struct
    {
        int tex;
        float n[3];
        float v[4][3];
    } faces[6] = {
        {0, {-1, 0, 0}, {{s, -s, -s}, {s, -s, s}, {s, s, s}, {s, s, -s}}},    // +X
        {1, {1, 0, 0}, {{-s, -s, s}, {-s, -s, -s}, {-s, s, -s}, {-s, s, s}}}, // -X
        {2, {0, 0, -1}, {{-s, -s, s}, {s, -s, s}, {s, s, s}, {-s, s, s}}},    // +Y
        {3, {0, 0, 1}, {{s, -s, -s}, {-s, -s, -s}, {-s, s, -s}, {s, s, -s}}}, // -Y
        {4, {0, -1, 0}, {{-s, s, -s}, {s, s, -s}, {s, s, s}, {-s, s, s}}},    // +Z
        {5, {0, 1, 0}, {{-s, -s, s}, {s, -s, s}, {s, -s, -s}, {-s, -s, -s}}}, // -Z
    };

    const float uvBase[4][2] = {
        {0.0f, 1.0f}, {1.0f, 1.0f}, {1.0f, 0.0f}, {0.0f, 0.0f}};

    for (int f = 0; f < 6; ++f)
    {
        if (skybox[faces[f].tex] == 0)
            continue;

        glBindTexture(GL_TEXTURE_2D, skybox[faces[f].tex]);
        glBegin(GL_QUADS);
        glNormal3f(faces[f].n[0], faces[f].n[1], faces[f].n[2]);
        for (int k = 0; k < 4; ++k)
        {
            texUV(f, uvBase[k][0], uvBase[k][1]);
            glVertex3fv(faces[f].v[k]);
        }
        glEnd();
    }

    texture_disable();
    glDepthMask(GL_TRUE);
    if (ilum)
        glEnable(GL_LIGHTING);
}

// ------------------------------------------------------------------
// Cones
// ------------------------------------------------------------------
void Arena::DesenhaCone(float x, float y) const
{
    Assets &A = Assets::Get();
    const mesh &m = A.MalhaCone();
    if (m.vertsPos.empty())
        return;

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f); // Blender Y-up -> jogo Z-up
    glScalef(escalaCone, escalaCone, escalaCone);
    glTranslatef(0.0f, -minYMalhaCone, 0.0f); // apoia no chão
    m.draw(A.TexCone());
    glPopMatrix();
}

void Arena::DesenhaLinhaDeConesArena() const
{
    if (numCones <= 0)
        return;

    float cx = -largura / 2;
    const float passo = largura / numCones;
    for (int i = 0; i < numCones; ++i)
    {
        DesenhaCone(cx, 0.0f);
        cx += passo;
    }
}

// ------------------------------------------------------------------
// Árvores
// ------------------------------------------------------------------
void Arena::DesenhaArvore(float x, float y, float angulo) const
{
    Assets &A = Assets::Get();
    const mesh &m = A.MalhaArvore();
    if (m.vertsPos.empty())
        return;

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glRotatef(angulo, 0.0f, 0.0f, 1.0f); // orienta ao longo da parede
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  // Blender Y-up -> jogo Z-up
    glScalef(escalaArvore, escalaArvore, escalaArvore);
    glTranslatef(0.0f, -minYMalhaArvore, 0.0f); // apoia no chão
    m.draw(A.TexArvore());
    glPopMatrix();
}

void Arena::DesenhaArvoresParedes() const
{
    Assets &A = Assets::Get();
    if (A.MalhaArvore().vertsPos.empty())
        return;

    float w = largura / 2.0f;
    float d = profundidade / 2.0f;

    float div = 100.0;
    // Paredes Sul/Norte (ao longo de X)
    for (int i = 0; i < (w/div); ++i)
    {
        float t = (i + 0.5f) / (w/div);
        float x = -w + t * largura;
        DesenhaArvore(x, -d, 90.0f);
        DesenhaArvore(x, -d, 0.0f);
        DesenhaArvore(x, d, 90.0f);
        DesenhaArvore(x, d, 0.0f);
    }

    // Paredes Oeste/Leste (ao longo de Y)
    for (int i = 0; i < (d/div); ++i)
    {
        float t = (i + 0.5f) / (d/div);
        float y = -d + t * profundidade;
        DesenhaArvore(-w, y, 0.0f);
        DesenhaArvore(w, y, 0.0f);
        DesenhaArvore(-w, y, 90.0f);
        DesenhaArvore(w, y, 90.0f);
    }
}

// ------------------------------------------------------------------
// Desenha
// ------------------------------------------------------------------
void Arena::Desenha() const
{
    float w = largura / 2.0f;
    float d = profundidade / 2.0f;

    DesenhaSkybox();

    // Cones na linha central
    DesenhaLinhaDeConesArena();

    // Chão
    Assets &A = Assets::Get();
    GLuint texChao = A.TexChao();

    GLfloat matChao[] = {0.2f, 0.6f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, matChao);

    if (texChao)
    {
        float texSize = w/200;
        texture_enable();
        glBindTexture(GL_TEXTURE_2D, texChao);
        glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);
        glTexCoord2f(0.0f, 0.0f);
        glVertex3f(-w, -d, 0);
        glTexCoord2f(texSize, 0.0f);
        glVertex3f(w, -d, 0);
        glTexCoord2f(texSize, texSize);
        glVertex3f(w, d, 0);
        glTexCoord2f(0.0f, texSize);
        glVertex3f(-w, d, 0);
        glEnd();
        texture_disable();
    }
    else
    {
        glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);
        glVertex3f(-w, -d, 0);
        glVertex3f(w, -d, 0);
        glVertex3f(w, d, 0);
        glVertex3f(-w, d, 0);
        glEnd();
    }

    DesenhaArvoresParedes();
}