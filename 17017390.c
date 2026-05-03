#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char coratual[30];
    char classificacao[30];
    int tempoFila;
    int prioridade;
} Pessoa;

/* --- Função de comparação usada no qsort --- */
int ordenaPessoas(const void *x, const void *y)
{
    const Pessoa *a = (const Pessoa *)x;
    const Pessoa *b = (const Pessoa *)y;

    if (a->prioridade != b->prioridade)
        return b->prioridade - a->prioridade;

    if (a->prioridade >= 4)
        return b->tempoFila - a->tempoFila;

    int aTemTipo = strcmp(a->classificacao, "N/A") != 0;
    int bTemTipo = strcmp(b->classificacao, "N/A") != 0;

    if (aTemTipo != bTemTipo)
        return bTemTipo - aTemTipo;

    return b->tempoFila - a->tempoFila;
}

/* --- Define o nível numérico baseado na cor --- */
int obterPrioridade(char *cor)
{
    if (!strcmp(cor, "Vermelho"))
        return 5;
    if (!strcmp(cor, "Laranja"))
        return 4;
    if (!strcmp(cor, "Amarelo"))
        return 3;
    if (!strcmp(cor, "Verde"))
        return 2;
    if (!strcmp(cor, "Azul"))
        return 1;
    return 0;
}

/* --- Ajusta a cor pela lógica de escalonamento --- */
void atualizarCor(Pessoa *px)
{
    if (!strcmp(px->coratual, "Laranja") && px->tempoFila > 10)
        strcpy(px->coratual, "Vermelho");

    else if (!strcmp(px->coratual, "Amarelo") && px->tempoFila > 60)
        strcpy(px->coratual, "Laranja");

    else if (!strcmp(px->coratual, "Verde") && px->tempoFila > 120)
        strcpy(px->coratual, "Amarelo");

    else if (!strcmp(px->coratual, "Azul") && px->tempoFila > 240)
        strcpy(px->coratual, "Verde");

    px->prioridade = obterPrioridade(px->coratual);
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Uso: ./EP2 <arquivo.csv>\n");
        return 1;
    }

    FILE *entrada = fopen(argv[1], "r");
    if (!entrada)
    {
        printf("Erro ao abrir arquivo.\n");
        return 1;
    }

    int qt = 0, aloc = 12;
    Pessoa *vet = malloc(aloc * sizeof(Pessoa));
    char linha[1024];

    while (fgets(linha, sizeof(linha), entrada))
    {
        linha[strcspn(linha, "\r\n")] = 0;

        if (qt == aloc)
        {
            aloc *= 2;
            vet = realloc(vet, aloc * sizeof(Pessoa));
        }

        char *campo = strtok(linha, ",");
        while (campo && *campo == ' ')
            campo++;

        strcpy(vet[qt].coratual, campo);

        campo = strtok(NULL, ",");
        while (campo && *campo == ' ')
            campo++;
        strcpy(vet[qt].classificacao, campo);

        campo = strtok(NULL, ",");
        vet[qt].tempoFila = atoi(campo);

        atualizarCor(&vet[qt]);
        qt++;
    }

    fclose(entrada);

    qsort(vet, qt, sizeof(Pessoa), ordenaPessoas);

    FILE *saida = fopen("OrdemDeAtendimentos.csv", "w");
    if (!saida)
    {
        printf("Erro ao abrir arquivo de saída.\n");
        free(vet);
        return 1;
    }

    for (int i = 0; i < qt; i++)
        fprintf(saida, "%s, %s, %d\n", vet[i].coratual, vet[i].classificacao, vet[i].tempoFila);

    fclose(saida);
    free(vet);

    printf("Arquivo gerado.\n");
    return 0;
}