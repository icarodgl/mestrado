#include "lighting.h"
#include <string.h>
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

static Light s_lights[LIGHTING_MAX_LIGHTS];
static int s_count = 0;
static GLfloat s_globalAmbient[4] = {0.15f, 0.15f, 0.15f, 1.0f};
static bool s_nightMode = false;
static bool debug = false;

void lighting_debug(bool d)
{
    debug = d;
}
static Light light_default()
{
    Light l;
    memset(&l, 0, sizeof(l));
    l.type = LIGHT_DIRECTIONAL;
    l.ambient[0] = l.ambient[1] = l.ambient[2] = 0.10f;
    l.ambient[3] = 1.0f;
    l.diffuse[0] = l.diffuse[1] = l.diffuse[2] = 0.90f;
    l.diffuse[3] = 1.0f;
    l.specular[0] = l.specular[1] = l.specular[2] = 0.50f;
    l.specular[3] = 1.0f;
    l.position[0] = 300;
    l.position[1] = 500;
    l.position[2] = 300;
    l.position[3] = 0.0f;
    l.attenuation[0] = 1.0f;
    l.attenuation[1] = 0.0f;
    l.attenuation[2] = 0.0f;
    l.enabled = true;
    return l;
}

void lighting_init(void)
{
    s_count = 0;
    for (int i = 0; i < LIGHTING_MAX_LIGHTS; ++i)
    {
        s_lights[i] = light_default();
        s_lights[i].enabled = false;
    }
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, s_globalAmbient);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
}

void lighting_enable_global_ambient(GLfloat r, GLfloat g, GLfloat b)
{
    s_globalAmbient[0] = r;
    s_globalAmbient[1] = g;
    s_globalAmbient[2] = b;
    s_globalAmbient[3] = 1.0f;
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, s_globalAmbient);
}

int lighting_add(Light l)
{
    if (s_count >= LIGHTING_MAX_LIGHTS)
        return -1;
    s_lights[s_count] = l;
    return s_count++;
}

void lighting_remove(int idx)
{
    if (idx < 0 || idx >= s_count)
        return;
    for (int i = idx; i < s_count - 1; ++i)
        s_lights[i] = s_lights[i + 1];
    --s_count;
}

Light *lighting_get(int idx)
{
    if (idx < 0 || idx >= s_count)
        return nullptr;
    return &s_lights[idx];
}

void lighting_set_enabled(int idx, bool on)
{
    if (idx < 0 || idx >= s_count)
        return;
    s_lights[idx].enabled = on;
}

int lighting_count(void) { return s_count; }

void lighting_apply(void)
{
    if (debug)
        lighting_debug_draw();

    if (s_nightMode)
    {
        // Apaga tudo e acende UMA luz azulada fraca vinda de cima
        for (int i = 0; i < LIGHTING_MAX_LIGHTS; ++i)
            glDisable(GL_LIGHT0 + i);

        GLenum id = GL_LIGHT0;
        GLfloat pos[4] = {-0.3f, 0.2f, 1.0f, 0.0f};   // direcional, quase de cima
        GLfloat amb[4] = {0.02f, 0.03f, 0.06f, 1.0f}; // ambiente azulado bem fraco
        GLfloat dif[4] = {0.10f, 0.14f, 0.22f, 1.0f}; // difusa azulada fraca
        GLfloat spc[4] = {0.05f, 0.06f, 0.08f, 1.0f}; // quase nada de brilho

        glLightfv(id, GL_POSITION, pos);
        glLightfv(id, GL_AMBIENT, amb);
        glLightfv(id, GL_DIFFUSE, dif);
        glLightfv(id, GL_SPECULAR, spc);
        glLightf(id, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(id, GL_LINEAR_ATTENUATION, 0.0f);
        glLightf(id, GL_QUADRATIC_ATTENUATION, 0.0f);
        glLightf(id, GL_SPOT_CUTOFF, 180.0f);
        glEnable(id);
        return;
    }

    for (int i = 0; i < LIGHTING_MAX_LIGHTS; ++i)
    {
        GLenum id = GL_LIGHT0 + i;
        if (i < s_count && s_lights[i].enabled)
        {
            Light &L = s_lights[i];
            // A posição é enviada na MODELVIEW atual (já com gluLookAt aplicado)
            glLightfv(id, GL_POSITION, L.position);
            glLightfv(id, GL_AMBIENT, L.ambient);
            glLightfv(id, GL_DIFFUSE, L.diffuse);
            glLightfv(id, GL_SPECULAR, L.specular);
            if (L.type == LIGHT_POINT)
            {
                glLightf(id, GL_CONSTANT_ATTENUATION, L.attenuation[0]);
                glLightf(id, GL_LINEAR_ATTENUATION, L.attenuation[1]);
                glLightf(id, GL_QUADRATIC_ATTENUATION, L.attenuation[2]);
            }
            else
            {
                glLightf(id, GL_CONSTANT_ATTENUATION, 1.0f);
                glLightf(id, GL_LINEAR_ATTENUATION, 0.0f);
                glLightf(id, GL_QUADRATIC_ATTENUATION, 0.0f);
            }
            glEnable(id);
        }
        else
        {
            glDisable(id);
        }
    }
}

// ------------------------------------------------------------------
// Presets
// ------------------------------------------------------------------

void lighting_preset_jogo(void)
{
    s_count = 0;

    // Luz principal (key) — direcional de cima e um pouco para o lado
    Light key = light_default();
    key.type = LIGHT_DIRECTIONAL;
    key.position[0] = 400;
    key.position[1] = 800;
    key.position[2] = 300;
    key.position[3] = 0;
    key.diffuse[0] = 1.0f;
    key.diffuse[1] = 1.0f;
    key.diffuse[2] = 1.0f;
    key.specular[0] = 0.3f;
    key.specular[1] = 0.3f;
    key.specular[2] = 0.3f;
    lighting_add(key);

    // Fill — direcional vindo de baixo, cor fria, intensidade baixa
    Light fill = light_default();
    fill.type = LIGHT_DIRECTIONAL;
    fill.position[0] = -300;
    fill.position[1] = -200;
    fill.position[2] = -200;
    fill.position[3] = 0;
    fill.ambient[0] = 0.0f;
    fill.ambient[1] = 0.0f;
    fill.ambient[2] = 0.0f;
    fill.diffuse[0] = 0.25f;
    fill.diffuse[1] = 0.30f;
    fill.diffuse[2] = 0.45f;
    fill.specular[0] = 0.0f;
    fill.specular[1] = 0.0f;
    fill.specular[2] = 0.0f;
    lighting_add(fill);

    Light back = light_default();
    back.type = LIGHT_DIRECTIONAL;
    back.position[0] = 0.0f;
    back.position[1] = -1.0f; // -Y = vem de trás (para o jogador no fundo)
    back.position[2] = 0.6f; // +Z = vem de cima
    back.position[3] = 0.0f; // direcional

    // Cor levemente fria, intensidade ~60% da key
    back.diffuse[0] = 0.45f;
    back.diffuse[1] = 0.50f;
    back.diffuse[2] = 0.65f;
    back.specular[0] = 0.20f;
    back.specular[1] = 0.20f;
    back.specular[2] = 0.25f;
    back.ambient[0] = 0.05f;
    back.ambient[1] = 0.05f;
    back.ambient[2] = 0.08f;
    lighting_add(back);
}

void lighting_preset_estudio(void)
{
    s_count = 0;

    // Key (frente-esquerda)
    Light key = light_default();
    key.position[0] = 500;
    key.position[1] = 700;
    key.position[2] = 500;
    key.position[3] = 1;
    key.diffuse[0] = 1.0f;
    key.diffuse[1] = 0.95f;
    key.diffuse[2] = 0.85f;
    key.attenuation[0] = 1.0f;
    key.attenuation[1] = 0.0005f;
    key.attenuation[2] = 0.0f;
    key.type = LIGHT_POINT;
    lighting_add(key);

    // Fill (frente-direita, fraca)
    Light fill = light_default();
    fill.position[0] = -500;
    fill.position[1] = 400;
    fill.position[2] = 500;
    fill.position[3] = 1;
    fill.diffuse[0] = 0.4f;
    fill.diffuse[1] = 0.45f;
    fill.diffuse[2] = 0.55f;
    fill.attenuation[0] = 1.0f;
    fill.attenuation[1] = 0.0005f;
    fill.attenuation[2] = 0.0f;
    fill.type = LIGHT_POINT;
    lighting_add(fill);

    // Rim/Back (atrás, branca forte)
    Light rim = light_default();
    rim.position[0] = 0;
    rim.position[1] = 500;
    rim.position[2] = -700;
    rim.position[3] = 1;
    rim.diffuse[0] = 0.9f;
    rim.diffuse[1] = 0.9f;
    rim.diffuse[2] = 1.0f;
    rim.attenuation[0] = 1.0f;
    rim.attenuation[1] = 0.0005f;
    rim.attenuation[2] = 0.0f;
    rim.type = LIGHT_POINT;
    lighting_add(rim);
}

void lighting_preset_sol(void)
{
    s_count = 0;
    Light sun = light_default();
    sun.type = LIGHT_DIRECTIONAL;
    sun.position[0] = 0.3f;
    sun.position[1] = 1.0f;
    sun.position[2] = 0.2f;
    sun.position[3] = 0;
    sun.diffuse[0] = 1.0f;
    sun.diffuse[1] = 0.98f;
    sun.diffuse[2] = 0.9f;
    sun.ambient[0] = 0.2f;
    sun.ambient[1] = 0.2f;
    sun.ambient[2] = 0.25f;
    lighting_add(sun);
}
void lighting_set_night_mode(bool on)
{
    s_nightMode = on;

    // Ajusta luz ambiente global: noite = quase nada
    if (on)
    {
        s_globalAmbient[0] = 0.02f;
        s_globalAmbient[1] = 0.02f;
        s_globalAmbient[2] = 0.03f;
        glClearColor(0.02f, 0.02f, 0.05f, 1.0f); // fundo escuro
    }
    else
    {
        s_globalAmbient[0] = 0.15f;
        s_globalAmbient[1] = 0.15f;
        s_globalAmbient[2] = 0.15f;
        glClearColor(0.298f, 0.675f, 0.635f, 1.0f); // fundo original
    }
    s_globalAmbient[3] = 1.0f;
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, s_globalAmbient);
}

bool lighting_is_night_mode(void) { return s_nightMode; }

// ------------------------------------------------------------------
// Debug: marcadores das luzes
// ------------------------------------------------------------------
void lighting_debug_draw(void)
{
    GLboolean ilum = glIsEnabled(GL_LIGHTING);
    if (ilum)
        glDisable(GL_LIGHTING);

    glDisable(GL_DEPTH_TEST);
    glLineWidth(2.0f);

    const float escalaD = 800.0f;
    const float raioP = 15.0f;

    for (int i = 0; i < s_count; ++i)
    {
        const Light &L = s_lights[i];
        if (!L.enabled)
            continue;

        glColor3f(L.diffuse[0], L.diffuse[1], L.diffuse[2]);

        if (L.type == LIGHT_DIRECTIONAL)
        {
            // A "posição" da direcional é a direção de onde a luz vem.
            // Desenha um traço terminando numa setinha na origem + marcador
            // num ponto afastado na direção da luz.
            float dx = L.position[0], dy = L.position[1], dz = L.position[2];
            float len = sqrtf(dx * dx + dy * dy + dz * dz);
            if (len < 1e-6f)
                continue;
            dx /= len;
            dy /= len;
            dz /= len;

            float px = dx * escalaD;
            float py = dy * escalaD;
            float pz = dz * escalaD;

            // Traço do marcador até perto da origem
            glBegin(GL_LINES);
            glVertex3f(px, py, pz);
            glVertex3f(px * 0.05f, py * 0.05f, pz * 0.05f);
            glEnd();

            // “Sol” no ponto de origem da direção (marcador)
            glPushMatrix();
            glTranslatef(px, py, pz);
            glutWireSphere(raioP * 2.0f, 8, 8);
            glPopMatrix();

            // Pequeno vetor perpendicular para dar ideia de direção
            glBegin(GL_LINES);
            glVertex3f(px, py, pz);
            glVertex3f(px + dy * 80.0f, py - dx * 80.0f, pz);
            glEnd();
        }
        else if (L.type == LIGHT_POINT)
        {
            // Marcador na posição da luz
            glPushMatrix();
            glTranslatef(L.position[0], L.position[1], L.position[2]);
            glutWireSphere(raioP, 10, 10);
            glPopMatrix();

            // Traço até a origem (referência)
            glBegin(GL_LINES);
            glVertex3f(L.position[0], L.position[1], L.position[2]);
            glVertex3f(0.0f, 0.0f, 0.0f);
            glEnd();
        }

        // Label "L<i>" no ponto correspondente
        char buf[16];
        snprintf(buf, sizeof(buf), "L%d", i);
        float lx = (L.type == LIGHT_DIRECTIONAL)
                       ? L.position[0] / (sqrtf(L.position[0] * L.position[0] + L.position[1] * L.position[1] + L.position[2] * L.position[2]) + 1e-6f) * escalaD
                       : L.position[0];
        float ly = (L.type == LIGHT_DIRECTIONAL)
                       ? L.position[1] / (sqrtf(L.position[0] * L.position[0] + L.position[1] * L.position[1] + L.position[2] * L.position[2]) + 1e-6f) * escalaD
                       : L.position[1];
        float lz = (L.type == LIGHT_DIRECTIONAL)
                       ? L.position[2] / (sqrtf(L.position[0] * L.position[0] + L.position[1] * L.position[1] + L.position[2] * L.position[2]) + 1e-6f) * escalaD
                       : L.position[2];
        glRasterPos3f(lx, ly, lz);
        for (char *c = buf; *c; ++c)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }

    glEnable(GL_DEPTH_TEST);
    if (ilum)
        glEnable(GL_LIGHTING);
}