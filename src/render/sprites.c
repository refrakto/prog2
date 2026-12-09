#include "sprites.h"

#include <raylib.h>
#include <stdio.h>

static int CarregarTexturaSprite(Texture *Sprite, const char *nomeArquivo,
                                 int rotacao) {
    char caminho[MAX_ELEMENTOS];

    // 1. Tenta primeiro na pasta raiz de execução (padrão da avaliação)
    snprintf(caminho, sizeof(caminho), "%s", nomeArquivo);
    if (!FileExists(caminho)) {
        // 2. Se não achar na raiz, tenta na pasta include/sprites/
        snprintf(caminho, sizeof(caminho), "include/sprites/%s", nomeArquivo);
        if (!FileExists(caminho)) {
            // 3. Quando o executavel e iniciado pela pasta saida/
            snprintf(caminho, sizeof(caminho), "../include/sprites/%s",
                     nomeArquivo);
            if (!FileExists(caminho))
                return 0;
        }
    }

    Image img = LoadImage(caminho);
    if (!IsImageValid(img))
        return 0;

    ImageRotate(&img, rotacao);

    *Sprite = LoadTextureFromImage(img);

    UnloadImage(img);

    if (!IsTextureValid(*Sprite))
        return 0;

    return 1;
}

static void LiberarTexturasEntidade(Texture sprites[QTD_DIRECOES]) {
    for (int i = 0; i < QTD_DIRECOES; i++) {
        if (IsTextureValid(sprites[i])) {
            UnloadTexture(sprites[i]);
        }
    }
}

static int CarregarSpritesEntidade(Texture sprites[QTD_DIRECOES],
                                   const char *prefixo) {
    char nomeNone[64];
    char nomeUp[64];

    snprintf(nomeNone, sizeof(nomeNone), "%s_none.png", prefixo);
    snprintf(nomeUp, sizeof(nomeUp), "%s_up.png", prefixo);

    int erro = 0;
    erro += CarregarTexturaSprite(&sprites[DIR_NONE], nomeNone, 0);
    erro += CarregarTexturaSprite(&sprites[DIR_UP], nomeUp, 0);
    erro += CarregarTexturaSprite(&sprites[DIR_DOWN], nomeUp, 180);
    erro += CarregarTexturaSprite(&sprites[DIR_LEFT], nomeUp, -90);
    erro += CarregarTexturaSprite(&sprites[DIR_RIGHT], nomeUp, 90);

    if (erro < 5)
        return 0;

    return 1;
}

int CarregarSprites(Sprites *sprites) {
    if (sprites == NULL)
        return 0;

    *sprites = (Sprites){0};

    if (!CarregarSpritesEntidade(sprites->jogador, "jogador")) {
        LiberarSprites(sprites);
        return 0;
    }

    if (!CarregarSpritesEntidade(sprites->zumbi, "zumbi")) {
        LiberarSprites(sprites);
        return 0;
    }

    return 1;
}

void LiberarSprites(Sprites *sprites) {
    if (sprites == NULL)
        return;

    LiberarTexturasEntidade(sprites->jogador);
    LiberarTexturasEntidade(sprites->zumbi);
}
