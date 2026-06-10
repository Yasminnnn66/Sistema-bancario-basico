	//Trabalho Yasmin, Tema sorteado - 6. Sistema bancario
	// Reutilizei algumas partes do trabalho de estoque
	
	
	//Bibliotecas utilizadas
	#include <stdio.h>
	#include <stdlib.h>
	#include <string.h>
	
	#define ARQUIVO "clientes.txt"
	#define MAX_CLIENTES 10   
	#define NOME_TAM 100
	
	// Struct do cliente: código, nome e saldo... como foi pedido no trabalho
	typedef struct {
	    int codigo;
	    char nome[NOME_TAM];
	    double saldo;
	} Cliente;
	
	//Funcoes que eu utilizei
	
	void carregar_dados(Cliente v[], int n);
	void salvar_dados(Cliente v[], int n);
	void criar_arquivo_padrao(void);
	int encontrar_posicao_por_codigo(Cliente v[], int n, int codigo);
	void mostrar_menu(void);
	void listar_clientes(Cliente v[], int n);
	void depositar(Cliente *c, double valor);
	int sacar(Cliente *c, double valor);
	void exibir_saldo(const Cliente *c);
	void limpar_buffer(void); // tive que pesquisar como faz pra limpar algumas coisas
	void pausa(void);
	
	//criei o vetor que vai armazenar todos os clientes do sistema
	int main(void) {
	    Cliente clientes[MAX_CLIENTES];
	    int opcao = -1;
	    int codigo, posicao;
	    double valor;
	
	    // carrego os dados (se não existir, cria arquivo padrão)
	    carregar_dados(clientes, MAX_CLIENTES);
	
	    do {
	        system("cls"); 
	        mostrar_menu();
	// entrada do usuario
	        printf("Escolha uma opçao: ");
	        if (scanf("%d", &opcao) != 1) {
	            printf("Entrada invalida.\n");
	            limpar_buffer();
	            pausa();
	            continue;
	        }
	        limpar_buffer();
	
	        switch (opcao) {
	
	            case 1:
	                system("cls");
	                printf("Lista de Clientes\n\n");
	                listar_clientes(clientes, MAX_CLIENTES);
	                pausa();
	                break;
	
	            case 2:
	                system("cls");
	                printf("Deposito\n\n");
	                listar_clientes(clientes, MAX_CLIENTES);
	
	                printf("\nCodigo do cliente: ");
	                if (scanf("%d", &codigo) != 1) {
	                    printf("Codigo inválido.\n");
	                    limpar_buffer();
	                    pausa();
	                    break;
	                }
	                limpar_buffer();
	
	                // procuro a posição do cliente no vetor
	                posicao = encontrar_posicao_por_codigo(clientes, MAX_CLIENTES, codigo);
	                if (posicao == -1) {
	                    printf("Cliente nao encontrado.\n");
	                    pausa();
	                    break;
	                }
	
	                printf("Cliente: %s | Saldo atual: R$ %.2f\n",
	                       clientes[posicao].nome, clientes[posicao].saldo);
	
	                printf("Valor do deposito: R$ ");
	                if (scanf("%lf", &valor) != 1) {
	                    printf("Valor invalido.\n");
	                    limpar_buffer();
	                    pausa();
	                    break;
	                }
	                limpar_buffer();
	
	                if (valor <= 0) {
	                    printf("Valor deve ser positivo.\n"); // Lembrei da validacao dessa vez :DD
	                    pausa();
	                    break;
	                }
	
	                depositar(&clientes[posicao], valor);
	                salvar_dados(clientes, MAX_CLIENTES);
	
	                printf("Deposito realizado!\n");
	                pausa();
	                break;
	
	            case 3:
	                system("cls");
	                printf("Saque\n\n");
	                listar_clientes(clientes, MAX_CLIENTES);
	
	                printf("\nCodigo do cliente: ");
	                if (scanf("%d", &codigo) != 1) {
	                    printf("Codigo inválido.\n");
	                    limpar_buffer();
	                    pausa();
	                    break;
	                }
	                limpar_buffer();
	
	                posicao = encontrar_posicao_por_codigo(clientes, MAX_CLIENTES, codigo);
	                if (posicao == -1) {
	                    printf("Cliente nao encontrado.\n");
	                    pausa();
	                    break;
	                }
	
	                printf("Cliente: %s | Saldo atual: R$ %.2f\n",
	                       clientes[posicao].nome, clientes[posicao].saldo);
	
	                printf("Valor do saque: R$ ");
	                if (scanf("%lf", &valor) != 1) {
	                    printf("Valor invalido.\n");
	                    limpar_buffer();
	                    pausa();
	                    break;
	                }
	                limpar_buffer();
	
	                if (valor <= 0) {
	                    printf("Valor deve ser positivo.\n");
	                    pausa();
	                    break;
	                }
	
	                if (sacar(&clientes[posicao], valor)) {
	                    salvar_dados(clientes, MAX_CLIENTES);
	                    printf("Saque realizado!\n");
	                } else {
	                    printf("Saldo insuficiente.\n");
	                }
	
	                pausa();
	                break;
	
	            case 4:
	    system("cls");
	    printf("CONSULTA DE SALDO\n\n");
	
	    printf("Informe o código do cliente: ");
	    if (scanf("%d", &codigo) != 1) {
	        printf("Código inválido.\n");
	        limpar_buffer(); 
	        pausa();
	        break;
	    }
	    limpar_buffer(); 
	
	    posicao = encontrar_posicao_por_codigo(clientes, MAX_CLIENTES, codigo);
	
	    if (posicao == -1) {
	        printf("\nCliente nao encontrado.\n");
	    } else {
	        system("cls");
	        printf("Consulta de saldo\n\n");
	        exibir_saldo(&clientes[posicao]);
	    }
	
	    pausa();
	    break;
		
	            case 0:
	                system("cls");
	                printf("Saindo...\n");
	                salvar_dados(clientes, MAX_CLIENTES);
	                pausa();
	                break;
	
	            default:
	                printf("Opcao invalida.\n");
	                pausa();
	                break;
	        }
	
	    } while (opcao != 0);
	
	    return 0;
	}
	
	
	// limpa lixo do teclado deixado pelo scanf
	void limpar_buffer(void) {
	    int c;
	    while ((c = getchar()) != '\n' && c != EOF) {}
	}
	
	// pausa para o usuário ler a tela
	void pausa(void) {
	    printf("\nPressione ENTER para continuar...");
	    getchar();
	}
	
	// mostra o menu
	void mostrar_menu(void) {
	    printf("--------------------------------\n");
	    printf("        Sistema Bancario        \n");
	    printf("--------------------------------\n");
	    printf("1 - Listar clientes\n");
	    printf("2 - Deposito\n");
	    printf("3 - Saque\n");
	    printf("4 - Consultar saldo\n");
	    printf("0 - Sair\n");
	    printf("================================\n");
	}
	
	// lista clientes
	void listar_clientes(Cliente v[], int n) {
	    printf("%-5s %-20s %-10s\n", "COD", "NOME", "SALDO");
	    printf("----------------------------------------\n");
	    for (int i = 0; i < n; i++) {
	        printf("%-5d %-20s R$ %.2f\n", v[i].codigo, v[i].nome, v[i].saldo);
	    }
	}
	
	// retorna posição do cliente no vetor, ou -1 se não encontrado
	int encontrar_posicao_por_codigo(Cliente v[], int n, int codigo) {
	    for (int i = 0; i < n; i++) {
	        if (v[i].codigo == codigo) return i;
	    }
	    return -1;
	}
	
	// adiciona valor ao saldo do cliente
	void depositar(Cliente *c, double valor) {
	    c->saldo += valor;
	}
	
	// tenta fazer saque; retorna 1 se ok, 0 se saldo insuficiente
	int sacar(Cliente *c, double valor) {
	    if (c->saldo >= valor) {
	        c->saldo -= valor;
	        return 1;
	    }
	    return 0;
	}
	
	// mostra o saldo do cliente
	void exibir_saldo(const Cliente *c) {
	    printf("Cliente: %s\n", c->nome);
	    printf("Código : %d\n", c->codigo);
	    printf("Saldo  : R$ %.2f\n", c->saldo);
	}
	
	
	// carrega dados do arquivo; preenche posições faltantes e salva
	void carregar_dados(Cliente v[], int n) {
	    FILE *f = fopen(ARQUIVO, "r");
	
	    if (!f) {
	        // se arquivo não existe, cria o padrão com os clientes e reabre
	        criar_arquivo_padrao();
	        f = fopen(ARQUIVO, "r");
	        if (!f) {
	            printf("Erro ao abrir arquivo de dados.\n");
	            exit(1);
	        }
	    }
	
	    char linha[256];
	    int i = 0;
	
	    // le linha por linha 
	    while (fgets(linha, sizeof(linha), f) && i < n) {
	        if (strstr(linha, "codigo") != NULL) continue; // pular header
	
	        int cod;
	        char nome[NOME_TAM];
	        double saldo;
	
	        // tenta ler formato: codigo,nome,saldo
	        if (sscanf(linha, "%d,%99[^,],%lf", &cod, nome, &saldo) == 3) {
	            v[i].codigo = cod;
	            strcpy(v[i].nome, nome);
	            v[i].saldo = saldo;
	            i++;
	        } else {
	            // linha inválida: ignorar e continuar (não incrementa i) ... tive que pesquisar e rever slides
	        }
	    }
	
	    fclose(f);
	
	    // se faltaram registros, completo com placeholders e salvo
	    if (i < n) {
	        for (int j = i; j < n; j++) {
	            v[j].codigo = j + 1;
	            snprintf(v[j].nome, NOME_TAM, "Cliente %d", j + 1);
	            v[j].saldo = 0.0;
	        }
	        salvar_dados(v, n); // grava arquivo atualizado
	    }
	}
	
	// salva vetor de clientes no arquivo (sobrescreve)
	void salvar_dados(Cliente v[], int n) {
	    FILE *f = fopen(ARQUIVO, "w");
	    if (!f) {
	        printf("Erro ao abrir arquivo para escrita.\n");
	        return;
	    }
	
	    fprintf(f, "codigo,nome,saldo\n");
	    for (int i = 0; i < n; i++) {
	        fprintf(f, "%d,%s,%.2f\n", v[i].codigo, v[i].nome, v[i].saldo);
	    }
	
	    fclose(f);
	}
	
	// cria arquivo padrão com os clientes, só quando não tem arquivo
	void criar_arquivo_padrao(void) {
	    FILE *f = fopen(ARQUIVO, "w");
	    if (!f) return;
	
	    fprintf(f, "codigo,nome,saldo\n");
	    fprintf(f, "1,Ana,1500.50\n");
	    fprintf(f, "2,Bruno,200.00\n");
	    fprintf(f, "3,Camila,350.75\n");
	    fprintf(f, "4,Daniel,1200.00\n");
	    fprintf(f, "5,Elisa,0.00\n");
	    fprintf(f, "6,Fabio,50.25\n");
	    fprintf(f, "7,Gabriel,725.90\n");
	    fprintf(f, "8,Helena,980.00\n");
	    fprintf(f, "9,Igor,15.00\n");
	    fprintf(f, "10,Julia,2630.40\n");
	
	    fclose(f);
	}

