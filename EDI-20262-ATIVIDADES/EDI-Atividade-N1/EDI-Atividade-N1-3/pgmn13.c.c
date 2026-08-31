/*-----------------------------------------------------------------------*
 *                                                                     *
 * Disciplina: Estrutura de Dados                                      *
 *              Prof. Verissimo                                        *
 *                                                                     *
 *-----------------------------------------------------------------------*
 * Objetivo do Programa: xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          *
 *                       xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx          *
 *                                                                     *
 * Data - 31/08/2026                                                   *
 * Autor: Diogo Augusto Rodrigues Leme dos Santos                      *
 *-----------------------------------------------------------------------*/
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define o valor mínimo para um serviço ser considerado premium.
#define VALOR_PREMIUM 100.0

// Struct que representa os veículos atendidos no sistema.
typedef struct {
    char placa[8];
    float valor;
} Veiculo;


// Função responsável por exibir o cabeçalho do sistema.
// É chamada somente uma vez no início do programa.
void exibirCabecalho(void) {
    printf("=================================\n");
    printf("LAVA-RAPIDO BRILHO TOTAL - FILA DE ATENDIMENTO\n");
    printf("=================================\n");
}


// Função responsável por preencher os dados da frota.
// Utiliza um for e aritmética de ponteiros para registrar
// a placa e o valor de cada veículo.
void preencherFrota(Veiculo *frota, int quantidade) {

    for (int i = 0; i < quantidade; i++) {

        printf("Placa do veiculo %d: ", i + 1);
        scanf("%7s", (frota + i)->placa);

        printf("Valor do servico (R$): ");
        scanf("%f", &(frota + i)->valor);
    }
}


// Função que percorre a frota de forma recursiva.
// Não utiliza for ou while para percorrer os veículos.
void exibirFrotaRecursivo(Veiculo *frota, int indice, int quantidade) {

    // Quando o índice chega ao final da frota, a função encerra.
    if (indice == quantidade) {
        return;
    }

    // Exibe os dados do veículo que está na posição atual.
    printf("%d) Placa: %s | Valor: R$ %.2f\n",
           indice + 1,
           frota[indice].placa,
           frota[indice].valor);

    // Continua a exibição a partir do próximo veículo.
    exibirFrotaRecursivo(frota, indice + 1, quantidade);
}


// Função que calcula recursivamente o valor total dos serviços realizados.
float calcularValorTotalRecursivo(Veiculo *frota, int indice, int quantidade) {

    // Quando chegar ao final da frota, não há mais valores para somar.
    if (indice == quantidade) {
        return 0.0f;
    }

    // Soma o valor do veículo atual com os valores das próximas posições.
    return frota[indice].valor +
           calcularValorTotalRecursivo(frota, indice + 1, quantidade);
}


// Função que procura recursivamente uma placa dentro da frota.
int buscarVeiculoRecursivo(Veiculo *frota, int indice, int quantidade, char placa[8]) {

    // Se chegar ao final da frota sem encontrar a placa, retorna -1.
    if (indice == quantidade) {
        return -1;
    }

    // Verifica se a placa procurada pertence ao veículo atual.
    if (strcmp(frota[indice].placa, placa) == 0) {
        return indice;
    }

    // Continua a busca na próxima posição da frota.
    return buscarVeiculoRecursivo(
        frota,
        indice + 1,
        quantidade,
        placa
    );
}


// Função que conta recursivamente quantos serviços são considerados premium.
int contarPremiumRecursivo(Veiculo *frota, int indice, int quantidade) {

    // Ao chegar ao final da frota, não existem mais serviços para contar.
    if (indice == quantidade) {
        return 0;
    }

    // Verifica se o valor do serviço atual atingiu o mínimo para ser premium.
    if (frota[indice].valor >= VALOR_PREMIUM) {

        return 1 + contarPremiumRecursivo(
            frota,
            indice + 1,
            quantidade
        );

    } else {

        return 0 + contarPremiumRecursivo(
            frota,
            indice + 1,
            quantidade
        );
    }
}


int main(void)
{
    int quantidade;

    // Mostra o cabeçalho assim que o programa é iniciado.
    exibirCabecalho();

    // Solicita a quantidade de veículos que serão atendidos no dia.
    printf("Quantos veiculos serao atendidos hoje? ");
    scanf("%d", &quantidade);

    // Reserva dinamicamente o espaço necessário para armazenar os veículos.
    Veiculo *frota = (Veiculo *) malloc(quantidade * sizeof(Veiculo));

    // Verifica se a memória foi alocada corretamente.
    if (frota == NULL) {
        printf("Erro ao alocar memoria!\n");
        return 1;
    }

    // Recebe e armazena os dados dos veículos.
    preencherFrota(frota, quantidade);

    // Exibe todos os veículos utilizando a função recursiva.
    printf("\n--- Veiculos atendidos hoje ---\n");
    exibirFrotaRecursivo(frota, 0, quantidade);

    char placaBusca[8];

    // Solicita uma placa para realizar a busca na frota.
    printf("\n--- Busca recursiva por placa ---\n");
    printf("Placa a ser pesquisada: ");
    scanf("%7s", placaBusca);

    // Procura a placa informada e armazena sua posição.
    int pos = buscarVeiculoRecursivo(
        frota,
        0,
        quantidade,
        placaBusca
    );

    // Mostra os dados do veículo caso a placa tenha sido encontrada.
    if (pos != -1) {

        printf(
            "Veiculo encontrado na posicao %d! Placa: %s | Valor: R$ %.2f\n",
            pos + 1,
            frota[pos].placa,
            frota[pos].valor
        );

    } else {

        printf("Veiculo nao encontrado na frota.\n");
    }

    // Calcula a quantidade de serviços premium e o total arrecadado.
    int qtdPremium = contarPremiumRecursivo(
        frota,
        0,
        quantidade
    );

    float total = calcularValorTotalRecursivo(
        frota,
        0,
        quantidade
    );

    // Exibe um resumo dos atendimentos realizados durante o dia.
    printf("\n--- Resumo do dia ---\n");
    printf("Total de veiculos atendidos: %d\n", quantidade);
    printf("Servicos premium (>= R$ 100.00): %d\n", qtdPremium);
    printf("Valor total arrecadado: R$ %.2f\n", total);

    // Libera a memória utilizada pela frota.
    free(frota);
    frota = NULL;

    printf("\nMemoria da frota liberada com sucesso. Sistema encerrado.\n");

    return 0;
}
