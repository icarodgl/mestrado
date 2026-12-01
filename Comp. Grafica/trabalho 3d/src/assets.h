#ifndef ASSETS_H
#define ASSETS_H

#include <GL/gl.h>
#include <string>
#include <vector>
#include "objloader.h"
#include "animation.h"

// -----------------------------------------------------------------------------
// Assets
// Carrega UMA vez todas as malhas/texturas do jogo e compartilha entre todos
// os objetos (Barril, Tiro, Inimigo, Arena, Personagem...).
//
// Uso:
//   const mesh& m = Assets::Get().MalhaBarril();
//   GLuint tex     = Assets::Get().TexBarril();
// -----------------------------------------------------------------------------
class Assets
{
public:
    // ---- Acesso global ----
    static Assets &Get();

    // Carrega tudo. Idempotente: chamadas repetidas não recarregam.
    // Deve ser chamado após o contexto OpenGL existir (glutCreateWindow).
    void Init();

    // Libera tudo (chamar antes de fechar o contexto GL, se possível).
    void Shutdown();

    // ---- Getters de malhas ----
    const mesh &MalhaBarril() const { return m_malhaBarril; }
    const mesh &MalhaBala() const { return m_malhaBala; }
    const mesh &MalhaCone() const { return m_malhaCone; }
    const mesh &MalhaArvore() const { return m_malhaArvore; }
    const mesh &MalhaPersonagem() const { return m_malhaPersonagem; }
    const mesh &MalhaArma() const { return m_malhaArma; }
    const std::vector<mesh> &FramesInimigo() const { return m_framesInimigo; }
    // ---- Getters de animações (ponteiros — não copia) ----
    Animation *AnimParado()          { return &animParado; }
    Animation *AnimAndandoFrente()   { return &animAndandoFrente; }
    Animation *AnimAndandoTras()     { return &animAndandoTras; }
    Animation *AnimAndandoEsq()      { return &animAndandoEsq; }
    Animation *AnimAndandoDir()      { return &animAndandoDir; }

    // ---- Getters de texturas ----
    GLuint TexBarril() const { return m_texBarril; }
    GLuint TexBala() const { return m_texBala; }
    GLuint TexCone() const { return m_texCone; }
    GLuint TexArvore() const { return m_texArvore; }
    GLuint TexChao() const { return m_texChao; }
    GLuint TexInimigo() const { return m_texInimigo; }
    GLuint TexArma() const { return m_texArma; }
    GLuint TexPersonagem() const { return m_texPersonagem; }

    
    // Skybox (6 faces + panorama)
    const GLuint *SkyboxFaces() const { return m_texSkybox; }
    const GLuint *SkyboxFacesNoite() const { return m_texSkyboxNoite; }
    GLuint SkyboxEsfera() const { return m_texSkyboxEsfera; }

    // ---- Escalas/offsets pré-calculados ----
    float EscalaBala() const { return m_escalaBala; }
    float MinYBala() const { return m_minYBala; }
    float EscalaBarril() const { return m_escalaBarril; }
    float MinYBarril() const { return m_minYBarril; }
    float MinYCone() const { return m_minYCone; }
    float MinYArvore() const { return m_minYArvore; }
    float EscalaPersonagem() const { return m_escalaPersonagem; }
    float MinYPersonagem()   const { return m_minYPersonagem; }
    float EscalaArma()       const { return m_escalaArma; }
    // Impede cópia acidental
    Assets(const Assets &) = delete;
    Assets &operator=(const Assets &) = delete;

private:
    Assets() = default;
    ~Assets() = default;

    bool m_iniciado = false;

    // ---- Malhas ----
    mesh m_malhaBarril;
    mesh m_malhaBala;
    mesh m_malhaCone;
    mesh m_malhaArvore;
    std::vector<mesh> m_framesInimigo;
    mesh m_malhaPersonagem;
    mesh m_malhaArma;
    // ---- Animações do jogador ----
    Animation animAndandoFrente;
    Animation animAndandoTras;
    Animation animAndandoEsq;
    Animation animAndandoDir;
    Animation animParado;

    // ---- Texturas ----
    GLuint m_texBarril = 0;
    GLuint m_texPersonagem = 0;
    GLuint m_texBala = 0;
    GLuint m_texCone = 0;
    GLuint m_texArvore = 0;
    GLuint m_texChao = 0;
    GLuint m_texInimigo = 0;
    GLuint m_texArma = 0;
    GLuint m_texSkybox[6] = {0, 0, 0, 0, 0, 0};
    GLuint m_texSkyboxNoite[6] = {0, 0, 0, 0, 0, 0};
    GLuint m_texSkyboxEsfera = 0;


    // ---- Escalas/offsets calculados no load ----
    float m_escalaBala = 1.0f;
    float m_minYBala = 0.0f;
    float m_escalaBarril = 50.0f;
    float m_minYBarril = 100.0f;
    float m_minYCone = 0.0f;
    float m_minYArvore = 0.0f;
    float m_escalaPersonagem = 1.0f;
    float m_minYPersonagem   = 0.0f;
    float m_escalaArma       = 50.0f;
    // ---- Helpers internos ----
    void carregaMalhas();
    void carregaTexturas();

    static GLuint loadTex(const char *caminho);
    static bool loadMeshSafe(mesh &m, const char *caminho);
    static void calculaBoundingBox(const mesh &m, float &escala,
                                   float &minY, float tamanhoAlvo);
};

#endif