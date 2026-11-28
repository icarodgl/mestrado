#include "tiro.h"
#include <math.h>
#include <stdio.h>
#include "texture.h"


// Inicialização das variáveis estáticas
mesh Tiro::malhaBala;
bool Tiro::malhaCarregada = false;
float Tiro::escalaMalha = 1.0f;
float Tiro::minYMalha = 0.0f;

void Tiro::CarregarTexturas()
{
    if (!textura)
    {
        textura = loadBMP("src/assets/bala.bmp");
        if (textura == 0)
            fprintf(stderr, "FALHA ao carregar textura do Tiro\n");
        else
            printf("Textura tiro OK texId=%u\n", textura);
    }

}
void Tiro::garanteMalha() {
    if (malhaCarregada) return;

    // ATENÇÃO: Ajuste o caminho se necessário
    if (!malhaBala.loadMesh("src/assets/bala.obj")) {
        fprintf(stderr, "Falha ao carregar bala.obj\n");
    }

    if (!malhaBala.vertsPos.empty()) {
        // Calcula bounding box
        float mn[3] = { 1e30f, 1e30f, 1e30f};
        float mx[3] = {-1e30f,-1e30f,-1e30f};
        for (auto& v : malhaBala.vertsPos) {
            mn[0]=fminf(mn[0],v.x); mn[1]=fminf(mn[1],v.y); mn[2]=fminf(mn[2],v.z);
            mx[0]=fmaxf(mx[0],v.x); mx[1]=fmaxf(mx[1],v.y); mx[2]=fmaxf(mx[2],v.z);
        }
        minYMalha = mn[1];

        // Escala para a bala ficar com ~15 unidades de comprimento
        // Ajuste esse valor para deixar a bala maior ou menor
        float altura = mx[1] - mn[1];
        float maior = fmaxf(altura, fmaxf(mx[0]-mn[0], mx[2]-mn[2]));
        escalaMalha = (maior > 1e-4f) ? (15.0f / maior) : 1.0f;
    }
    malhaBala.inverterTextura();
    malhaCarregada = true;
}



void Tiro::Move(GLfloat delta)
{
    cx += dirX * gVel * delta;
    cy += dirY * gVel * delta;
    cz += dirZ * gVel * delta;

    SetPosColisor(cx, cy, cz);
}

void Tiro::Desenha() {
    if (malhaBala.vertsPos.empty()) return;
    float M[16];
    GetMatrizMundo(M);
    glPushMatrix();
    glMultMatrixf(M);
    malhaBala.draw(textura);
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