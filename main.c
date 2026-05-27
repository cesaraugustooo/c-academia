#include <stdio.h>
#include <locale.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>

#define TF 100
#define NL 50
#define ML 50

// --- MENUS ---
void exibirMenu() {
    system("cls");
    printf("---------------------------------\n");
    printf("         MENU PRINCIPAL          \n");
    printf("---------------------------------\n");
    printf("     1 - Cadastro               |\n");
    printf("     2 - Exclusao               |\n");
    printf("     3 - Lancamento             |\n");
    printf("     4 - Relatorio              |\n");
    printf("     5 - Finalizar              |\n");
    printf("     6 - Sair                   |\n");
    printf("---------------------------------\n");
    printf("Escolha uma opcao: ");
}

void exibirMenu2() {
    system("cls");
    printf("---------------------------------\n");
    printf("---------------------------------\n");
    printf("|    1 - Instrutor              |\n");
    printf("|    2 - Aluno                  |\n");
    printf("|    3 - Modalidade             |\n");
    printf("|    4 - Retornar               |\n");
    printf("---------------------------------\n");
    printf("Escolha uma opcao: ");
}

int buscarInstrutor(int codInstrutorVetor[], int TL, int codigo) {
    int i;
    for(i = 0; i < TL; i++) {
        if(codInstrutorVetor[i] == codigo) return i;
    }
    return -1;
}

int buscarModalidade(int codModalidadeVetor[], int TL, int codigo) {
    int i;
    for(i = 0; i < TL; i++) {
        if(codModalidadeVetor[i] == codigo) return i;
    }
    return -1;
}

int buscarAluno(char cpfAlunoVetor[][15], int TL, char cpf[]) {
    int i;
    for(i = 0; i < TL; i++) {
        if(strcmp(cpfAlunoVetor[i], cpf) == 0) return i;
    }
    return -1;
}

void cadastrarInstrutor(int codInstrutorVetor[], char nomeInstrutorVetor[][NL], int *TL) {
    char nomeInstrutor[NL];
    int codInstrutor;
    int pos;

    if (*TL >= TF) {
        printf("\nLimite de instrutores atingido!\n");
        getch();
        
        return;
    }

    printf("\n--- CADASTRO DE INSTRUTOR ---\n");
    printf("Digite o codigo do instrutor: ");
    while(scanf(" %d", &codInstrutor) != 1) {
        while(getchar() != '\n');
        printf("Codigo Invalido! Digite novamente: ");
    }
    
    pos = buscarInstrutor(codInstrutorVetor, *TL, codInstrutor);
    if(pos != -1) {
        printf("\nCodigo ja cadastrado! (Instrutor: %s)\n", nomeInstrutorVetor[pos]);
        getch();
        return;
    }

    printf("Digite o nome do instrutor: ");
    scanf(" ");
    fgets(nomeInstrutor, NL, stdin);
    nomeInstrutor[strcspn(nomeInstrutor, "\n")] = '\0';

    codInstrutorVetor[*TL] = codInstrutor;
    strcpy(nomeInstrutorVetor[*TL], nomeInstrutor);
    (*TL)++;

    printf("\nInstrutor cadastrado com sucesso!\n");
    getch();
}

void cadastrarModalidade(int codModalidade[], char nomeModalidade[][ML], float valorAula[], int *TL) {
    int codigo, pos;
    char nome[ML];
    float valor;

    if (*TL >= TF) {
        printf("\nLimite de modalidades atingido!\n");
        getch();
        return;
    }

    printf("\n--- CADASTRO DE MODALIDADE ---\n");
    printf("Digite o codigo da modalidade: ");
    scanf(" %d", &codigo);

    pos = buscarModalidade(codModalidade, *TL, codigo);
    if(pos != -1) {
        printf("\nModalidade ja existente: %s\n", nomeModalidade[pos]);
        getch();
        return;
    }

    printf("Digite o nome/descricao da modalidade: ");
    scanf(" ");
    fgets(nome, ML, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    printf("Digite o valor da aula/mensalidade: ");
    scanf(" %f", &valor);

    codModalidade[*TL] = codigo;
    strcpy(nomeModalidade[*TL], nome);
    valorAula[*TL] = valor;
    (*TL)++;

    printf("\nModalidade cadastrada com sucesso!\n");
    getch();
}

void cadastrarAluno(char cpfAluno[][15], char nomeAluno[][NL], int diaVencimento[], float valorMensalidade[], int *TL, int codModalidade[], char nomeModalidade[][ML], float valorAula[], int TLmodalidade) {
    char cpf[15], nome[NL];
    int dia, pos, opt, codMod, posMod;
    float totalSoma = 0;

    if (*TL >= TF) {
        printf("\nLimite de alunos atingido!\n");
        getch();
        return;
    }

    printf("\n--- CADASTRO DE ALUNO ---\n");
    printf("Digite o CPF do aluno (ex: 111.111.111-11): ");
    scanf(" ");
    fgets(cpf, 15, stdin);
    cpf[strcspn(cpf, "\n")] = '\0';

    pos = buscarAluno(cpfAluno, *TL, cpf);
    if(pos != -1) {
        printf("\nAluno com este CPF ja existe: %s\n", nomeAluno[pos]);
        getch();
        return;
    }

    printf("Digite o nome do aluno: ");
    fgets(nome, NL, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    printf("Digite o dia de vencimento da mensalidade (1-31): ");
    scanf(" %d", &dia);

    if(TLmodalidade == 0) {
        printf("\n[Aviso] Nenhuma modalidade cadastrada no sistema. O valor sera zero.\n");
    } else {
        do {
            printf("\nDigite o codigo da modalidade que o aluno ira praticar: ");
            scanf(" %d", &codMod);
            posMod = buscarModalidade(codModalidade, TLmodalidade, codMod);
            
            if(posMod != -1) {
                totalSoma += valorAula[posMod];
                printf(" %s adicionada (R$ %.2f). Total acumulado: R$ %.2f\n", nomeModalidade[posMod], valorAula[posMod], totalSoma);
            } else {
                printf("Modalidade nao encontrada!\n");
            }

            printf("Deseja vincular mais uma modalidade? (1-Sim / 0-Nao): ");
            scanf(" %d", &opt);
        } while(opt == 1);
    }

    strcpy(cpfAluno[*TL], cpf);
    
    strcpy(nomeAluno[*TL], nome);
    
    diaVencimento[*TL] = dia;
    valorMensalidade[*TL] = totalSoma;
    (*TL)++;

    printf("\nAluno cadastrado com sucesso! Valor final da Mensalidade: R$ %.2f\n", totalSoma);
    getch();
}

char excluirInstrutor(int codInstrutorVetor[], char nomeInstrutorVetor[][NL], int codigo, int *TL){
	int pos;
	
	pos = buscarInstrutor(codInstrutorVetor, nomeInstrutorVetor, codigo);
	
	int encontrou = 0;
	if(pos != -1){
		int i;
		for(i = 0; i < *TL; i++){
			if(codInstrutorVetor[i] == codigo){
				
			}
		}
	}
	
	return novoArray;
}

int main() {
    setlocale(LC_ALL, "Portuguese");

    //  Instrutores
    int codInstrutorVetor[TF];
    char nomeInstrutorVetor[TF][NL];
    int TLinstrutor = 0;

    // Modalidades
    int codModalidade[TF];
    char nomeModalidade[TF][ML];
    float valorAula[TF];
    int TLmodalidade = 0;

    // Alunos
    char cpfAluno[TF][15]; 
    char nomeAluno[TF][NL];
    int diaVencimento[TF];
    float valorMensalidade[TF];
    int TLaluno = 0;

    int menuOpcao1 = 0;
    int menuOpcao2 = 0;

    while (menuOpcao1 != 6) {
        exibirMenu();
        if (scanf(" %d", &menuOpcao1) != 1) {
            while(getchar() != '\n');
            continue;
        }

        if (menuOpcao1 >= 1 && menuOpcao1 <= 3) {

            menuOpcao2 = 0;
            while (menuOpcao2 != 4) {
                exibirMenu2();
                if (scanf(" %d", &menuOpcao2) != 1) {
                    while(getchar() != '\n');
                    continue;
                }

                if (menuOpcao1 == 1) { 
                    if (menuOpcao2 == 1) cadastrarInstrutor(codInstrutorVetor, nomeInstrutorVetor, &TLinstrutor);
                    else if (menuOpcao2 == 2) cadastrarAluno(cpfAluno, nomeAluno, diaVencimento, valorMensalidade, &TLaluno, codModalidade, nomeModalidade, valorAula, TLmodalidade);
                    else if (menuOpcao2 == 3) cadastrarModalidade(codModalidade, nomeModalidade, valorAula, &TLmodalidade);
                } 
                else if (menuOpcao1 == 2) {
                	int codigo;
                	
                	printf("Digite o codigo do instrutor a ser deletado: ");
                	while(scanf(" %d", &codigo)){
                		printf("Codigo invalido");
                		while(getchar() != '\n');
					}
					
                	if(menuOpcao2 == 1) nomeInstrutorVetor = excluirInstrutor(codInstrutorVetor,nomeInstrutorVetor, codigo, &TLinstrutor);
                }
            }
        } 
        else if (menuOpcao1 == 4) {
        } 
        else if (menuOpcao1 == 5) {
            printf("\nSistema Finalizado.\n");
            break;
        }
    }

    return 0;
}
