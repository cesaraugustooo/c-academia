#include <stdio.h>
#include <locale.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define TF 100
#define NL 50 
#define ML 50

int main() {
    setlocale(LC_ALL, "Portuguese");
    
    // Instrutores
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

    // Avaliações 
    int vLInst[TF];
    char vLAluno[TF][15];
    char vLDataAval[TF][15];
    int TLlancamento = 0;

    int menuOpcao1 = 0;
    int menuOpcao2 = 0;
    int i, pos, encontrou;
    
    // Auxiliares Instrutor
    char nomeInstrutor[NL];
    int codigoInstrutor;
    
    // Auxiliares Modalidade
    int codigoModAux;
    char nomeModAux[ML];
    float valorModAux;
    
    // Auxiliares Aluno
    char cpfAlunoAux[15];
    char nomeAlunoAux[NL];
    int diaVencAux;
    int optModAluno;
    int codModAluno;
    int posModAluno;
    float totalSomaAluno;
    
    // Auxiliares Lançamento Avaliação
    int codInstAval;
    int posInstAval;
    int posAlunoAval;
    char cpfAlunoAval[15];
    char dataAvalAux[15];

    while (menuOpcao1 != 5) {
        // Exibição do Menu Principal
        system("cls");
        printf("---------------------------------\n");
        printf("         MENU PRINCIPAL          \n");
        printf("---------------------------------\n");
        printf("     1 - Cadastro                |\n");
        printf("     2 - Exclusao                |\n");
        printf("     3 - Lancamento              |\n");
        printf("     4 - Relatorio               |\n");
        printf("     5 - Finalizar               |\n");
        printf("---------------------------------\n");
        printf("Escolha uma opcao: ");

        if (scanf(" %d", &menuOpcao1) != 1) {
            while(getchar() != '\n');
            continue;
        }

        if (menuOpcao1 == 1 || menuOpcao1 == 2) {
            menuOpcao2 = 0;
            while (menuOpcao2 != 4) {
                
                // Exibição do Submenu
                system("cls");
                printf("---------------------------------\n");
                printf("|    1 - Instrutor               |\n");
                printf("|    2 - Aluno                   |\n");
                printf("|    3 - Modalidade              |\n");
                printf("|    4 - Retornar                |\n");
                printf("---------------------------------\n");
                printf("Escolha uma opcao: ");

                if (scanf(" %d", &menuOpcao2) != 1) {
                    while(getchar() != '\n');
                    continue;
                }

                if (menuOpcao2 == 4) break; 

                // ==========================================
                // ---              CADASTROS             ---
                // ==========================================
                if (menuOpcao1 == 1) { 
                    
                    // --- CADASTRO DE INSTRUTOR ---
                    if (menuOpcao2 == 1) {
                        if(TLinstrutor < TF) {
                            do {
                                encontrou = 0;
                                
                                printf("\nDigite o nome do instrutor: ");
                                scanf(" %49[^\n]", nomeInstrutor);
                                while(getchar() != '\n');
                                
                                for(i = 0; i < TLinstrutor; i++) {
                                    if(strcmp(nomeInstrutorVetor[i], nomeInstrutor) == 0) encontrou = 1;
                                }
                            
                                printf("\nDigite o codigo do instrutor: ");
                                scanf("%d", &codigoInstrutor);
                            
                                for(i = 0; i < TLinstrutor; i++) {
                                    if(codigoInstrutor == codInstrutorVetor[i]) encontrou = 1;
                                }
                                
                                if(encontrou) printf("\nInstrutor ja cadastrado!\n");
                            } while(encontrou);
        
        					for ( i = 0; nomeInstrutor[i] != '\0'; i++) {
							    nomeInstrutor[i] = tolower((unsigned char)nomeInstrutor[i]);
							}
        
                            strcpy(nomeInstrutorVetor[TLinstrutor], nomeInstrutor);
                            codInstrutorVetor[TLinstrutor] = codigoInstrutor;
                            TLinstrutor++;
                            printf("\nInstrutor cadastrado com sucesso!\n");
                            getch();
                        } else {
                            printf("\nVetor de instrutores cheio!\n");
                            getch();
                        }
                    }
                    
                    // --- CADASTRO DE ALUNO ---
                    else if (menuOpcao2 == 2) {
                        if (TLaluno >= TF) {
                            printf("\nLimite de alunos atingido!\n");
                            getch();
                        } else if(TLmodalidade > 0) {
                            printf("\n--- CADASTRO DE ALUNO ---\n");
                            printf("Digite o CPF do aluno (apenas numeros): ");
                            scanf(" %11[^\n]", cpfAlunoAux);
							while(getchar() != '\n');
                            // Busca de CPF Duplicado
                            pos = -1;
                            for(i = 0; i < TLaluno; i++) {
                                if(strcmp(cpfAluno[i], cpfAlunoAux) == 0) {
                                    pos = i;
                                    break;
                                }
                            }

                            if(pos != -1) {
                                printf("\nAluno com este CPF ja existe: %s\n", nomeAluno[pos]);
                                getch();
                            } else {
                                printf("Digite o nome do aluno: ");
                                fgets(nomeAlunoAux, NL, stdin);
                                nomeAlunoAux[strcspn(nomeAlunoAux, "\n")] = '\0';

                                printf("Digite o dia de vencimento da mensalidade (1-31): ");
                                scanf(" %d", &diaVencAux);

								while(diaVencAux < 1 || diaVencAux > 31) {
									printf("Dia deve ser maior que 1 e menor ou igual a 31");
									printf("Digite o dia de vencimento da mensalidade (1-31): ");
                                	scanf(" %d", &diaVencAux);
								}

                                totalSomaAluno = 0;
                                if(TLmodalidade == 0) {
                                    printf("\n[Aviso] Nenhuma modalidade cadastrada no sistema. O valor sera zero.\n");
                                } else {
                                    do {
                                        printf("\nDigite o codigo da modalidade que o aluno ira praticar: ");
                                        scanf(" %d", &codModAluno);
                                        
                                        // Busca Modalidade
                                        posModAluno = -1;
                                        for(i = 0; i < TLmodalidade; i++) {
                                            if(codModalidade[i] == codModAluno) {
                                                posModAluno = i;
                                                break;
                                            }
                                        }
                                        
                                        if(posModAluno != -1) {
                                            totalSomaAluno += valorAula[posModAluno];
                                            printf(" %s adicionada (R$ %.2f). Total acumulado: R$ %.2f\n", nomeModalidade[posModAluno], valorAula[posModAluno], totalSomaAluno);
                                        } else {
                                            printf("Modalidade nao encontrada!\n");
                                        }

                                        printf("Deseja vincular mais uma modalidade? (1-Sim / 0-Nao): ");
                                        scanf(" %d", &optModAluno);
                                    } while(optModAluno == 1);
                                }

								for ( i = 0; nomeAlunoAux[i] != '\0'; i++) {
    								nomeAlunoAux[i] = tolower((unsigned char)nomeAlunoAux[i]);
								}

                                strcpy(cpfAluno[TLaluno], cpfAlunoAux);
                                strcpy(nomeAluno[TLaluno], nomeAlunoAux);
                                diaVencimento[TLaluno] = diaVencAux;
                                valorMensalidade[TLaluno] = totalSomaAluno;
                                TLaluno++;

                                printf("\nAluno cadastrado com sucesso! Valor final da Mensalidade: R$ %.2f\n", totalSomaAluno);
                                getch();
                            }
                        }else{
                        	printf("\nCadastre uma modalidade para poder cadastrar um aluno.");
							getch();
						}
                    }
                    
                    // --- CADASTRO DE MODALIDADE ---
                    else if (menuOpcao2 == 3) {
                        if (TLmodalidade >= TF) {
                            printf("\nLimite de modalidades atingido!\n");
                            getch();
                        } else {
                            printf("\n--- CADASTRO DE MODALIDADE ---\n");
                            printf("Digite o codigo da modalidade: ");
                            scanf(" %d", &codigoModAux);

                            // Busca de Modalidade Duplicada
                            pos = -1;
                            for(i = 0; i < TLmodalidade; i++) {
                                if(codModalidade[i] == codigoModAux) {
                                    pos = i;
                                    break;
                                }
                            }

                            if(pos != -1) {
                                printf("\nModalidade ja existente: %s\n", nomeModalidade[pos]);
                                getch();
                            } else {
                                printf("Digite o nome/descricao da modalidade: ");
                                scanf(" %49[^\n]", nomeModAux);

                                printf("Digite o valor da aula/mensalidade: ");
                                scanf(" %f", &valorModAux);

								for (i = 0; nomeModAux[i] != '\0'; i++) {
    								nomeModAux[i] = tolower(nomeModAux[i]);
								}

                                codModalidade[TLmodalidade] = codigoModAux;
                                strcpy(nomeModalidade[TLmodalidade], nomeModAux);
                                valorAula[TLmodalidade] = valorModAux;
                                TLmodalidade++;

                                printf("\nModalidade cadastrada com sucesso!\n");
                                getch();
                            }
                        }
                    }
                } 
                
                // ==========================================
                // ---              EXCLUSÕES             ---
                // ==========================================
                else if (menuOpcao1 == 2) {
                    
                    // --- EXCLUSÃO DE INSTRUTOR ---
                    if(menuOpcao2 == 1) {
                        printf("\n-----EXCLUSAO DE INSTRUTOR-----\n");
                        printf("Digite o codigo do instrutor: ");
                        while(scanf(" %d", &codigoInstrutor) != 1){
                            printf("\nCodigo invalido! Digite novamente: \n");
                            while(getchar() != '\n');
                        }
                        
                        // Busca Instrutor para Exclusão
                        pos = -1;
                        for(i = 0; i < TLinstrutor; i++) {
                            if(codInstrutorVetor[i] == codigoInstrutor) {
                                pos = i;
                                break;
                            }
                        }

                        if(pos == -1){
                            printf("\nInstrutor com o codigo %d nao encontrado\n", codigoInstrutor);
                            getch();
                        } else {
                            // Remanejamento do Vetor
                            for(i = pos; i < TLinstrutor - 1; i++){
                                codInstrutorVetor[i] = codInstrutorVetor[i+1];
                                strcpy(nomeInstrutorVetor[i], nomeInstrutorVetor[i+1]);
                            }
                            TLinstrutor--;
                            printf("\nInstrutor excluido com sucesso\n");
                            getch();
                        }
                    }
                    
                    // --- EXCLUSÃO DE ALUNO ---
                    else if(menuOpcao2 == 2){
                        printf("\n-----EXCLUSAO DE ALUNO-----\n");
                        printf("Digite o CPF do aluno: ");
                        while(getchar() != '\n');
                        fgets(cpfAlunoAux, 15, stdin);
                        cpfAlunoAux[strcspn(cpfAlunoAux, "\n")] = '\0';

                        // Busca Aluno para Exclusão
                        pos = -1;
                        for(i = 0; i < TLaluno; i++) {
                            if(strcmp(cpfAluno[i], cpfAlunoAux) == 0) {
                                pos = i;
                                break;
                            }
                        }
                        
                        if(pos == -1){
                            printf("\nAluno com o CPF %s nao encontrado\n", cpfAlunoAux);
                            getch();
                        } else {
                            int diaSolicitacao;
                            printf("Digite o dia atual da solicitacao (1-31): ");
                            scanf(" %d", &diaSolicitacao);

                            if(diaSolicitacao <= diaVencimento[pos]) {
                                printf("\nFalha na exclusao! O dia da solicitacao (%d) deve ser superior ao dia do vencimento (%d).\n", diaSolicitacao, diaVencimento[pos]);
                                getch();
                            } else {
                                // Remanejamento do Vetor
                                for(i = pos; i < TLaluno - 1; i++){
                                    strcpy(cpfAluno[i], cpfAluno[i + 1]);
                                    strcpy(nomeAluno[i], nomeAluno[i + 1]);
                                    diaVencimento[i] = diaVencimento[i + 1];
                                    valorMensalidade[i] = valorMensalidade[i + 1];
                                }
                                TLaluno--;
                                printf("\nAluno excluido com sucesso.\n");
                                getch();
                            }
                        }
                    }
                    
                    // --- EXCLUSÃO DE MODALIDADE ---
                    else if(menuOpcao2 == 3){
                        printf("\n-----EXCLUSAO DE MODALIDADE-----\n");
                        printf("Digite o codigo da modalidade: ");
                        while(scanf(" %d", &codigoModAux) != 1){
                            printf("\nCodigo invalido! Digite novamente:\n");
                            while(getchar() != '\n');
                        }
                        
                        // Busca Modalidade para Exclusão
                        pos = -1;
                        for(i = 0; i < TLmodalidade; i++) {
                            if(codModalidade[i] == codigoModAux) {
                                pos = i;
                                break;
                            }
                        }

                        if(pos == -1){
                            printf("\nModalidade com o codigo %d nao encontrada\n", codigoModAux);
                            getch();
                        } else {
                            // Remanejamento do Vetor
                            for(i = pos; i < TLmodalidade - 1; i++){
                                codModalidade[i] = codModalidade[i+1];
                                valorAula[i] = valorAula[i+1];
                                strcpy(nomeModalidade[i], nomeModalidade[i+1]);
                            }
                            TLmodalidade--;
                            printf("\nModalidade excluida com sucesso\n");
                            getch();
                        }
                    }
                }
            }
        } 
        
        // ==========================================
        // ---             LANÇAMENTO             ---
        // ==========================================
        else if (menuOpcao1 == 3) {
            if (TLlancamento >= TF) {
                printf("\nLimite de avaliacoes atingido!\n");
                getch();
            } else {
                printf("\n--- LANCAMENTO DE AVALIACAO FISICA ---\n");
                
                printf("Digite o codigo do instrutor: ");
                scanf(" %d", &codInstAval);
                
                // Busca Instrutor
                posInstAval = -1;
                for(i = 0; i < TLinstrutor; i++) {
                    if(codInstrutorVetor[i] == codInstAval) {
                        posInstAval = i;
                        break;
                    }
                }
                
                if(posInstAval == -1) {
                    printf("Nao foi possivel realizar o lancamento. Instrutor não encontrado!\n");
                    getch();
                } else {
                    printf("Digite o CPF do aluno: ");
                    scanf(" ");
                    fgets(cpfAlunoAval, 15, stdin);
                    cpfAlunoAval[strcspn(cpfAlunoAval, "\n")] = '\0';
                    
                    // Busca Aluno
                    posAlunoAval = -1;
                    for(i = 0; i < TLaluno; i++) {
                        if(strcmp(cpfAluno[i], cpfAlunoAval) == 0) {
                            posAlunoAval = i;
                            break;
                        }
                    }

                    if(posAlunoAval == -1) {
                        printf("Nao foi possivel realizar o lancamento. Aluno não encontrado!\n");
                        getch();
                    } else {
                        printf("Digite a data da avaliacao (DD/MM/AAAA): ");
                        scanf(" ");
                        fgets(dataAvalAux, 15, stdin);
                        dataAvalAux[strcspn(dataAvalAux, "\n")] = '\0';

                        vLInst[TLlancamento] = codInstAval;
                        strcpy(vLAluno[TLlancamento], cpfAlunoAval);
                        strcpy(vLDataAval[TLlancamento], dataAvalAux);
                        TLlancamento++;

                        printf("\nAvaliacao lancada com sucesso!\n");
                        getch();
                    }
                }
            }
        } 
        
        // ==========================================
        // ---             RELATÓRIOS             ---
        // ==========================================
       else if (menuOpcao1 == 4) {
            int opcRelatorio = 0;
            while(opcRelatorio != 6) {
                
                // Exibição do Menu Relatórios
                system("cls");
                printf("--------------------------------------\n");
                printf("|         MENU DE RELATORIOS          |\n");
                printf("--------------------------------------\n");
                printf("| 1 - Listagem de Alunos e Valores   |\n");
                printf("| 2 - Listagem de Instrutores        |\n");
                printf("| 3 - Listagem de Modalidades        |\n");
                printf("| 4 - Historico de Avaliacoes Fisicas|\n");
                printf("| 5 - Balanco Financeiro Mensal      |\n");
                printf("| 6 - Retornar                       |\n");
                printf("--------------------------------------\n");
                printf("Escolha uma opcao: ");
                
                scanf(" %d", &opcRelatorio);

                if(opcRelatorio == 1) {
                    printf("\n--- RELATORIO DE ALUNOS ---\n");
                    printf("CPF\t\t| NOME\t\t| DIA VENC.\t| VALOR(R$)\n");
                    printf("------------------------------------------------------------\n");
                    for(i = 0; i < TLaluno; i++) {
                        printf("%s\t| %s\t| %d\t\t| R$ %.2f\n", cpfAluno[i], nomeAluno[i], diaVencimento[i], valorMensalidade[i]);
                    }
                    getch();
                } else if(opcRelatorio == 2) {
                    printf("\n--- RELATORIO DE INSTRUTORES ---\n");
                    printf("CODIGO\t| NOME\n");
                    printf("------------------------------------\n");
                    for(i = 0; i < TLinstrutor; i++) {
                        printf("%d\t| %s\n", codInstrutorVetor[i], nomeInstrutorVetor[i]);
                    }
                    getch();
                } else if(opcRelatorio == 3) {
                    printf("\n--- RELATORIO DE MODALIDADES ---\n");
                    printf("CODIGO\t| DESCRICAO\t| VALOR(R$)\n");
                    printf("------------------------------------\n");
                    for(i = 0; i < TLmodalidade; i++) {
                        printf("%d\t| %s\t| R$ %.2f\n", codModalidade[i], nomeModalidade[i], valorAula[i]);
                    }
                    getch();
                } else if(opcRelatorio == 4) {
                    printf("\n--- HISTORICO DE AVALIACOES FISICAS ---\n");
                    printf("INSTRUTOR\t\t| ALUNO\t\t| DATA\n");
                    printf("------------------------------------------------------------\n");
                    int j;
                    for(j = 0; j < TLlancamento; j++) {
                        
                        // Busca Instrutor
                        int posI = -1;
                        for(i = 0; i < TLinstrutor; i++) {
                            if(codInstrutorVetor[i] == vLInst[j]) {
                                posI = i;
                                break;
                            }
                        }
                        
                        // Busca Aluno
                        int posA = -1;
                        for(i = 0; i < TLaluno; i++) {
                            if(strcmp(cpfAluno[i], vLAluno[j]) == 0) {
                                posA = i;
                                break;
                            }
                        }
                        
                        char nInstrutor[NL] = "Desconhecido";
                        char nAluno[NL] = "Desconhecido";
                        
                        if(posI != -1) strcpy(nInstrutor, nomeInstrutorVetor[posI]);
                        if(posA != -1) strcpy(nAluno, nomeAluno[posA]);

                        printf("%s\t| %s\t| %s\n", nInstrutor, nAluno, vLDataAval[j]);
                    }
                    getch();
                } else if(opcRelatorio == 5) {
                    float receita = 0;
                    for(i = 0; i < TLaluno; i++) receita += valorMensalidade[i];
                    printf("\n--- BALANCO FINANCEIRO ---\n");
                    printf("Total de Alunos Matriculados: %d\n", TLaluno);
                    printf("Receita Total por Mes: R$ %.2f\n", receita);
                    getch();
                }
            }
        }
        else if (menuOpcao1 == 5) {
            printf("\nSistema Finalizado.\n");
        }
    }

    return 0;
}
