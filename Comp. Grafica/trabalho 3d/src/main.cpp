#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <vector>
#include <math.h>
#include <stdio.h>
#include "ui.h"
#include "barril.h"
#include "tiro.h"
#include "utils.h"
#include "personagem.h"
#include "configuracao.h"
#include "camera.h"
#include "lighting.h"
#include "arena.h"
#include "animation.h"
#include "minimapa.h"

Configuracao config;
int keyStatus[256];

GLint Width = 500;
GLint Height = 700;
const int ALTURA_VISAO_OPONENTE = 200;

// Mouse
static GLdouble s_modelview[16];
static GLdouble s_projection[16];
static GLint s_viewport[4];

int gMousePixelX = 0, gMousePixelY = 0;
GLfloat gMouseWorldX = 0.0f, gMouseWorldY = 0.0f;
bool mousePressionado = false;
int mouseBtnDown = 0;
int lastMouseX = 0, lastMouseY = 0;

static GLdouble previousTime = glutGet(GLUT_ELAPSED_TIME);

bool debugState = false;
bool pause = false;
bool resetPendente = false;

Minimapa minimapa;
Personagem personagem;
MyGameUI gameUI;
Arena arena;
static const int qtTiro = 20;
static const int qtBarril = 12;
GLfloat velocidadeInimigo = 1;
GLfloat tempoCriarBarril = 0.0;
GLfloat tiroPorSegundo = 200.0;
GLfloat VelocidadeTiro = 200.0;
int ladoBarril = 200;
GLfloat tempoTiro = 0.0;
Tiro *tiros[qtTiro] = {};
Tiro *tirosInimigo[qtTiro] = {};
Barril *barris[qtBarril] = {};
int InimigoCamera = -1;

// ------------------------------------------------------------------
// Tempo
// ------------------------------------------------------------------
static GLdouble deltaTime()
{
    GLdouble now = glutGet(GLUT_ELAPSED_TIME);
    GLdouble dt = now - previousTime;
    previousTime = now;
    return dt;
}
// ------------------------------------------------------------------
// Mirando com mouse
static void capturaMatrizesCamera()
{
    glGetDoublev(GL_MODELVIEW_MATRIX, s_modelview);
    glGetDoublev(GL_PROJECTION_MATRIX, s_projection);
    glGetIntegerv(GL_VIEWPORT, s_viewport);
}
// Converte um pixel (x,y) num raio 3D no mundo.
// Retorna origem (no plano near) e direção normalizada.
static bool pixelParaRaio(int mx, int my,
                          float &ox, float &oy, float &oz,
                          float &dx, float &dy, float &dz)
{
    // GLUT tem Y invertido em relação ao OpenGL
    GLdouble nearX, nearY, nearZ, farX, farY, farZ;
    if (!gluUnProject(mx, s_viewport[3] - my, 0.0,
                      s_modelview, s_projection, s_viewport,
                      &nearX, &nearY, &nearZ))
        return false;
    if (!gluUnProject(mx, s_viewport[3] - my, 1.0,
                      s_modelview, s_projection, s_viewport,
                      &farX, &farY, &farZ))
        return false;

    ox = (float)nearX;
    oy = (float)nearY;
    oz = (float)nearZ;
    dx = (float)(farX - nearX);
    dy = (float)(farY - nearY);
    dz = (float)(farZ - nearZ);
    float len = sqrtf(dx * dx + dy * dy + dz * dz);
    if (len < 1e-6f)
        return false;
    dx /= len;
    dy /= len;
    dz /= len;
    return true;
}
// ------------------------------------------------------------------
// Reset
// ------------------------------------------------------------------
static void resetGame()
{
    gameUI.Reset(config);
    for (int i = 0; i < qtTiro; ++i)
    {
        delete tiros[i];
        tiros[i] = nullptr;
        delete tirosInimigo[i];
        tirosInimigo[i] = nullptr;
    }
    for (int i = 0; i < qtBarril; ++i)
    {
        delete barris[i];
        barris[i] = nullptr;
    }
}

// ------------------------------------------------------------------
// Tiros
// ------------------------------------------------------------------
static void criaTiros(Tiro *t, Tiro *arr[])
{
    if (!t)
        return;
    t->Configurar(config);
    for (int i = 0; i < qtTiro; ++i)
        if (arr[i] == nullptr)
        {
            arr[i] = t;
            return;
        }
    delete t;
}

static void controlaTiros(GLfloat dt)
{
    if (pause)
        return;

    for (int i = 0; i < qtTiro; ++i)
    {
        if (tirosInimigo[i])
        {
            tirosInimigo[i]->Move(dt);

            tirosInimigo[i]->setDebug(debugState);
            if (!tirosInimigo[i]->IsValido())
            {
                delete tirosInimigo[i];
                tirosInimigo[i] = nullptr;
            }
            else if (tirosInimigo[i]->ColideCilindro3D(*tirosInimigo[i], personagem))
            {
                gameUI.Atingido();
                tirosInimigo[i]->Atingido();
                delete tirosInimigo[i];
                tirosInimigo[i] = nullptr;
            }
        }
        if (tiros[i])
        {
            tiros[i]->Move(dt);
            tiros[i]->setDebug(debugState);

            for (int b = qtBarril - 1; b >= 0; --b)
            {
                if (barris[b] && barris[b]->TestaColisao(*tiros[i]))
                {
                    tiros[i]->Atingido();
                    gameUI.Ponto();
                    if (!barris[b]->Valido())
                        gameUI.BarrilDestruido();
                }
            }
            if (tiros[i] && !tiros[i]->IsValido())
            {
                delete tiros[i];
                tiros[i] = nullptr;
            }
        }
    }
}

static void desenhaTiros()
{
    for (int i = 0; i < qtTiro; ++i)
    {
        if (tiros[i])
            tiros[i]->Desenha();
        if (tirosInimigo[i])
            tirosInimigo[i]->Desenha();
    }
}

// ------------------------------------------------------------------
// Barris
// ------------------------------------------------------------------
static int barrilAlvoIdx()
{
    for (int i = 0; i < qtBarril; ++i)
        if (barris[i] != nullptr)
            return i;
    return -1;
}
static void controlaBarris(GLfloat dt)
{
    if (pause)
        return;
    GLfloat now = glutGet(GLUT_ELAPSED_TIME);
    GLfloat px, py, pz;
    personagem.getPos(px, py, pz);

    if (now > tempoCriarBarril)
    {
        tempoCriarBarril = now + FloatAleatorio(1000.0, 5000.0);

        for (int i = 0; i < qtBarril; ++i)
        {
            if (barris[i] == nullptr)
            {
                GLfloat y = config.arena.altura / 2.0f;
                float v = IntAleatorio(1,4);
                float x = ladoBarril/v;
                Barril *b = new Barril(x, y, IntAleatorio(0, 1));
                b->Configurar(config);
                barris[i] = b;
                ladoBarril = -ladoBarril;
                break;
            }
        }
    }
    for (int i = 0; i < qtBarril; ++i)
    {
        if (!barris[i])
            continue;

        barris[i]->setDebug(debugState);
        barris[i]->AtualizaInimigo(dt, px, py, pz + 40.0f);
        criaTiros(barris[i]->Atirar(now, VelocidadeTiro), tirosInimigo);
        barris[i]->Move(dt);

        if (barris[i]->ColideCilindro3D(*barris[i], personagem))
        {
            gameUI.Atingido();
            delete barris[i];
            barris[i] = nullptr;
            continue;
        }
        if (barris[i] && !barris[i]->Valido())
        {
            delete barris[i];
            barris[i] = nullptr;
        }
    }
}

static void desenhaBarris()
{
    for (int i = 0; i < qtBarril; ++i)
        if (barris[i])
            barris[i]->Desenha();
}

// ------------------------------------------------------------------
// HUD 2D (por cima da cena 3D)
// ------------------------------------------------------------------
static void desenhaUI2D(int vpW, int vpH)
{
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, vpW, vpH, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    gameUI.SetViewport(vpW, vpH);
    gameUI.Desenha();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}
static void desenhaCena3D()
{
    personagem.Desenha();
    arena.Desenha();
    desenhaTiros();
    desenhaBarris();
}
static void desenhaMinimapa(int vpW, int vpH)
{
    minimapa.Begin(vpW, vpH);
    minimapa.Desenhar(personagem, barris, qtBarril);
    minimapa.End(vpW, vpH);
}
// ------------------------------------------------------------------
// Cena
// ------------------------------------------------------------------
void renderScene(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glViewport(0, 0, Width, Height - ALTURA_VISAO_OPONENTE);
    camera_apply(); // câmera principal

    capturaMatrizesCamera();
    lighting_apply(); // 2) luzes (na MODELVIEW da câmera)
    lighting_debug(debugState);
    personagem.Desenha();
    arena.Desenha();
    desenhaTiros();
    desenhaBarris();

    // HUD por cima (troca de projeção e volta)
    desenhaUI2D(Width, Height - ALTURA_VISAO_OPONENTE);
    desenhaMinimapa(Width, Height - ALTURA_VISAO_OPONENTE);

        // ---------- VISÃO DO OPONENTE (topo, 500x200) ----------
    glViewport(0, Height - ALTURA_VISAO_OPONENTE,
               Width, ALTURA_VISAO_OPONENTE);
    glClear(GL_DEPTH_BUFFER_BIT);

    camera_oponente_set_viewport(0, Height - ALTURA_VISAO_OPONENTE,
                                 Width, ALTURA_VISAO_OPONENTE);
    lighting_apply();              // de novo, na MODELVIEW do oponente
    desenhaCena3D();               // cena vista pelos olhos do oponente

    // ---------- Restaura ----------
    glViewport(0, 0, Width, Height);

    glutSwapBuffers();
}

// ------------------------------------------------------------------
// Callbacks
// ------------------------------------------------------------------
void keyPress(unsigned char key, int, int)
{
    switch (key)
    {
    case 'r':
    case 'R':
        keyStatus['r'] = 1;
        resetPendente = true;
        break;
    case 'a':
    case 'A':
        keyStatus['a'] = 1;
        break;
    case 'd':
    case 'D':
        keyStatus['d'] = 1;
        break;
    case 'w':
    case 'W':
        keyStatus['w'] = 1;
        break;
    case 's':
    case 'S':
        keyStatus['s'] = 1;
        break;
    case 'q':
    case 'Q':
        keyStatus['q'] = 1;
        break;
    case 'e':
    case 'E':
        keyStatus['e'] = 1;
        break;
    case ' ':
        keyStatus[' '] = 1;
        break;

    case 'c':
    case 'C':
        camera_cycle_mode();
        break;
    case '+':
    case '=':
        camera_set_zoom(-50.0f);
        break;
    case '-':
    case '_':
        camera_set_zoom(50.0f);
        break;

    case '[':
        camera_set_base_height(camera_get_base_height() - 10.0f);
        break;
    case ']':

        camera_set_base_height(camera_get_base_height() + 10.0f);
        break;

    case '\t': // Tab (ASCII 9)
        camera_cycle_mode();
        camera_reshape(glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
        break;

    // ---- CÂMERAS (PDF: 1, 2, 3) ----
    case '1':
        camera_set_mode(CAM_FIRST_PERSON);
        break;
    case '2':
        camera_set_mode(CAM_GUN);
        break;
    case '3':
        camera_set_mode(CAM_THERD_PERSON);
        break;

    case '5':
        lighting_preset_jogo();
        break;
    case '6':
        lighting_preset_estudio();
        break;
    case '7':
        lighting_preset_sol();
        break;
    case 'n':
    case 'N':
        lighting_set_night_mode(!lighting_is_night_mode());
        break;
    case 'v':
    case 'V':
        debugState = !debugState;
        personagem.setDebug(debugState);
        break;
    case 'p':
    case 'P':
        pause = !pause;
        break;
    case 'f':
    case 'F':
        personagem.AlternarLanterna();
        break;

    case 27:
        exit(0);
    }
    glutPostRedisplay();
}

void keyup(unsigned char key, int, int)
{
    keyStatus[(int)key] = 0;
    glutPostRedisplay();
}

void mouseClick(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
            mousePressionado = true;
        if (state == GLUT_UP)
            mousePressionado = false;
    }
    if (button == GLUT_RIGHT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            mouseBtnDown = 1;
            lastMouseX = x;
            lastMouseY = y;
        }
        if (state == GLUT_UP)
            mouseBtnDown = 0;
    }
}

// ------------------------------------------------------------------
// Init
// ------------------------------------------------------------------
void init(void)
{
    glutSetCursor(GLUT_CURSOR_NONE); // Esconde o cursor

    for (int i = 0; i < 256; ++i)
        keyStatus[i] = 0;

    glClearColor(0.298f, 0.675f, 0.635f, 1.0f);
    // ---- Estado de textura ----
    glEnable(GL_TEXTURE_2D); // habilitar
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    // glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST); // corrige distorção em 3D
                                                       // ---- Estado de textura ----
    glDisable(GL_CULL_FACE);
    camera_init();
    camera_oponente_init();
    lighting_init();
    lighting_preset_jogo();

    lastMouseX = Width / 2;
    lastMouseY = Height / 2;
    // Projeção inicial (reshape também fará isso no primeiro frame)
    camera_reshape(Width, Height);
}
void mouseAtivo(int x, int y)
{
    int dx = x - lastMouseX;
    int dy = y - lastMouseY;
    lastMouseX = x;
    lastMouseY = y;

    if (dx == 0 && dy == 0)
        return;

    if (mouseBtnDown)
    {
        // Botão DIREITO: orbita a câmera 3
        camera_orbit((float)dx, (float)dy);
    }
    CameraMode m = camera_get_mode();
    bool permitePitch = (m == CAM_FIRST_PERSON || m == CAM_GUN || m == CAM_THERD_PERSON);
    personagem.GirarArmaComMouse(dx, dy, permitePitch);

    glutPostRedisplay();
}
void mousePassivo(int x, int y)
{
    int centerX = Width / 2;
    int centerY = (Height - ALTURA_VISAO_OPONENTE)  / 2;
    float dx = (float)(x - centerX);
    float dy = (float)(y - centerY);

    if (dx != 0.0f || dy != 0.0f)
    {
        CameraMode m = camera_get_mode();
        bool permitePitch = (m == CAM_FIRST_PERSON || m == CAM_GUN || m == CAM_THERD_PERSON);
        personagem.GirarArmaComMouse(dx, dy, permitePitch);
    }

    if (x != centerX || y != centerY)
    {
        glutWarpPointer(centerX, centerY);
    }
    glutPostRedisplay();
}

void cameraOponente(){
int idx = barrilAlvoIdx();
float px, py, pz;
personagem.getPos(px, py, pz);
if (idx >= 0 && barris[idx])
{
    float bx, by, bz;
    barris[idx]->GetPosition(bx, by, bz);
    if (barris[idx]->TemInimigoVivo())
        camera_oponente_instance().setPosition(bx-75, by-15, bz + 140.0f);
    else
        camera_oponente_instance().setPosition(bx-75, by, bz + 70.0f);

    if (by < py){
        py = -1000;
    }
    camera_oponente_instance().setTarget(px, py, pz + 40.0f);
    camera_oponente_instance().setUp({0.0f, 0.0f, 1.0f});
}
else
{
    camera_oponente_instance().setPosition(0, 300, 300);
    camera_oponente_instance().setTarget(px, py, pz + 40.0f);
}
}

void idle(void)
{
    if (resetPendente)
    {
        resetPendente = false;
        resetGame();
    }
    GLfloat dt = deltaTime() / 1000.0f;
    int dx = 0, dy = 0;
    if (keyStatus['a'])
        personagem.Girar(dt);
    if (keyStatus['d'])
        personagem.Girar(-dt);
    if (keyStatus['w'])
    {
        personagem.Mover(dt);
        dy += 1;
    }
    if (keyStatus['s'])
    {
        personagem.Mover(-dt);
        dy -= 1;
    }
    if (keyStatus['q'])
    {
        personagem.MoverLado(-dt);
        dx += 1;
    }
    if (keyStatus['e'])
    {
        personagem.MoverLado(dt);
        dx -= 1;
    }

    if (keyStatus[' '] || mousePressionado)
    {
        GLdouble now = glutGet(GLUT_ELAPSED_TIME);
        if (now > tempoTiro + tiroPorSegundo)
        {
            tempoTiro = now;
            criaTiros(personagem.Atirar(VelocidadeTiro), tiros);
        }
    }

    controlaTiros(dt);
    controlaBarris(dt);
    personagem.SetDirecaoMovimento(dx, dy);
    personagem.AtualizaAnimacaoAnim(dt);
    InimigoCamera = barrilAlvoIdx();
    GLfloat px, py, pz;
    cameraOponente();
    switch (camera_get_mode())
    {
    // case CAM_ENEMY_VIEW:
    //     if (InimigoCamera >= 0 && barris[InimigoCamera])
    //     {
    //         float bx, by, bz;
    //         barris[InimigoCamera]->GetPosition(bx, by, bz);
    //         camera_instance().setPosition(bx - 60, by - 10, bz + 150);
    //         float pxp, pyp, pz;
    //         personagem.getPos(pxp, pyp, pz);
    //         camera_instance().setTarget(pxp, pyp, 100);
    //     }
    //     else
    //     {

    //         // fallback: olha pro personagem com a câmera de cima
    //         personagem.getPos(px, py, pz);
    //         camera_instance().setPosition(px, py - 300.0f, 250.0f);
    //         camera_instance().setTarget(px, py, pz);
    //     }
    //     break;

    case CAM_FIRST_PERSON:
    case CAM_THERD_PERSON:
        personagem.getPos(px, py, pz);
        camera_set_target(px, py, 5.0f);
        camera_set_direcao(personagem.getAngulo());
        break;
    case CAM_GUN:
    {
        float cx, cy, cz, dx, dy, dz;
        if (personagem.GetPoseCano(cx, cy, cz, dx, dy, dz))
        {
            // offset opcional: puxa a câmera um pouco pra trás do cano
            // (para o viewmodel não cobrir a tela inteira)
            const float back = 4.0f;
            const float right = 0.0f;
            const float up = 0.0f;

            // "right" = perpendicular horizontal a (dx,dy)
            float rx = dy, ry = -dx; // perpendicular no plano XY (Z-up)
            // normaliza right
            float rl = sqrtf(rx * rx + ry * ry);
            if (rl > 1e-6f)
            {
                rx /= rl;
                ry /= rl;
            }

            float ex = cx - dx * back + rx * right;
            float ey = cy - dy * back + ry * right;
            float ez = cz - dz * back + up;

            camera_instance().setPosition(ex, ey, ez);
            camera_instance().setTarget(cx, cy, cz); // mira exatamente na boca do cano
            // ou: setTarget(ex + dx, ey + dy, ez + dz) para olhar na direção do tiro
        }
        else
        {
            // fallback: 1ª pessoa
            personagem.getPos(px, py, pz);
            camera_set_target(px, py, pz + 60.0f);
            camera_set_direcao(personagem.getAngulo());
        }
        break;
    }
    default:
        personagem.getPos(px, py, pz);
        camera_set_target(px, py, pz + 5.0f);
        // camera_set_direcao(personagem.getAngulo());
        break;
    }

    glutPostRedisplay();
}

// ------------------------------------------------------------------
// Configuração via XML
// ------------------------------------------------------------------
void ConfigurarUsandoXML()
{
    if (!CarregaConfiguracao("configuracoes.xml", config))
        fprintf(stderr, "Usando valores padrão.\n");

    personagem.Configurar(config);
    gameUI.Configurar(config);

    if (config.tiro.tiroPorSegundo)
        tiroPorSegundo = 1000.0 / config.tiro.tiroPorSegundo;
    if (config.tiro.velocidade)
        VelocidadeTiro = config.tiro.velocidade;
    if (config.barril.velocidade)
        velocidadeInimigo = config.barril.velocidade;

    if (config.arena.largura)
        ladoBarril = config.arena.largura / 3;

    arena.Configurar(config);
    minimapa.Configurar(config);
}
// ------------------------------------------------------------------
int main(int argc, char *argv[])
{
    ConfigurarUsandoXML();

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(Width, Height);
    glutInitWindowPosition(200, 50);
    glutCreateWindow("Jogo 3D");

    Assets::Get().Init();

    glutDisplayFunc(renderScene);
    glutReshapeFunc(camera_reshape);
    glutKeyboardFunc(keyPress);
    glutKeyboardUpFunc(keyup);
    glutIdleFunc(idle);
    glutPassiveMotionFunc(mousePassivo);
    glutMotionFunc(mouseAtivo);
    glutMouseFunc(mouseClick);

    init();
    glutMainLoop();
    return 0;
}