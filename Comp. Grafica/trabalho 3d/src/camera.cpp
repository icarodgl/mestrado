#include "camera.h"
#include <GL/glu.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// -------------------------------------------------------------------
// Camera
// -------------------------------------------------------------------
Camera::Camera() { init(); }

void Camera::init()
{
    mode = CAM_FIRST_PERSON;
    distance = 1200.0f;
    angleXZ = -90.0f;
    angleXY = 30.0f;
    target = {0, 0, 0};
    position = {0, 0, 0};
    up = {0, 0, 1};
    baseHeight = 100.0f;
    pitch = 0.0f;
    personagemAngulo = 0.0f;
}

void Camera::setPitch(float graus)
{
    if (graus > 89.0f)
        graus = 89.0f;
    if (graus < -89.0f)
        graus = -89.0f;
    pitch = graus;
}

void Camera::setZoom(float delta)
{
    distance += delta;
    if (distance < 50.0f)
        distance = 50.0f;
    if (distance > 5000.0f)
        distance = 5000.0f;
}

void Camera::orbit(float dxPixels, float dyPixels)
{
    angleXZ -= dxPixels * 0.5f;
    angleXY += dyPixels * 0.5f;

    // PDF: ±60 graus para cima/baixo
    if (angleXY >  60.0f) angleXY =  60.0f;
    if (angleXY < -60.0f) angleXY = -60.0f;

    // 360° em torno do jogador
    while (angleXZ >= 360.0f) angleXZ -= 360.0f;
    while (angleXZ <    0.0f) angleXZ += 360.0f;
}

void Camera::setMode(CameraMode m)
{
    if (m == mode)
        return;
    mode = m;
}

void Camera::cycleMode()
{
    setMode((CameraMode)((mode + 1) % CAM_COUNT));
}

void Camera::setNearFarForMode()
{
    switch (mode)
    {
    case CAM_FIRST_PERSON:
        nearPlane = 0.5;
        farPlane = 5000.0;
        break;
    case CAM_GUN:
    nearPlane = 0.1;   farPlane = 5000.0;
    break;
    case CAM_ARENA_BASE:
        nearPlane = 700.0;
        farPlane = 5000.0;
        break;
    case CAM_THERD_PERSON:
        nearPlane = 100.0;
        farPlane = 5000.0;
        break;
    case CAM_ENEMY_VIEW:
    case CAM_TOP_DOWN:
    case CAM_ORBIT:
    default:
        nearPlane = 1.0;
        farPlane = 10000.0;
        break;
    }
}

Vec3 Camera::computeEye() const
{
    Vec3 e, l, u;
    computePose(e, l, u);
    return e;
}
Vec3 Camera::computeLookAt() const
{
    Vec3 e, l, u;
    computePose(e, l, u);
    return l;
}

// Calcula eye/look/up por modo. Se useExplicitPose==true, retorna
// position/target/up diretamente (controle manual).
void Camera::computePose(Vec3 &eye, Vec3 &look, Vec3 &upv) const
{

    const float axz = angleXZ * (float)M_PI / 180.0f;
    const float axy = angleXY * (float)M_PI / 180.0f;
    const float yawRad = personagemAngulo * (float)M_PI / 180.0f;
    const float dirX = -sinf(yawRad);
    const float dirY = cosf(yawRad);

    switch (mode)
    {
    case CAM_TOP_DOWN:
    {
        float px = target.x;
        float py = target.y;
        eye = {px, py - distance, distance};
        look = {0, 0, 0};
        upv = {0, 1, 0};
        break;
    }
    case CAM_GUN:
    {
        eye = position;
        look = target;
        upv = {0, 0, 1};
        break;
    }
    case CAM_THERD_PERSON:
    {
        float radXZ = angleXZ * M_PI / 180.0f;
        float radXY = angleXY * M_PI / 180.0f;

        float horiz = distance/4 * cosf(radXY);
        float vert  = distance/4 * sinf(radXY);

        eye.x = target.x + horiz * cosf(radXZ);
        eye.y = target.y + horiz * sinf(radXZ);
        eye.z = target.z + vert;

        look = {target.x, target.y, target.z + 40.0f};  // centro do jogador
        upv  = {0, 0, 1};
        break;
    }

    case CAM_FIRST_PERSON:
    {
        float px = target.x + firstPersonEyeY;
        float py = target.y; //+ firstPersonEyeY ;
        float pz = target.z + firstPersonEyeZ;

        eye = {px + dirX * firstPersonAdvance,
               py + dirY * firstPersonAdvance,
               pz};

        float pitchRad = pitch * (float)M_PI / 180.0f;
        float cp = cosf(pitchRad), sp = sinf(pitchRad);
        float lookX = dirX * cp;
        float lookY = dirY * cp;
        float lookZ = sp;

        look = {eye.x + lookX, eye.y + lookY, eye.z + lookZ};

        upv = {0, 0, 1};
        if (fabsf(sp) > 0.999f)
            upv = {-dirX, -dirY, 0.0f};
        break;
    }

    case CAM_ENEMY_VIEW:
        eye = position;
        look = target;
        upv = up;
        break;

    case CAM_ARENA_BASE:
        eye = {target.x, target.y-800, 200};
        look = {target.x, 300.0f, baseHeight};
        upv = {0, 0, 1};
        break;

    case CAM_ORBIT:
    default:
        eye = {target.x,
               target.y,
               target.z + 1000};
        look = {target.x, target.y + 300, target.z};
        upv = {0, 1, 0};
        break;
    }
}

void Camera::reshape(int w, int h)
{
    if (h == 0)
        h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 1.0, 10000.0);
    glMatrixMode(GL_MODELVIEW);
    setNearFarForMode();
}

void Camera::apply()
{
    setNearFarForMode();

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    GLint vp[4];
    glGetIntegerv(GL_VIEWPORT, vp);
    gluPerspective(45.0,
                   (double)vp[2] / (double)vp[3],
                   nearPlane, farPlane);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    Vec3 eye, look, upv;
    computePose(eye, look, upv);

    gluLookAt(eye.x, eye.y, eye.z,
              look.x, look.y, look.z,
              upv.x, upv.y, upv.z);
}

// -------------------------------------------------------------------
// Instância global + wrappers legados
// -------------------------------------------------------------------
static Camera g_camera;

Camera &camera_instance() { return g_camera; }

void camera_init(void) { g_camera.init(); }
void camera_reshape(int w, int h) { g_camera.reshape(w, h); }
void camera_apply(void) { g_camera.apply(); }

void camera_set_mode(CameraMode m) { g_camera.setMode(m); }
void camera_set_direcao(float a) { g_camera.setDirection(a); }
CameraMode camera_get_mode(void) { return g_camera.getMode(); }
void camera_cycle_mode(void) { g_camera.cycleMode(); }
void camera_set_zoom(float d) { g_camera.setZoom(d); }
void camera_orbit(float dx, float dy) { g_camera.orbit(dx, dy); }
void camera_set_target(float x, float y, float z) { g_camera.setTarget(x, y, z); }
void camera_set_base_height(float h) { g_camera.setBaseHeight(h); }
float camera_get_base_height() { return g_camera.getBaseHeight(); }
void camera_set_pitch(float a) { g_camera.setPitch(a); }
void set_near_plane(float np) { g_camera.setNearPlane(np); }

void camera_set_position(float x, float y, float z) { g_camera.setPosition(x, y, z); }


void Camera::apply(int vx, int vy, int vw, int vh)
{
    if (vh == 0) vh = 1;

    setNearFarForMode();

    glViewport(vx, vy, vw, vh);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0,
                   (double)vw / (double)vh,
                   nearPlane, farPlane);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    Vec3 eye, look, upv;
    computePose(eye, look, upv);

    gluLookAt(eye.x, eye.y, eye.z,
              look.x, look.y, look.z,
              upv.x, upv.y, upv.z);
}

static Camera g_cameraOponente;

Camera &camera_oponente_instance() { return g_cameraOponente; }

void camera_oponente_init(void)
{
    g_cameraOponente.init();
    g_cameraOponente.setMode(CAM_ENEMY_VIEW);
}

void camera_oponente_set_viewport(int x, int y, int w, int h)
{
    g_cameraOponente.apply(x, y, w, h);
}