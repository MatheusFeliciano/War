#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Estrutura que representa um territorio
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
    int ativo; // 1 = existe, 0 = foi eliminado
} Territorio;

// Funcao para cadastrar 5 territorios
void cadastrarTerritorios(Territorio* mapa) {
    for (int i = 0; i < 5; i++) {
        printf("\n--- Cadastro do territorio %d ---\n", i + 1);
        printf("Nome do territorio: ");
        scanf(" %29[^\n]", mapa[i].nome);

        printf("Cor do exercito: ");
        scanf(" %9s", mapa[i].cor);

        printf("Numero de tropas: ");
        scanf("%d", &mapa[i].tropas);

        mapa[i].ativo = 1;
    }
}

// Exibir todos os territorios ativos
void exibirMapa(Territorio* mapa) {
    printf("\n===== MAPA ATUAL =====\n");
    for (int i = 0; i < 5; i++) {
        if (mapa[i].ativo)
            printf("%d) %s | Cor: %s | Tropas: %d\n", i + 1, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
        else
            printf("%d) %s | **ELIMINADO**\n", i + 1, mapa[i].nome);
    }
}

// Simula um ataque com dados
void atacar(Territorio* atacante, Territorio* defensor) {
    if (!atacante->ativo || !defensor->ativo) {
        printf("Um dos territorios nao esta ativo.\n");
        return;
    }

    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("Nao e possivel atacar um territorio da mesma cor.\n");
        return;
    }

    if (atacante->tropas <= 1) {
        printf("O atacante precisa ter mais de 1 tropa para atacar.\n");
        return;
    }

    printf("\n%s (%s) esta atacando %s (%s)!\n",
           atacante->nome, atacante->cor, defensor->nome, defensor->cor);

    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("Dado do atacante: %d | Dado do defensor: %d\n",
           dadoAtacante, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("Ataque bem-sucedido!\n");
        defensor->tropas--;

        if (defensor->tropas <= 0) {
            printf("%s foi conquistado por %s!\n",
                   defensor->nome, atacante->cor);
            strcpy(defensor->cor, atacante->cor);
            defensor->tropas = atacante->tropas - 1;
        }
    } else {
        printf("Defesa bem-sucedida!\n");
        atacante->tropas--;
    }

    if (atacante->tropas <= 0) {
        printf("%s perdeu todas as tropas e foi eliminado!\n", atacante->nome);
        atacante->ativo = 0;
    }
    if (defensor->tropas <= 0) {
        printf("%s perdeu todas as tropas e foi eliminado!\n", defensor->nome);
        defensor->ativo = 0;
    }
}

// Verifica se so resta um jogador ativo
int verificarVencedor(Territorio* mapa) {
    char corViva[10] = "";
    int count = 0;
    for (int i = 0; i < 5; i++) {
        if (mapa[i].ativo) {
            if (count == 0) strcpy(corViva, mapa[i].cor);
            else if (strcmp(corViva, mapa[i].cor) != 0)
                return 0; // ainda ha mais de uma cor
            count++;
        }
    }
    if (count > 0) {
        printf("\n*** A cor %s conquistou todos os territorios! ***\n", corViva);
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));

    Territorio* mapa = (Territorio*)calloc(5, sizeof(Territorio));
    if (!mapa) {
        printf("Erro de memoria.\n");
        return 1;
    }

    cadastrarTerritorios(mapa);

    while (1) {
        exibirMapa(mapa);

        int atacante, defensor;
        printf("\nEscolha o numero do territorio atacante (1-5, 0 para sair): ");
        scanf("%d", &atacante);
        if (atacante == 0) break;

        printf("Escolha o numero do territorio defensor (1-5): ");
        scanf("%d", &defensor);

        if (atacante < 1 || atacante > 5 || defensor < 1 || defensor > 5 || atacante == defensor) {
            printf("Escolha invalida.\n");
            continue;
        }

        atacar(&mapa[atacante - 1], &mapa[defensor - 1]);

        if (verificarVencedor(mapa))
            break;

        printf("\nPressione ENTER para continuar para o proximo turno...");
        getchar(); // consome o \n pendente
        getchar(); // espera enter
    }

    free(mapa);
    printf("\nJogo encerrado.\n");
    return 0;
}
