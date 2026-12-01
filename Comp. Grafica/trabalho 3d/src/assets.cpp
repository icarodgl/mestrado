#include "assets.h"
#include "texture.h"
#include <stdio.h>
#include <math.h>

// -----------------------------------------------------------------------------
// Singleton
// -----------------------------------------------------------------------------
Assets &Assets::Get()
{
    static Assets inst;
    return inst;
}

// -----------------------------------------------------------------------------
// Init
// -----------------------------------------------------------------------------
void Assets::Init()
{
    if (m_iniciado)
        return;

    carregaTexturas();
    carregaMalhas();

    m_iniciado = true;
    printf("Assets: init completo\n");
}

void Assets::Shutdown()
{
    if (!m_iniciado)
        return;

    GLuint texs[] = {
        m_texBarril, m_texBala, m_texCone, m_texArvore,
        m_texChao, m_texInimigo, m_texArma, m_texSkyboxEsfera};
    glDeleteTextures(sizeof(texs) / sizeof(texs[0]), texs);
    glDeleteTextures(6, m_texSkybox);
    glDeleteTextures(6, m_texSkyboxNoite);
    // malhas são RAII (std::vector internamente), só limpa os vetores
    m_malhaBarril.vertsPos.clear();
    m_malhaBala.vertsPos.clear();
    m_malhaCone.vertsPos.clear();
    m_malhaArvore.vertsPos.clear();
    m_framesInimigo.clear();
    m_malhaPersonagem.vertsPos.clear();
    m_malhaArma.vertsPos.clear();
    m_iniciado = false;
}

// -----------------------------------------------------------------------------
// Helpers
// -----------------------------------------------------------------------------
GLuint Assets::loadTex(const char *caminho)
{
    GLuint t = loadBMP(caminho);
    if (t == 0)
        fprintf(stderr, "Assets: FALHA textura '%s'\n", caminho);
    else
        printf("Assets: textura OK '%s' texId=%u\n", caminho, t);
    return t;
}

bool Assets::loadMeshSafe(mesh &m, const char *caminho)
{
    if (!m.loadMesh(caminho))
    {
        fprintf(stderr, "Assets: FALHA malha '%s'\n", caminho);
        return false;
    }
    m.inverterTextura();
    return true;
}

void Assets::calculaBoundingBox(const mesh &m, float &escala,
                                float &minY, float tamanhoAlvo)
{
    if (m.vertsPos.empty())
        return;

    float mn[3] = {1e30f, 1e30f, 1e30f};
    float mx[3] = {-1e30f, -1e30f, -1e30f};
    for (auto &v : m.vertsPos)
    {
        mn[0] = fminf(mn[0], v.x);
        mn[1] = fminf(mn[1], v.y);
        mn[2] = fminf(mn[2], v.z);
        mx[0] = fmaxf(mx[0], v.x);
        mx[1] = fmaxf(mx[1], v.y);
        mx[2] = fmaxf(mx[2], v.z);
    }
    minY = mn[1];

    float maior = fmaxf(mx[1] - mn[1],
                        fmaxf(mx[0] - mn[0], mx[2] - mn[2]));
    escala = (maior > 1e-4f) ? (tamanhoAlvo / maior) : 1.0f;
}

// -----------------------------------------------------------------------------
// Texturas
// -----------------------------------------------------------------------------
void Assets::carregaTexturas()
{
    m_texBarril = loadTex("src/assets/barril.bmp");
    m_texBala = loadTex("src/assets/bala.bmp");
    m_texCone = loadTex("src/assets/cone.bmp");
    m_texArvore = loadTex("src/assets/arvore.bmp");
    m_texChao = loadTex("src/assets/piso2.bmp");
    m_texInimigo = loadTex("src/assets/inimigo/inimigo.bmp");
    m_texArma = loadTex("src/assets/arma.bmp");
    m_texPersonagem = loadTex("src/assets/character.bmp");

    const char *nomes[6] = {
        "src/assets/skybox/right.bmp",
        "src/assets/skybox/left.bmp",
        "src/assets/skybox/top.bmp",
        "src/assets/skybox/bottom.bmp",
        "src/assets/skybox/front.bmp",
        "src/assets/skybox/back.bmp"};
    for (int i = 0; i < 6; ++i)
        m_texSkybox[i] = loadTex(nomes[i]);

    const char *nomesNoite[6] = {
        "src/assets/skybox/noite_right.bmp",
        "src/assets/skybox/noite_left.bmp",
        "src/assets/skybox/noite_top.bmp",
        "src/assets/skybox/noite_bottom.bmp",
        "src/assets/skybox/noite_front.bmp",
        "src/assets/skybox/noite_back.bmp"};
    for (int i = 0; i < 6; ++i)
        m_texSkyboxNoite[i] = loadTex(nomesNoite[i]);

    m_texSkyboxEsfera = loadTex("src/assets/skybox/skybox.bmp");
}

// -----------------------------------------------------------------------------
// Malhas
// -----------------------------------------------------------------------------
void Assets::carregaMalhas()
{
    // Barril
    if (loadMeshSafe(m_malhaBarril, "src/assets/barril.obj"))
        // calculaBoundingBox(m_malhaBarril, m_escalaBarril, m_minYBarril, 48.0f);

        // Bala
        if (loadMeshSafe(m_malhaBala, "src/assets/bala.obj"))
            calculaBoundingBox(m_malhaBala, m_escalaBala, m_minYBala, 15.0f);

    // Cone
    loadMeshSafe(m_malhaCone, "src/assets/cone.obj");

    // Árvore
    loadMeshSafe(m_malhaArvore, "src/assets/arvore2.obj");

    // Inimigo (frames de animação)
    m_framesInimigo.clear();
    for (int i = 1; i <= 10; ++i)
    {
        char path[512];
        snprintf(path, sizeof(path), "src/assets/inimigo/inimigo%d.obj", i);
        mesh m;
        if (m.loadMesh(path))
        {
            m.inverterTextura();
            m_framesInimigo.push_back(std::move(m));
        }
        else
            fprintf(stderr, "Assets: FALHA frame inimigo %d\n", i);
    }
    // Personagem
    if (loadMeshSafe(m_malhaPersonagem, "./src/assets/mirando.obj"))
    {
        calculaBoundingBox(m_malhaPersonagem,
                           m_escalaPersonagem,
                           m_minYPersonagem,
                           90.0f); // 90 = altura visual alvo
    }

    // Arma
    if (loadMeshSafe(m_malhaArma, "src/assets/arma.obj"))
    {
        // Arma não precisa de bbox pra escala — só mantém 1.0
        m_escalaArma = 1.0f;
    }
}