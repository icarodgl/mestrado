#ifndef COLIDIVEL_CILINDRO_H
#define COLIDIVEL_CILINDRO_H

#include <math.h>
#include <GL/glut.h>
#include <stdio.h>

struct EixoCilindro
{
    float ax, ay, az; // base no mundo
    float bx, by, bz; // topo no mundo
    float r;          // raio no mundo
};
class ColidivelCilindro
{
protected:
    float cx, cy, cz;
    float raio;
    float altura;
    float anguloX = 0.0, anguloY = 0.0, anguloZ = 0.0;
    float escalaColisor = 1.0f;
    float offsetLocalX = 0.0f;
    float offsetLocalY = 0.0f;
    float offsetLocalZ = 0.0f;
    float baseLocalX = 0, baseLocalY = 0, baseLocalZ = 0;
    float dirLocalX = 0.0f, dirLocalY = 0.0f, dirLocalZ = 1.0f;

public:
    void setRaioColisor(float r) { raio = r; }
    void setAlturaColisor(float a) { altura = a; }
    ColidivelCilindro(float x = 0, float y = 0, float z = 0, float r = 10, float h = 20)
        : cx(x), cy(y), cz(z), raio(r), altura(h) {}

    void SetEscalaColisor(float s) { escalaColisor = s; }
    void SetBaseLocal(float x, float y, float z)
    {
        baseLocalX = x;
        baseLocalY = y;
        baseLocalZ = z;
    }
    void SetOffsetLocal(float dx, float dy, float dz)
    {
        offsetLocalX = dx;
        offsetLocalY = dy;
        offsetLocalZ = dz;
    }
    virtual void GetMatrizMundo(float M[16]) const
    {
        glPushMatrix();
        glLoadIdentity();
        glTranslatef(cx, cy, cz);
        glRotatef(anguloX, 1, 0, 0);
        glRotatef(anguloY, 0, 1, 0);
        glRotatef(anguloZ, 0, 0, 1);
        glScalef(escalaColisor, escalaColisor, escalaColisor);
        glTranslatef(offsetLocalX, offsetLocalY, offsetLocalZ);
        glGetFloatv(GL_MODELVIEW_MATRIX, M);
        glPopMatrix();
    }
    static void AplicaM(const float M[16], float x, float y, float z,
                        float &ox, float &oy, float &oz)
    {
        ox = M[0] * x + M[4] * y + M[8] * z + M[12];
        oy = M[1] * x + M[5] * y + M[9] * z + M[13];
        oz = M[2] * x + M[6] * y + M[10] * z + M[14];
    }
    void SetEixoLocal(float x, float y, float z)
    {
        float len = sqrtf(x * x + y * y + z * z);
        if (len < 1e-6f)
        {
            dirLocalX = 0;
            dirLocalY = 0;
            dirLocalZ = 1;
            return;
        }
        dirLocalX = x / len;
        dirLocalY = y / len;
        dirLocalZ = z / len;
    }
    virtual EixoCilindro GetEixoNoMundo() const
    {
        float M[16];
        GetMatrizMundo(M);
        EixoCilindro e;
        AplicaM(M, baseLocalX, baseLocalY, baseLocalZ, e.ax, e.ay, e.az);
        AplicaM(M,
                baseLocalX + dirLocalX * altura,
                baseLocalY + dirLocalY * altura,
                baseLocalZ + dirLocalZ * altura,
                e.bx, e.by, e.bz);
        e.r = raio * escalaColisor;
        return e;
    }

    // Funções para atualizar a posição do colisor
    void SetPosColisor(float x, float y, float z)
    {
        cx = x;
        cy = y;
        cz = z;
    }
    void SetRaio(float r) { raio = r; }
    void SetAltura(float h) { altura = h; }
    void SetRotateColisorX(float angGraus) { anguloX = angGraus; }
    void SetRotateColisorY(float angGraus) { anguloY = angGraus; }
    void SetRotateColisorZ(float angGraus) { anguloZ = angGraus; }
    // --- MODO DEBUG ---
    bool debugMode = false;
    void setDebug(bool d = false) { debugMode = d; }
    void ToggleDebug() { debugMode = !debugMode; }

    void DesenhaDebug() const
    {
        if (!debugMode)
            return;

        float M[16];
        GetMatrizMundo(M);

        glPushMatrix();
        glMultMatrixf(M);
        glTranslatef(baseLocalX, baseLocalY, baseLocalZ); // mesma base
        // alinha +Z do gluCylinder com o eixo local declarado
        // (se dirLocal == +Z, o rotate é identidade)
        if (!(dirLocalX == 0 && dirLocalY == 0 && dirLocalZ == 1))
        {
            float ang = acosf(fmaxf(-1.0f, fminf(1.0f, dirLocalZ))) * 180.0f / M_PI;
            float axX = -dirLocalY, axY = dirLocalX, axZ = 0.0f;
            float axLen = sqrtf(axX * axX + axY * axY + axZ * axZ);
            if (axLen > 1e-6f)
            {
                glRotatef(ang, axX / axLen, axY / axLen, axZ / axLen);
            }
            else if (dirLocalZ < 0)
            {
                glRotatef(180.0f, 1.0f, 0.0f, 0.0f); // +Z -> -Z
            }
        }

        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0, 1, 0, 0.5f);
        GLUquadric *q = gluNewQuadric();
        gluQuadricDrawStyle(q, GLU_LINE);
        // glTranslated(0,0,-altura/4);
        // gluCylinder(q, raio, raio, altura*1.5, 16, 4);
        gluCylinder(q, raio, raio, altura, 16, 4);

        gluDeleteQuadric(q);
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
        glPopMatrix();

        // eixo do teste em vermelho
        EixoCilindro e = GetEixoNoMundo();
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glLineWidth(3.0f);
        glColor3f(1, 0, 0);
        glBegin(GL_LINES);
        glVertex3f(e.ax, e.ay, e.az);
        glVertex3f(e.bx, e.by, e.bz);
        glEnd();
        glEnable(GL_LIGHTING);
    }

    static bool ColideCilindro3D(const ColidivelCilindro &a,
                                 const ColidivelCilindro &b)
    {
        EixoCilindro ea = a.GetEixoNoMundo();
        EixoCilindro eb = b.GetEixoNoMundo();
        float d = DistanciaSegmentos(
            ea.ax, ea.ay, ea.az, ea.bx, ea.by, ea.bz,
            eb.ax, eb.ay, eb.az, eb.bx, eb.by, eb.bz);
        return d <= (ea.r + eb.r);
    }
    // distância mínima entre os segmentos P1Q1 e P2Q2
    // algoritmo clássico de Ericson, Real-Time Collision Detection
    static float DistanciaSegmentos(
        float p1x, float p1y, float p1z, float q1x, float q1y, float q1z,
        float p2x, float p2y, float p2z, float q2x, float q2y, float q2z)
    {
        // d1 = q1-p1, d2 = q2-p2, r = p1-p2
        float d1x = q1x - p1x, d1y = q1y - p1y, d1z = q1z - p1z;
        float d2x = q2x - p2x, d2y = q2y - p2y, d2z = q2z - p2z;
        float rx = p1x - p2x, ry = p1y - p2y, rz = p1z - p2z;

        float a = d1x * d1x + d1y * d1y + d1z * d1z; // |d1|^2
        float e = d2x * d2x + d2y * d2y + d2z * d2z; // |d2|^2
        float f = d2x * rx + d2y * ry + d2z * rz;

        float s, t;
        const float EPS = 1e-6f;

        if (a <= EPS && e <= EPS)
        {
            // ambos degenerados a ponto
            return sqrtf(rx * rx + ry * ry + rz * rz);
        }
        if (a <= EPS)
        {
            s = 0.0f;
            t = f / e;
            t = t < 0 ? 0 : (t > 1 ? 1 : t);
        }
        else
        {
            float c = d1x * rx + d1y * ry + d1z * rz;
            if (e <= EPS)
            {
                t = 0.0f;
                s = -c / a;
                s = s < 0 ? 0 : (s > 1 ? 1 : s);
            }
            else
            {
                float b = d1x * d2x + d1y * d2y + d1z * d2z;
                float denom = a * e - b * b;
                if (denom != 0.0f)
                    s = (b * f - c * e) / denom;
                else
                    s = 0.0f;
                s = s < 0 ? 0 : (s > 1 ? 1 : s);
                t = (b * s + f) / e;
                if (t < 0)
                {
                    t = 0;
                    s = -c / a;
                    s = s < 0 ? 0 : (s > 1 ? 1 : s);
                }
                else if (t > 1)
                {
                    t = 1;
                    s = (b - c) / a;
                    s = s < 0 ? 0 : (s > 1 ? 1 : s);
                }
            }
        }

        float c1x = p1x + d1x * s, c1y = p1y + d1y * s, c1z = p1z + d1z * s;
        float c2x = p2x + d2x * t, c2y = p2y + d2y * t, c2z = p2z + d2z * t;
        float dx = c1x - c2x, dy = c1y - c2y, dz = c1z - c2z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

#endif