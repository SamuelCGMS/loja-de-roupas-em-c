#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definindo a estrutura para um item
typedef struct {
    int id;
    char nome[50];
    char marca[50];
    int qtd;
    float preco_unitario;
} Item;

// Definindo a estrutura para uma venda
typedef struct {
    char id[20]; // Modificado para aceitar tanto números quanto letras
    Item itens[50]; // Array de itens pertencentes à venda
    int qtd_itens; // Quantidade de itens na venda
    float valor_total; // Valor total da venda
    char data[20]; // Data e hora da venda (formato: DD/MM/AAAA HH:MM)
} Venda;

// Função para calcular o valor total de uma venda sem desconto
float calcular_valor_total_sem_desconto(Venda venda);

// Função de comparação para ordenação das vendas com base no valor total
int compare_valor_total(const void *a, const void *b) {
    Venda *venda_a = (Venda *)a;
    Venda *venda_b = (Venda *)b;

    if (venda_a->valor_total < venda_b->valor_total) {
        return 1; // Inverter a ordem se o valor total de 'a' for menor
    } else if (venda_a->valor_total > venda_b->valor_total) {
        return -1; // Manter a ordem se o valor total de 'a' for maior
    } else {
        return 0; // Igualdade, não é necessário reordenar
    }
}

// Função para imprimir o relatório de vendas em um arquivo e na saída padrão
void print_vendas(Venda *vendas, int qtd_vendas) {
    char data_consulta[11]; // Variável para armazenar a data de consulta

    printf("Digite a data para consultar o relatório de vendas (formato: DD/MM/AAAA): ");
    scanf("%s", data_consulta);

    FILE *arquivo = fopen("loja_roupa.dat", "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo loja_roupa.dat\n");
        return;
    }

    fprintf(arquivo, "===== RELATÓRIO DE VENDAS - Data: %s =====\n\n", data_consulta);

    // Variável para armazenar a quantidade total de roupas vendidas
    int qtd_total_roupas = 0;

    for (int i = 0; i < qtd_vendas; i++) {
        // Verifica se a data da venda corresponde à data de consulta
        if (strcmp(vendas[i].data, data_consulta) == 0) {
            fprintf(arquivo, "Cliente id: %s\n", vendas[i].id);
            fprintf(arquivo, "Data da venda: %s\n", vendas[i].data); // Inclui a data da venda no relatório
            fprintf(arquivo, "Quantidade de itens: %d\n", vendas[i].qtd_itens);
            fprintf(arquivo, "Faturamento: R$ %.2f\n", vendas[i].valor_total);

            // Adicionar a quantidade total de roupas vendidas na venda
            int qtd_roupas_vendidas_venda = 0;

            fprintf(arquivo, "Itens:\n");
            for (int j = 0; j < vendas[i].qtd_itens; j++) {
                fprintf(arquivo, "  - ID: %d\n", vendas[i].itens[j].id);
                fprintf(arquivo, "    Nome: %s\n", vendas[i].itens[j].nome);
                fprintf(arquivo, "    Marca: %s\n", vendas[i].itens[j].marca);
                fprintf(arquivo, "    Quantidade: %d\n", vendas[i].itens[j].qtd);
                fprintf(arquivo, "    Preço unitário: R$ %.2f\n", vendas[i].itens[j].preco_unitario);

                // Adicionar a quantidade de roupas vendidas na venda
                qtd_roupas_vendidas_venda += vendas[i].itens[j].qtd;
            }

            // Adicionar a quantidade total de roupas vendidas
            qtd_total_roupas += qtd_roupas_vendidas_venda;

            fprintf(arquivo, "\nQuantidade total de roupas vendidas nesta venda: %d\n", qtd_roupas_vendidas_venda);
            fprintf(arquivo, "\n"); // Adicionando uma linha em branco após cada relatório de venda
        }
    }

    // Adicionar a quantidade total de roupas vendidas em todas as vendas
    fprintf(arquivo, "Quantidade total de roupas vendidas em todas as vendas: %d\n", qtd_total_roupas);

    fclose(arquivo);
    printf("Relatório de vendas salvo em loja_roupa.dat\n");

    // Exibir o relatório também na saída padrão
    printf("\n===== RELATÓRIO DE VENDAS - Data: %s =====\n\n", data_consulta);

    // Reinicializar a variável para a contagem total de roupas
    qtd_total_roupas = 0;

    for (int i = 0; i < qtd_vendas; i++) {
        // Verifica se a data da venda corresponde à data de consulta
        if (strcmp(vendas[i].data, data_consulta) == 0) {
            printf("Cliente id: %s\n", vendas[i].id);
            printf("Data da venda: %s\n", vendas[i].data); // Inclui a data da venda no relatório
            printf("Quantidade de itens: %d\n", vendas[i].qtd_itens);
            printf("Faturamento: R$ %.2f\n", vendas[i].valor_total);

            // Adicionar a quantidade total de roupas vendidas na venda
            int qtd_roupas_vendidas_venda = 0;

            printf("Itens:\n");
            for (int j = 0; j < vendas[i].qtd_itens; j++) {
                printf("  - ID: %d\n", vendas[i].itens[j].id);
                printf("    Nome: %s\n", vendas[i].itens[j].nome);
                printf("    Marca: %s\n", vendas[i].itens[j].marca);
                printf("    Quantidade: %d\n", vendas[i].itens[j].qtd);
                printf("    Preço unitário: R$ %.2f\n", vendas[i].itens[j].preco_unitario);

                // Adicionar a quantidade de roupas vendidas na venda
                qtd_roupas_vendidas_venda += vendas[i].itens[j].qtd;
            }

            // Adicionar a quantidade total de roupas vendidas
            qtd_total_roupas += qtd_roupas_vendidas_venda;

            printf("\nQuantidade total de roupas vendidas nesta venda: %d\n", qtd_roupas_vendidas_venda);
            printf("\n"); // Adicionando uma linha em branco após cada relatório de venda
        }
    }

    // Adicionar a quantidade total de roupas vendidas em todas as vendas
    printf("Quantidade total de roupas vendidas em todas as vendas: %d\n", qtd_total_roupas);
}

// Função para imprimir o faturamento bruto diário
void print_faturamento_diario(Venda *vendas, int qtd_vendas) {
    double faturamento_diario = 0;
    char data_consulta[11]; // Variável para armazenar a data de consulta

    printf("Digite a data para consultar o faturamento bruto diário (formato: DD/MM/AAAA): ");
    scanf("%s", data_consulta);

    for (int i = 0; i < qtd_vendas; i++) {
        // Verifica se a data da venda corresponde à data de consulta
        if (strcmp(vendas[i].data, data_consulta) == 0) {
            faturamento_diario += vendas[i].valor_total;
        }
    }
    printf("Faturamento bruto diário sob as vendas na data %s: R$ %.2f\n", data_consulta, faturamento_diario);
}

// Função para imprimir a quantidade de clientes que realizaram compras
void print_qtd_clientes(Venda *vendas, int qtd_vendas) {
    int qtd_clientes = 0;
    char data_consulta[11]; // Variável para armazenar a data de consulta

    printf("Digite a data para consultar a quantidade de clientes que realizaram compras (formato: DD/MM/AAAA): ");
    scanf("%s", data_consulta);

    for (int i = 0; i < qtd_vendas; i++) {
        // Verifica se a data da venda corresponde à data de consulta
        if (strcmp(vendas[i].data, data_consulta) == 0) {
            qtd_clientes++;
        }
    }
    printf("Quantidade de clientes que realizaram compras na data %s: %d\n", data_consulta, qtd_clientes);
}

// Função para imprimir os itens mais vendidos
void print_itens_mais_vendidos(Venda *vendas, int qtd_vendas) {
    int tipos_roupas_mais_vendidas[50] = {0};

    for (int i = 0; i < qtd_vendas; i++) {
        for (int j = 0; j < vendas[i].qtd_itens; j++) {
            int item_id = vendas[i].itens[j].id;
            int qtd_item = vendas[i].itens[j].qtd;

            if (qtd_item > 0) {
                tipos_roupas_mais_vendidas[item_id] += qtd_item;
            }
        }
    }

    printf("Itens mais vendidos:\n");
    for (int i = 0; i < 50; i++) {
        if (tipos_roupas_mais_vendidas[i] > 0) {
            printf("Item %d: %d\n", i, tipos_roupas_mais_vendidas[i]);
            // Verificar se a quantidade total vendida do item é maior ou igual a 3 para aplicar desconto
            if (tipos_roupas_mais_vendidas[i] >= 3) {
                printf("Venda com desconto\n");
            } else {
                printf("Venda sem desconto\n");
            }
        }
    }
}

// Função para calcular o valor total de uma venda sem desconto
float calcular_valor_total_sem_desconto(Venda venda) {
    float valor_total_sem_desconto = 0;

    for (int i = 0; i < venda.qtd_itens; i++) {
        int qtd_item = venda.itens[i].qtd;
        float preco_unitario = venda.itens[i].preco_unitario;

        // Calcular o valor total sem desconto somente se a quantidade de itens for maior ou igual a três
        if (qtd_item >= 3) {
            valor_total_sem_desconto += qtd_item * preco_unitario;
        }
    }

    return valor_total_sem_desconto;
}

// Função para exibir o menu
void exibir_menu() {
    printf("\n===== MENU =====\n");
    printf("1. Registrar vendas\n");
    printf("2. Imprimir relatório de vendas\n");
    printf("3. Imprimir faturamento bruto diário\n");
    printf("4. Imprimir quantidade de clientes que realizaram compras\n");
    printf("5. Imprimir itens mais e menos vendidos\n");
    printf("6. Sair\n");
    printf("Escolha uma opção: ");
}

// Função para registrar vendas
void registrar_vendas(Venda *vendas, int *qtd_vendas) {
    int num_vendas;
    char nome_roupa[50];
    char marca_roupa[50];
    char id_cliente[20]; // Modificado para aceitar tanto números quanto letras
    int id_roupa, qtd_roupa;
    float preco_roupa;
    char data_venda[20];

    printf("Digite a quantidade de vendas a serem registradas: ");
    scanf("%d", &num_vendas);

    for (int i = 0; i < num_vendas; i++) {
        printf("\nVenda %d:\n", *qtd_vendas + 1);

        printf("Digite o id do cliente: ");
        scanf("%s", id_cliente); // Modificado para aceitar tanto números quanto letras

        printf("Digite a data da venda (formato: DD/MM/AAAA): ");
        scanf("%s", data_venda); // Solicitação da data da venda

        // Concatena a hora da venda à data da venda
        strcpy(vendas[*qtd_vendas].data, data_venda);
        
        strcpy(vendas[*qtd_vendas].id, id_cliente);

        printf("Quantidade de itens a serem vendidos: ");
        scanf("%d", &vendas[*qtd_vendas].qtd_itens);

        vendas[*qtd_vendas].valor_total = 0; // Inicialize o valor total da venda

        for (int j = 0; j < vendas[*qtd_vendas].qtd_itens; j++) {
            printf("Digite o id da roupa: ");
            scanf("%d", &id_roupa);

            printf("Digite o nome da roupa: ");
            getchar(); // Limpar o buffer do teclado
            fgets(nome_roupa, sizeof(nome_roupa), stdin);
            nome_roupa[strcspn(nome_roupa, "\n")] = '\0'; // Remover o caractere de nova linha

            printf("Digite a marca da roupa: ");
            fgets(marca_roupa, sizeof(marca_roupa), stdin);
            marca_roupa[strcspn(marca_roupa, "\n")] = '\0'; // Remover o caractere de nova linha

            printf("Digite a quantidade da roupa: ");
            scanf("%d", &qtd_roupa);

            printf("Digite o preço unitário da roupa: ");
            scanf("%f", &preco_roupa);

            // Copiando os dados da roupa para a venda
            strcpy(vendas[*qtd_vendas].itens[j].nome, nome_roupa);
            strcpy(vendas[*qtd_vendas].itens[j].marca, marca_roupa);
            vendas[*qtd_vendas].itens[j].id = id_roupa;
            vendas[*qtd_vendas].itens[j].qtd = qtd_roupa;
            vendas[*qtd_vendas].itens[j].preco_unitario = preco_roupa;

            float valor_item = (float)qtd_roupa * preco_roupa;

            // Aplicar desconto somente se a quantidade de itens for maior ou igual a três
            float desconto = 0;
            if (qtd_roupa >= 3) {
                desconto = valor_item * 0.10;
                valor_item -= desconto;
            }

            // Atualizar o valor total da venda
            vendas[*qtd_vendas].valor_total += valor_item;

            printf("Roupa %d: Preço unitário: R$ %.2f, Quantidade: %d, Valor com desconto: R$ %.2f\n", id_roupa, preco_roupa, qtd_roupa, valor_item);
            printf("\n"); // Adicionando uma linha em branco após cada item de roupa
        }

        (*qtd_vendas)++; // Incrementar o contador de vendas
    }
}

// Função principal
int main() {
    Venda vendas[50]; // Array para armazenar as vendas
    int qtd_vendas = 0; // Variável para rastrear a quantidade de vendas realizadas
    int opcao;

    do {
        exibir_menu();
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: // Registrar vendas
                registrar_vendas(vendas, &qtd_vendas);
                break;
            case 2: // Imprimir relatório de vendas
                print_vendas(vendas, qtd_vendas);
                break;
            case 3: // Imprimir faturamento bruto diário
                print_faturamento_diario(vendas, qtd_vendas);
                break;
            case 4: // Imprimir quantidade de clientes que realizaram compras
                print_qtd_clientes(vendas, qtd_vendas);
                break;
            case 5: // Imprimir itens mais vendidos
                print_itens_mais_vendidos(vendas, qtd_vendas);
                break;
            case 6: // Sair
                printf("Encerrando o programa...\n");
                break;
            default:
                printf("Opção inválida. Por favor, escolha uma opção válida.\n");
        }
    } while (opcao != 6);

    return 0;
}
