#ifndef PERSONAGEM_H
#define PERSONAGEM_H
#include <GL/gl.h>
#include <GL/glu.h>
#include "tiro.h"
#include "configuracao.h"
#include "animation.h"
#include "colidivel_cilindro.h"

class Personagem : public ColidivelCilindro
{
    enum DirecaoMovimento
    {
        DIR_NENHUMA,
        DIR_FRENTE,
        DIR_TRAS,
        DIR_ESQ,
        DIR_DIR
    };
    int vida;
    GLfloat gX = 0;
    GLfloat gZ = 0;
    GLfloat gY = -180;
    GLfloat ultimoX = 0.0f;
    GLfloat ultimoY = 0.0f;
    GLfloat fasePasso = 0.0f;
    GLfloat theta = 0;
    GLfloat velocidade = 5.0;
    GLfloat raioCabeca = 30.0;
    // arena
    int larguraArena = 200;
    int alturaArena = 150;
    int CorrecaoArenaY = 200;
    
    Animation *animAndandoFrente = nullptr;
    Animation *animAndandoTras   = nullptr;
    Animation *animAndandoEsq    = nullptr;
    Animation *animAndandoDir    = nullptr;
    Animation *animParado        = nullptr;

    // sensibilidade da mira
    GLfloat sensibilidadeMouseYaw = 0.15f; // graus por pixel
    GLfloat sensibilidadeMousePitch = 0.10f;
    // limites do pitch
    GLfloat thetaArma = 0;
    GLfloat thetaArmaPitch = 0.0f; // pitch da arma (graus, -90..+90)
    GLfloat pitchMin = -60.0f;
    GLfloat pitchMax = 60.0f;
    static const int PONTO_MAO = 1234;
    static const int PONTO_APONTA = 5678;

    DirecaoMovimento direcaoAtual = DIR_NENHUMA;
    bool animCarregada = false;
    bool emMovimento = false;
    float tempoSemMover = 0.0f;

    bool lanternaAcesa = false;

private:
    void DesenhaPersonagem(GLfloat x, GLfloat y);
    GLfloat CalculaBalancoPasso(GLfloat amplitude) const;
    void AtualizaAnimacao(GLfloat dt);
    void DesenhaArma();
    static void normalize(float a[3])
    {
        float n = sqrtf(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
        if (n < 1e-8f)
            return;
        a[0] /= n;
        a[1] /= n;
        a[2] /= n;
    }
    static void cross3(const float a[3], const float b[3], float out[3])
    {
        out[0] = a[1] * b[2] - a[2] * b[1];
        out[1] = a[2] * b[0] - a[0] * b[2];
        out[2] = a[0] * b[1] - a[1] * b[0];
    }
    static void ChangeCoordSys(
        GLdouble ax, GLdouble ay, GLdouble az,
        GLdouble bx, GLdouble by, GLdouble bz,
        GLdouble upx, GLdouble upy, GLdouble upz);

public:
    Personagem() : ColidivelCilindro(0, -180, 0, 20, 80)
    {
        SetOffsetLocal(0.0f, 0.0f, 0.0f);
        SetEixoLocal(0, 0, 1);
        SetBaseLocal(0, 0, 0);
    };
    void GaranteAnimacao();                   // carrega lazily (primeira vez)
    void AtualizaAnimacaoAnim(float dt);      // avança e troca estado
    void SetDirecaoMovimento(int dx, int dy); // dx/dy em {-1, 0, 1}
    void Configurar(Configuracao conf)
    {
        raioCabeca = conf.jogador.raioCabeca;
        velocidade = conf.jogador.velocidade;
        vida = conf.jogador.vida;
        alturaArena = conf.arena.altura;
        larguraArena = conf.arena.largura;
        GaranteAnimacao();
    }

    void Desenha();
    void GirarArma(int x, int y);
    void Mover(GLfloat dir);
    void MoverLado(GLfloat dir);
    void Girar(GLfloat dir)
    {
        theta += dir * velocidade;
        SetRotateColisorZ(theta);
    }
    void getPos(GLfloat &x, GLfloat &y, GLfloat &z) const
    {
        x = gX;
        y = gY;
        z = gZ;
    }
    GLfloat getAngulo() const { return theta; }
    void getDirecao(GLfloat &dx, GLfloat &dy) const
    {
        GLfloat rad = theta * M_PI / 180.0f;
        dx = -sinf(rad);
        dy = cosf(rad);
    }
    Tiro *Atirar(GLfloat velocidade);
    float getPitchArma() const { return thetaArmaPitch; }
    float getYawArma() const { return thetaArma; }
    void ResetarMiraArma()
    {
        thetaArma = 0.0f;
        thetaArmaPitch = 0.0f;
    }

    void GirarArmaComMouse(float dxPixels, float dyPixels, bool permitePitch = true)
    {
        thetaArma += dxPixels * -sensibilidadeMouseYaw;

        if (permitePitch)
        {
            thetaArmaPitch -= dyPixels * -sensibilidadeMousePitch;

            if (thetaArmaPitch > pitchMax)
                thetaArmaPitch = pitchMax;
            if (thetaArmaPitch < pitchMin)
                thetaArmaPitch = pitchMin;
        }else thetaArmaPitch = 0;

        if (thetaArma > pitchMax)
            thetaArma = pitchMax;
        if (thetaArma < pitchMin)
            thetaArma = pitchMin;
    }
    void AlternarLanterna() { lanternaAcesa = !lanternaAcesa; }
    bool LanternaAcesa() const { return lanternaAcesa; }
    void AtualizaLanterna();
    bool GetPoseCano(float &px, float &py, float &pz,
                     float &dx, float &dy, float &dz) const;
};

#endif
