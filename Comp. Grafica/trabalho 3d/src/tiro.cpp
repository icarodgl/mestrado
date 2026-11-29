#include "tiro.h"
#include <math.h>
#include <stdio.h>
#include "texture.h"
#include "assets.h"


void Tiro::Move(GLfloat delta)
{
    cx += dirX * gVel * delta;
    cy += dirY * gVel * delta;
    cz += dirZ * gVel * delta;

    SetPosColisor(cx, cy, cz);
}

void Tiro::Desenha() {
    if (!malhaBala || malhaBala->vertsPos.empty()) return;
    float M[16];
    GetMatrizMundo(M);
    glPushMatrix();
    glMultMatrixf(M);
    malhaBala->draw(textura);
    glPopMatrix();
    DesenhaDebug();
}


bool Tiro::IsValido()
{
    if (!valido) return false;
    if (cx > larguraMax || cx < -larguraMax) return false;
    if (cy > alturaMax  || cy < -alturaMax)  return false;
    if (cz > 500.0f || cz + altura < 0.0f)   return false;
    return true;
}