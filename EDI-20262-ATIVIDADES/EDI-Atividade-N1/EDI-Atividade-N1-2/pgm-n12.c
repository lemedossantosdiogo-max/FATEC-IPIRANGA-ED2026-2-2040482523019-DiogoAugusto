
// == By: Diogo Augusto == ////////
// == 3° Semestre Ads Noturno == //
// == Fatec Ipiranga == ///////////



#include <stdio.h>

// Define a quantidade de produtos que serão controlados no estoque
// e o valor mínimo considerado para um estoque crítico.
#define TAMANHO_ESTOQUE 5
#define ESTOQUE_MINIMO 10

// Vetor global que guarda a quantidade de cada produto.
// Ele pode ser acessado diretamente pelas funções que precisam
// consultar ou alterar os valores do estoque.
int estoque[TAMANHO_ESTOQUE];

// Funções
void exibirCabecalho(void);
void preencherEstoque(void);
void exibirEstoque(int momento);
float calcularMediaEstoque(void);
void simularReposicao(int quantidadeAtual, int reposicao);
void aplicarReposicaoGeral(int reposicao);
void identificarEstoqueCritico(int minimo);

// Mostra o título do sistema no início do programa.
void exibirCabecalho(void) {
    printf("=================================\n");
    printf("SISTEMA DE ESTOQUE - LOJA CONSTRUMAIS\n");
    printf("=================================\n");
}

// Lê pelo teclado a quantidade de cada produto e armazena
// os valores no vetor de estoque usando um ponteiro.
void preencherEstoque(void) {
    int *p = estoque;
    int qtd_lida;
    
    for (int i = 0; i < TAMANHO_ESTOQUE; i++) {
        printf("Quantidade do produto %d: ", i + 1);
        scanf("%d", &qtd_lida);
        *(p + i) = qtd_lida; 
    }
}

// Mostra na tela a quantidade atual de cada produto.
// O parâmetro "momento" indica se estamos mostrando o estoque
// antes ou depois da reposição.
void exibirEstoque(int momento) {
    int *p = estoque;
    
    if (momento == 0) {
        printf("-- Estoque atual (antes da reposicao) --\n");
    } else {
        printf("-- Estoque final (apos reposicao) --\n");
    }
    
    for (int i = 0; i < TAMANHO_ESTOQUE; i++) {
        printf("Produto %d: %d unidades\n", i + 1, *(p + i));
    }
}

// Calcula a média das quantidades de todos os produtos
// armazenados no estoque e retorna o resultado.
float calcularMediaEstoque(void) {
    int *p = estoque;
    int soma_total = 0;
    
    for (int i = 0; i < TAMANHO_ESTOQUE; i++) {
        // Soma a quantidade de cada produto ao total.
        soma_total = soma_total + *(p + i);
    }
    
    return (float)soma_total / TAMANHO_ESTOQUE;
}

// Apenas simula uma reposição para mostrar qual seria o resultado.
// Como os valores são passados por valor, o estoque original
// não é alterado nessa função.
void simularReposicao(int quantidadeAtual, int reposicao) {
    int resultado_simulado = quantidadeAtual + reposicao;
    printf("Simulacao para o produto 1: %d + %d = %d (nao aplicado ainda)\n", quantidadeAtual, reposicao, resultado_simulado);
}

// Aplica a reposição em todos os produtos do estoque.
// O vetor global é acessado através de um ponteiro, então os
// valores armazenados nele são alterados diretamente.
void aplicarReposicaoGeral(int reposicao) {
    int *p = estoque;
    
    for (int i = 0; i < TAMANHO_ESTOQUE; i++) {
        *(p + i) = *(p + i) + reposicao;
    }
}

// Verifica quais produtos estão abaixo da quantidade mínima definida.
// Para cada produto nessa situação, uma mensagem é exibida na tela.
void identificarEstoqueCritico(int minimo) {
    int *p = estoque;
    
    printf("-- Analise de estoque critico (minimo = %d unidades) --\n", minimo);
    
    for (int i = 0; i < TAMANHO_ESTOQUE; i++) {
        if (*(p + i) < minimo) {
            printf("Produto %d esta em nivel critico: %d unidades (abaixo do minimo)\n", i + 1, *(p + i));
        }
    }
}

int main(void) {
    int reposicao;
    int *ptr_base = estoque; // Aponta para o primeiro elemento do vetor.

    // Exibe o cabeçalho do sistema.
    exibirCabecalho();
    
    // Solicita ao usuário as quantidades dos produtos.
    preencherEstoque();
    
    // Pergunta ao usuário quantas unidades serão adicionadas ao estoque.
    printf("Quantidade de reposicao a aplicar: ");
    scanf("%d", &reposicao);
    
    // Mostra o estoque antes de aplicar a reposição.
    exibirEstoque(0);
    
    // Faz uma simulação usando passagem por valor.
    // Nesse momento, os valores reais do estoque continuam iguais.
    printf("-- Simulacao de reposicao (passagem por valor) --\n");
    simularReposicao(*ptr_base, reposicao);
    printf("Quantidade do produto 1 apos a simulacao (inalterada): %d\n", *ptr_base);
    
    // Aplica de fato a reposição em todos os produtos.
    // A função utiliza um ponteiro para alterar os valores do vetor.
    printf("-- Aplicacao real da reposicao (ponteiro interno ao vetor global) --\n");
    aplicarReposicaoGeral(reposicao);
    printf("Reposicao de %d unidades aplicada a todos os produtos do estoque.\n", reposicao);
    
    // Mostra o estoque depois da reposição.
    exibirEstoque(1);
    
    // Calcula e mostra a média final das quantidades em estoque.
    printf("-- Media geral do estoque --\n");
    printf("Media final: %.2f unidades\n", calcularMediaEstoque());
    
    // Verifica se algum produto está abaixo do estoque mínimo.
    identificarEstoqueCritico(ESTOQUE_MINIMO);
    
    return 0;
}