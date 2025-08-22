#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// Código da Ilha – Edição Free Fire
// Nível: Mestre
// Este programa simula o gerenciamento avançado de uma mochila com componentes coletados durante a fuga de uma ilha.
// Ele introduz ordenação com critérios e busca binária para otimizar a gestão dos recursos.
#define MAX_ITEMS 10
#define MAX_NOME 30
#define MAX_TIPO 20

// Struct para representar um item
typedef struct {
    char nome[MAX_NOME];
    char tipo[MAX_TIPO];
    int quantidade;
} Item;

// Array de itens
Item estoque[MAX_ITEMS];
// Contador de itens no estoque
int num_itens = 0;

// Função para remover a nova linha (\n) do final de uma string lida com fgets
void remover_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

/**
 * @brief Insere um novo item no array de estoque.
 * * @param nome O nome do item a ser inserido.
 * @param tipo O tipo do item a ser inserido.
 * @param quantidade A quantidade do item a ser inserida.
 * @return 1 se a inserção for bem-sucedida, 0 caso contrário (estoque cheio).
 */
int inserirItem(const char *nome, const char *tipo, int quantidade) {
    if (num_itens >= MAX_ITEMS) {
        printf("Estoque cheio! Nao e possivel adicionar mais itens.\n");
        return 0;
    }

    strcpy(estoque[num_itens].nome, nome);
    strcpy(estoque[num_itens].tipo, tipo);
    estoque[num_itens].quantidade = quantidade;
    num_itens++;

    printf("Item '%s' adicionado com sucesso.\n", nome);
    return 1;
}

/**
 * @brief Remove um item do array de estoque pelo seu nome.
 * * @param nome O nome do item a ser removido.
 * @return 1 se a remoção for bem-sucedida, 0 caso contrário (item não encontrado).
 */
int removerItem(const char *nome) {
    for (int i = 0; i < num_itens; i++) {
        // Compara os nomes ignorando maiúsculas e minúsculas
        if (strcasecmp(estoque[i].nome, nome) == 0) { 
            // Move os itens subsequentes para trás para preencher o espaço
            for (int j = i; j < num_itens - 1; j++) {
                estoque[j] = estoque[j+1];
            }
            num_itens--;
            printf("Item '%s' removido com sucesso.\n\n", nome);
            return 1;
        }
    }

    printf("Item '%s' nao encontrado no estoque.\n", nome);
    return 0;
}

/**
 * @brief Busca um item no estoque pelo seu nome.
 * * @param nome O nome do item a ser buscado.
 * @return Um ponteiro para o item encontrado ou NULL se não for encontrado.
 */
Item* buscarItem(const char *nome) {
    for (int i = 0; i < num_itens; i++) {
        // Compara os nomes ignorando maiúsculas e minúsculas
        if (strcasecmp(estoque[i].nome, nome) == 0) {
            return &estoque[i];
        }
    }
    return NULL;
}

/**
 * @brief Lista todos os itens atualmente no estoque.
 */
void listarItens() {
    if (num_itens == 0) {
        printf("O estoque esta vazio.\n");
        return;
    }

    printf("\n--- Estoque (%d/%d) ---\n", num_itens, MAX_ITEMS);
    for (int i = 0; i < num_itens; i++) {
        printf("Nome: %s\n", estoque[i].nome);
        printf("Tipo: %s\n", estoque[i].tipo);
        printf("Quantidade: %d\n", estoque[i].quantidade);
        printf("-------------------------------\n\n");

    }
}

int main() {
    char nome_buffer[MAX_NOME];
    char tipo_buffer[MAX_TIPO];
    int quantidade_buffer;
    int opcao;
    Item *item_encontrado;
    
    // Menu principal com opções:
    // 1. Adicionar um item
    // 2. Remover um item
    // 3. Listar todos os itens
    // 4. Ordenar os itens por critério (nome, tipo, prioridade)
    // 5. Realizar busca binária por nome
    // 0. Sair

    // A estrutura switch trata cada opção chamando a função correspondente.
    // A ordenação e busca binária exigem que os dados estejam bem organizados.
    do {
        printf("--- Menu ---\n");
        printf("1. Inserir item\n");
        printf("2. Remover item\n");
        printf("3. Buscar item\n");
        printf("4. Listar itens\n");
        printf("5. Sair\n");
        printf("Escolha uma opcao: \n");
        scanf("%d", &opcao);
        // Limpar o buffer de entrada após ler um número
        while (getchar() != '\n'); 

        switch (opcao) {
            case 1:
                printf("Digite o nome do item: ");
                fgets(nome_buffer, MAX_NOME, stdin);
                remover_newline(nome_buffer);

                printf("Digite o tipo do item: ");
                fgets(tipo_buffer, MAX_TIPO, stdin);
                remover_newline(tipo_buffer);

                printf("Digite a quantidade: ");
                scanf("%d", &quantidade_buffer);
                // Limpar o buffer de entrada novamente
                while (getchar() != '\n'); 

                inserirItem(nome_buffer, tipo_buffer, quantidade_buffer);
                break;
            case 2:
                printf("Digite o nome do item a ser removido: ");
                fgets(nome_buffer, MAX_NOME, stdin);
                remover_newline(nome_buffer);
                removerItem(nome_buffer);
                break;
            case 3:
                printf("Digite o nome do item a ser buscado: ");
                fgets(nome_buffer, MAX_NOME, stdin);
                remover_newline(nome_buffer);
                
                item_encontrado = buscarItem(nome_buffer);
                if (item_encontrado != NULL) {
                    printf("Item encontrado:\n");
                    printf("  Nome: %s\n", item_encontrado->nome);
                    printf("  Tipo: %s\n", item_encontrado->tipo);
                    printf("  Quantidade: %d\n\n", item_encontrado->quantidade);
                } else {
                    printf("Item '%s' nao encontrado.\n", nome_buffer);
                }
                break;
            case 4:
                listarItens();
                break;
            case 5:
                printf("Saindo do programa. Ate mais!\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while (opcao != 5);

    return 0;
}

// Struct Item:
// Representa um componente com nome, tipo, quantidade e prioridade (1 a 5).
// A prioridade indica a importância do item na montagem do plano de fuga.

// Enum CriterioOrdenacao:
// Define os critérios possíveis para a ordenação dos itens (nome, tipo ou prioridade).

// Vetor mochila:
// Armazena até 10 itens coletados.
// Variáveis de controle: numItens (quantidade atual), comparacoes (análise de desempenho), ordenadaPorNome (para controle da busca binária).

// limparTela():
// Simula a limpeza da tela imprimindo várias linhas em branco.

// exibirMenu():
// Apresenta o menu principal ao jogador, com destaque para status da ordenação.

// inserirItem():
// Adiciona um novo componente à mochila se houver espaço.
// Solicita nome, tipo, quantidade e prioridade.
// Após inserir, marca a mochila como "não ordenada por nome".

// removerItem():
// Permite remover um componente da mochila pelo nome.
// Se encontrado, reorganiza o vetor para preencher a lacuna.

// listarItens():
// Exibe uma tabela formatada com todos os componentes presentes na mochila.

// menuDeOrdenacao():
// Permite ao jogador escolher como deseja ordenar os itens.
// Utiliza a função insertionSort() com o critério selecionado.
// Exibe a quantidade de comparações feitas (análise de desempenho).

// insertionSort():
// Implementação do algoritmo de ordenação por inserção.
// Funciona com diferentes critérios de ordenação:
// - Por nome (ordem alfabética)
// - Por tipo (ordem alfabética)
// - Por prioridade (da mais alta para a mais baixa)

// buscaBinariaPorNome():
// Realiza busca binária por nome, desde que a mochila esteja ordenada por nome.
// Se encontrar, exibe os dados do item buscado.
// Caso contrário, informa que não encontrou o item.
