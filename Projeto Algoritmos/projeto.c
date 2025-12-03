#include <stdio.h>
#include <locale.h>
#include <stdlib.h> // qsort, malloc, realloc, free
#include <string.h>
#include <ctype.h>

// Structs
typedef struct {
    int dia;
    int mes;
    int ano;
} td_data;

typedef struct {
    int hora;
    int min;
} td_hora;

typedef struct {
    int codigo_dis;
    char disciplina[100];
} td_disciplina;

typedef struct {
    int ra;
    char nome[100];
    char email[100];
} td_aluno;

typedef struct {
    int ra;
    int codigo_dis;
    td_data data_matricula;
    float notas[4];
} td_matricula;

typedef struct {
    td_aluno aluno;
    td_hora horario;
    td_data data;
    char descricao[300];
} td_compromisso;

// Prototipos (alocação)
td_aluno* aloca_vetor_alunos(int *dimensao);
td_aluno* realoca_vetor_alunos(td_aluno *vetor, int *dimensao);
td_disciplina* aloca_vetor_disciplinas(int *dimensao);
td_disciplina* realoca_vetor_disciplinas(td_disciplina *vetor, int *dimensao);
td_matricula* aloca_vetor_matriculas(int *dimensao);
td_matricula* realoca_vetor_matriculas(td_matricula *vetor, int *dimensao);
td_compromisso* aloca_vetor_compromissos(int *dimensao);
td_compromisso* realoca_vetor_compromissos(td_compromisso *vetor, int *dimensao);

// Prototipos de funcoes principais
void cadastra_aluno(td_aluno vetor[], int posicao);
void cadastra_disciplina(td_disciplina vetor[], int posicao);
void cadastra_matricula(td_matricula vetor[], int posicao, td_aluno alunos[], int tam_alunos, td_disciplina disciplinas[], int tam_disciplinas);
int verifica_data(td_data *data);
int verifica_horario(td_hora *hora);
void cadastra_compromisso(td_compromisso vetor[], int posicao, td_aluno alunos[], int tam_alunos);
void imprime_vetor_de_alunos(td_aluno vetor[], int dimensao);
int encontra_aluno(td_aluno *vetor, int dimensao, int codigo);
int encontra_disciplina(td_disciplina *vetor, int dimensao, int codigo);
int procura_data(td_compromisso *vetor, int dimensao, td_data *data, int ra);
int procura_horario(td_compromisso *vetor, int dimensao, td_hora *hora, td_data *data, int ra);
int verifica_email(char email[]);

void le_horario(td_hora *hora);
void le_data(td_data *data);

// qsort comparadores
int compara_alunos_ra(const void *a, const void *b);
int compara_compromissos_data_hora(const void *a, const void *b);
int compara_compromissos_ra_data_hora(const void *a, const void *b);
int compara_compromissos_hora_ra(const void *a, const void *b);
int compara_compromissos_data_hora_ra(const void *a, const void *b);

// Relatórios
void relatorio_compromissos_aluno(td_compromisso vetor[], int dimensao, td_aluno alunos[], int tam_alunos);
void relatorio_compromissos_todos(td_compromisso vetor[], int dimensao);
void relatorio_compromissos_data(td_compromisso vetor[], int dimensao);
void relatorio_compromissos_todas_datas(td_compromisso vetor[], int dimensao);
void relatorio_dados_aluno(td_aluno vetor[], int dimensao, td_matricula matriculas[], int tam_matriculas, td_disciplina disciplinas[], int tam_disciplinas);
void relatorio_dados_todos_alunos(td_aluno vetor[], int dimensao);

// MAIN
int main() {
    // Variáveis para controle dos vetores
    int dim_alunos = 10, dim_disciplinas = 10, dim_matriculas = 20, dim_compromissos = 15;
    int qtd_alunos = 0, qtd_disciplinas = 0, qtd_matriculas = 0, qtd_compromissos = 0;
    
    // Alocação inicial dos vetores
    td_aluno *alunos = aloca_vetor_alunos(&dim_alunos);
    td_disciplina *disciplinas = aloca_vetor_disciplinas(&dim_disciplinas);
    td_matricula *matriculas = aloca_vetor_matriculas(&dim_matriculas);
    td_compromisso *compromissos = aloca_vetor_compromissos(&dim_compromissos);
    
    int opcao;
    do {
        printf("\nMENU PRINCIPAL\n");
        printf("1 - Cadastrar aluno\n");
        printf("2 - Cadastrar disciplina\n");
        printf("3 - Cadastrar matricula\n");
        printf("4 - Cadastrar compromisso\n");
        printf("5 - Imprimir compromissos\n");
        printf("6 - Imprimir dados de um aluno\n");
        printf("7 - Imprimir dados de todos os alunos\n");
        printf("8 - Sair\n");
        printf("Sua Opcao: ");
        if (scanf("%d", &opcao) != 1) {
            // limpar buffer e continuar
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Opcao invalida!\n");
            continue;
        }
        
        switch(opcao) {
            case 1:
                if (qtd_alunos == dim_alunos) {
                    alunos = realoca_vetor_alunos(alunos, &dim_alunos);
                }
                cadastra_aluno(alunos, qtd_alunos);
                qtd_alunos++;
                break;

            case 2:
                if (qtd_disciplinas == dim_disciplinas) {
                    disciplinas = realoca_vetor_disciplinas(disciplinas, &dim_disciplinas);
                }
                cadastra_disciplina(disciplinas, qtd_disciplinas);
                qtd_disciplinas++;
                break;

            case 3:
                if (qtd_matriculas == dim_matriculas) {
                    matriculas = realoca_vetor_matriculas(matriculas, &dim_matriculas);
                }
                cadastra_matricula(matriculas, qtd_matriculas, alunos, qtd_alunos, disciplinas, qtd_disciplinas);
                qtd_matriculas++;
                break;
            case 4:
                if (qtd_compromissos == dim_compromissos) {
                    compromissos = realoca_vetor_compromissos(compromissos, &dim_compromissos);
                }
                cadastra_compromisso(compromissos, qtd_compromissos, alunos, qtd_alunos);
                qtd_compromissos++;
                break;
            case 5:
                printf("\nSubmenu de Compromissos\n");
                printf("a - De um aluno (ordenado por data e hora)\n");
                printf("b - De todos os alunos (ordenado por RA, data e hora)\n");
                printf("c - De uma data (ordenado por hora e RA)\n");
                printf("d - De todas as datas (ordenado por data, hora e RA)\n");
                printf("Opcao: ");
                {
                    char sub_opcao;
                    scanf(" %c", &sub_opcao);
                    switch(sub_opcao) {
                        case 'a':
                            relatorio_compromissos_aluno(compromissos, qtd_compromissos, alunos, qtd_alunos);
                            break;
                        case 'b':
                            relatorio_compromissos_todos(compromissos, qtd_compromissos);
                            break;
                        case 'c':
                            relatorio_compromissos_data(compromissos, qtd_compromissos);
                            break;
                        case 'd':
                            relatorio_compromissos_todas_datas(compromissos, qtd_compromissos);
                            break;
                        default:
                            printf("Opcao invalida!\n");
                    }
                }
                break;
            case 6:
                relatorio_dados_aluno(alunos, qtd_alunos, matriculas, qtd_matriculas, disciplinas, qtd_disciplinas);
                break;
            case 7:
                relatorio_dados_todos_alunos(alunos, qtd_alunos);
                break;
            case 8:
                printf("Saindo do sistema...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 8);
    // Liberar memória alocada
    free(alunos);
    free(disciplinas);
    free(matriculas);
    free(compromissos);
    return 0;
}

// Implementação das funções de alocação e realocação
td_aluno* aloca_vetor_alunos(int *dimensao) {
    td_aluno *vetor = (td_aluno*) malloc(*dimensao * sizeof(td_aluno));
    if (vetor == NULL) {
        printf("Erro ao alocar memoria para vetor de alunos!\n");
        exit(1);
    }
    return vetor;
}

td_aluno* realoca_vetor_alunos(td_aluno *vetor, int *dimensao) {
    *dimensao += 10;
    td_aluno *novo_vetor = (td_aluno*) realloc(vetor, *dimensao * sizeof(td_aluno));
    if (novo_vetor == NULL) {
        printf("Erro ao realocar memoria para vetor de alunos!\n");
        exit(1);
    }
    return novo_vetor;
}

td_disciplina* aloca_vetor_disciplinas(int *dimensao) {
    td_disciplina *vetor = (td_disciplina*) malloc(*dimensao * sizeof(td_disciplina));
    if (vetor == NULL) {
        printf("Erro ao alocar memoria para vetor de disciplinas!\n");
        exit(1);
    }
    return vetor;
}

td_disciplina* realoca_vetor_disciplinas(td_disciplina *vetor, int *dimensao) {
    *dimensao += 5;
    td_disciplina *novo_vetor = (td_disciplina*) realloc(vetor, *dimensao * sizeof(td_disciplina));
    if (novo_vetor == NULL) {
        printf("Erro ao realocar memoria para vetor de disciplinas!\n");
        exit(1);
    }
    return novo_vetor;
}

td_matricula* aloca_vetor_matriculas(int *dimensao) {
    td_matricula *vetor = (td_matricula*) malloc(*dimensao * sizeof(td_matricula));
    if (vetor == NULL) {
        printf("Erro ao alocar memoria para vetor de matriculas!\n");
        exit(1);
    }
    return vetor;
}

td_matricula* realoca_vetor_matriculas(td_matricula *vetor, int *dimensao) {
    *dimensao += 10;
    td_matricula *novo_vetor = (td_matricula*) realloc(vetor, *dimensao * sizeof(td_matricula));
    if (novo_vetor == NULL) {
        printf("Erro ao realocar memoria para vetor de matriculas!\n");
        exit(1);
    }
    return novo_vetor;
}

td_compromisso* aloca_vetor_compromissos(int *dimensao) {
    td_compromisso *vetor = (td_compromisso*) malloc(*dimensao * sizeof(td_compromisso));
    if (vetor == NULL) {
        printf("Erro ao alocar memoria para vetor de compromissos!\n");
        exit(1);
    }
    return vetor;
}

td_compromisso* realoca_vetor_compromissos(td_compromisso *vetor, int *dimensao) {
    *dimensao += 5;
    td_compromisso *novo_vetor = (td_compromisso*) realloc(vetor, *dimensao * sizeof(td_compromisso));
    if (novo_vetor == NULL) {
        printf("Erro ao realocar memoria para vetor de compromissos!\n");
        exit(1);
    }
    return novo_vetor;
}

// Funções de cadastro
void cadastra_aluno(td_aluno vetor[], int posicao) {
    int ra;
    int i; // CORREÇÃO: Declarado fora do for
    
    printf("\nCadastro de Aluno\n");
    printf("RA(apenas os numeros): ");
    if (scanf("%d", &ra) != 1) {
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        printf("RA invalido.\n");
        return;
    }
    // Verifica duplicidade de RA entre os já cadastrados (0..posicao-1)
    for (i = 0; i < posicao; i++) {
        if (vetor[i].ra == ra) {
            printf("RA ja cadastrado! Operacao cancelada.\n");
            return;
        }
    }
    vetor[posicao].ra = ra;
    printf("Nome: ");
    scanf(" %[^\n]", vetor[posicao].nome);
    do {
        printf("Email: ");
        scanf(" %s", vetor[posicao].email);
        if (!verifica_email(vetor[posicao].email)) {
            printf("Email invalido. Tente novamente.\n");
        }
    } while (!verifica_email(vetor[posicao].email));

    printf("Aluno cadastrado com sucesso!\n");
}

void cadastra_disciplina(td_disciplina vetor[], int posicao) {
    int codigo;
    int i; // CORREÇÃO: Declarado fora do for

    printf("\nCadastro de Disciplina\n");
    printf("Codigo: ");
    if (scanf("%d", &codigo) != 1) {
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        printf("Codigo invalido.\n");
        return;
    }
    // Verificar duplicidade
    for (i = 0; i < posicao; i++) {
        if (vetor[i].codigo_dis == codigo) {
            printf("Codigo de disciplina ja cadastrado! Operacao cancelada.\n");
            return;
        }
    }
    vetor[posicao].codigo_dis = codigo;
    printf("Nome da disciplina: ");
    scanf(" %[^\n]", vetor[posicao].disciplina);
    printf("Disciplina cadastrada com sucesso!\n");
}

void cadastra_matricula(td_matricula vetor[], int posicao, td_aluno alunos[], int tam_alunos, td_disciplina disciplinas[], int tam_disciplinas) {
    int ra, codigo, pos_aluno = -1, pos_disciplina = -1;
    int i; // CORREÇÃO: Declarado fora do for

    printf("\nCadastro de Matricula\n");
    
    // Verificação do aluno
    do {
        printf("RA do aluno: ");
        if (scanf("%d", &ra) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
            printf("RA invalido.\n");
            return;
        }
        pos_aluno = encontra_aluno(alunos, tam_alunos, ra);

        if (pos_aluno == -1) {
            printf("Aluno nao encontrado! Deseja tentar novamente? (1-Sim / 0-Nao): ");
            int opcao;
            if (scanf("%d", &opcao) != 1) return;
            if (!opcao) return;
        } else {
            printf("Aluno: %s\n", alunos[pos_aluno].nome);
        }
    } while (pos_aluno == -1);
    
    // Verificação da disciplina
    do {
        printf("Codigo da disciplina: ");
        if (scanf("%d", &codigo) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Codigo invalido.\n");
            return;
        }
        pos_disciplina = encontra_disciplina(disciplinas, tam_disciplinas, codigo);
        
        if (pos_disciplina == -1) {
            printf("Disciplina nao encontrada! Deseja tentar novamente? (1-Sim / 0-Nao): ");
            int opcao;
            if (scanf("%d", &opcao) != 1) return;
            if (!opcao) return;
        } else {
            printf("Disciplina: %s\n", disciplinas[pos_disciplina].disciplina);
        }
    } while (pos_disciplina == -1);

    vetor[posicao].ra = ra;
    vetor[posicao].codigo_dis = codigo;

    // Data de matrícula
    do {
        le_data(&vetor[posicao].data_matricula);
    } while (!verifica_data(&vetor[posicao].data_matricula));
    
    // Notas
    for (i = 0; i < 4; i++) {
        printf("Nota %d: ", i+1);
        if (scanf("%f", &vetor[posicao].notas[i]) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Nota invalida. Definindo 0.\n");
            vetor[posicao].notas[i] = 0.0f;
        }
    }
    
    printf("Matricula cadastrada com sucesso!\n");
}

int verifica_data(td_data *data) {
    int dias_no_mes;

    // Verificar se o mês é válido
    if (data->mes < 1 || data->mes > 12) {
        printf("Mes invalido! Deve estar entre 1 e 12.\n");
        return 0;
    }
    
    // Verificar se o dia é válido
    if (data->mes == 2) {
        // Verificar se é bissexto
        if ((data->ano % 4 == 0 && data->ano % 100 != 0) || (data->ano % 400 == 0)) {
            dias_no_mes = 29;
        } else {
            dias_no_mes = 28;
        }
    } else if (data->mes == 4 || data->mes == 6 || data->mes == 9 || data->mes == 11) {
        dias_no_mes = 30;
    } else {
        dias_no_mes = 31;
    }
    
    if (data->dia < 1 || data->dia > dias_no_mes) {
        printf("Dia invalido para o mes %d! Deve estar entre 1 e %d.\n", data->mes, dias_no_mes);
        return 0;
    }
    
    // Verifica se o ano é válido (assumindo que não aceitamos anos antes de 1900)
    if (data->ano < 1900) {
        printf("Ano invalido! Deve ser maior ou igual a 1900.\n");
        return 0;
    }
    
    return 1;
}

int verifica_horario(td_hora *hora) {
    if (hora->hora < 0 || hora->hora > 23) {
        printf("Hora invalida! Deve estar entre 0 e 23.\n");
        return 0;
    }
    
    if (hora->min < 0 || hora->min > 59) {
        printf("Minuto invalido! Deve estar entre 0 e 59.\n");
        return 0;
    }
    
    return 1;
}

void cadastra_compromisso(td_compromisso vetor[], int posicao, td_aluno alunos[], int tam_alunos) {
    int ra, pos_aluno = -1;
    td_data data;
    td_hora hora;

    printf("\nCadastro de Compromisso\n");
    
    // Verificação do aluno
    do {
        printf("RA do aluno: ");
        if (scanf("%d", &ra) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
            printf("RA invalido.\n");
            return;
        }
        pos_aluno = encontra_aluno(alunos, tam_alunos, ra);
        
        if (pos_aluno == -1) {
            printf("Aluno nao encontrado! Deseja tentar novamente? (1-Sim / 0-Nao): ");
            int opcao;
            if (scanf("%d", &opcao) != 1) return;
            if (!opcao) return;
        } else {
            printf("Aluno: %s\n", alunos[pos_aluno].nome);
            vetor[posicao].aluno = alunos[pos_aluno];
        }
    } while (pos_aluno == -1);
    
    // Data do compromisso
    do {
        le_data(&data);
    } while (!verifica_data(&data));

    vetor[posicao].data = data;
    
    // Verificar se já existem 2 compromissos nessa data
    if (!procura_data(vetor, posicao, &data, ra)) {      
        printf("O aluno ja possui dois compromissos nesta data!\n");
        return;
    }
    
    // Horário do compromisso
    do {
        le_horario(&hora);
    } while (!verifica_horario(&hora));
    
    // Verificar se há conflito de horário
    if (!procura_horario(vetor, posicao, &hora, &data, ra)) {
        printf("Conflito de horario! O aluno ja possui um compromisso neste horario.\n");
        return;
    }
    
    vetor[posicao].horario = hora;
    
    // Descrição do compromisso
    printf("Descricao: ");
    scanf(" %[^\n]", vetor[posicao].descricao);
    
    printf("Compromisso cadastrado com sucesso!\n");
}

// Funções de busca
int encontra_aluno(td_aluno *vetor, int dimensao, int codigo) {
    int i; // CORREÇÃO
    for (i = 0; i < dimensao; i++) {
        if (vetor[i].ra == codigo) {
            return i;
        }
    }
    return -1;
}

int encontra_disciplina(td_disciplina *vetor, int dimensao, int codigo) {
    int i; // CORREÇÃO
    for (i = 0; i < dimensao; i++) {
        if (vetor[i].codigo_dis == codigo) {
            return i;
        }
    }
    return -1;
}

int procura_data(td_compromisso *vetor, int dimensao, td_data *data, int ra) {
    int count = 0;
    int i; // CORREÇÃO
    for (i = 0; i < dimensao; i++) {
        if (vetor[i].aluno.ra == ra &&
            vetor[i].data.dia == data->dia &&
            vetor[i].data.mes == data->mes &&
            vetor[i].data.ano == data->ano) {
            count++;
            if (count >= 2) {
                return 0;
            }
        }
    }
    return 1;
}

int procura_horario(td_compromisso *vetor, int dimensao, td_hora *hora, td_data *data, int ra) {
    int i; // CORREÇÃO
    for (i = 0; i < dimensao; i++) {
        if (vetor[i].aluno.ra == ra &&
            vetor[i].data.dia == data->dia &&
            vetor[i].data.mes == data->mes &&
            vetor[i].data.ano == data->ano &&
            vetor[i].horario.hora == hora->hora &&
            vetor[i].horario.min == hora->min) {
            return 0;
        }
    }
    return 1;
}

// Funções auxiliares
int verifica_email(char email[]) {
    int len = strlen(email);
    int pos_arroba = -1;
    int count_arroba = 0;
    int tem_ponto_apos = 0;
    int i; // CORREÇÃO: Variável i declarada no início

    if (len < 3) return 0; // mínimo a@b
    
    // verificar caracteres e localizar @
    for (i = 0; i < len; i++) {
        char c = email[i];
        if (c == '@') {
            count_arroba++;
            pos_arroba = i;
        } else if (c == '.') {
            // ponto permitido (será validado depois)
            continue;
        } else if (isalnum((unsigned char)c) || c == '_' || c == '-' || c == '+') {
            continue;
        } else {
            return 0; // caractere inválido
        }
    }
    if (count_arroba != 1) return 0;
    if (pos_arroba == 0 || pos_arroba == len - 1) return 0; // @ no início ou fim
    
    // verificar pelo menos um '.' após o @
    for (i = pos_arroba + 1; i < len; i++) {
        if (email[i] == '.') {
            tem_ponto_apos = 1;
            break;
        }
    }
    if (!tem_ponto_apos) return 0;
    
    // evitar '..' consecutivos
    for (i = 0; i < len - 1; i++) {
        if (email[i] == '.' && email[i+1] == '.') return 0;
    }
    return 1;
}

void le_horario(td_hora *hora) {
    printf("Horario (hh:mm): ");
    if (scanf("%d:%d", &hora->hora, &hora->min) != 2) {
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        hora->hora = -1; hora->min = -1;
    }
}

void le_data(td_data *data) {
    printf("Data (dd/mm/aaaa): ");
    if (scanf("%d/%d/%d", &data->dia, &data->mes, &data->ano) != 3) {
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        data->dia = data->mes = data->ano = -1;
    }
}

// qsort comparadores
int compara_alunos_ra(const void *a, const void *b) {
    td_aluno *alunoA = (td_aluno *)a;
    td_aluno *alunoB = (td_aluno *)b;
    return (alunoA->ra - alunoB->ra);
}

int compara_compromissos_data_hora(const void *a, const void *b) {
    td_compromisso *compA = (td_compromisso *)a;
    td_compromisso *compB = (td_compromisso *)b;
    if (compA->data.ano != compB->data.ano) return compA->data.ano - compB->data.ano;
    if (compA->data.mes != compB->data.mes) return compA->data.mes - compB->data.mes;
    if (compA->data.dia != compB->data.dia) return compA->data.dia - compB->data.dia;
    if (compA->horario.hora != compB->horario.hora) return compA->horario.hora - compB->horario.hora;
    return compA->horario.min - compB->horario.min;
}

int compara_compromissos_ra_data_hora(const void *a, const void *b) {
    td_compromisso *compA = (td_compromisso *)a;
    td_compromisso *compB = (td_compromisso *)b;
    if (compA->aluno.ra != compB->aluno.ra) return compA->aluno.ra - compB->aluno.ra;
    return compara_compromissos_data_hora(a, b);
}

int compara_compromissos_hora_ra(const void *a, const void *b) {
    td_compromisso *compA = (td_compromisso *)a;
    td_compromisso *compB = (td_compromisso *)b;
    if (compA->horario.hora != compB->horario.hora) return compA->horario.hora - compB->horario.hora;
    if (compA->horario.min != compB->horario.min) return compA->horario.min - compB->horario.min;
    return compA->aluno.ra - compB->aluno.ra;
}

int compara_compromissos_data_hora_ra(const void *a, const void *b) {
    int cmp = compara_compromissos_data_hora(a, b);
    if (cmp != 0) return cmp;
    td_compromisso *compA = (td_compromisso *)a;
    td_compromisso *compB = (td_compromisso *)b;
    return compA->aluno.ra - compB->aluno.ra;
}

// Relatórios
void relatorio_compromissos_aluno(td_compromisso vetor[], int dimensao, td_aluno alunos[], int tam_alunos) {
    int ra, pos_aluno = -1;
    // Filtra compromissos do aluno
    td_compromisso compromissos_aluno[100];
    int qtd = 0;
    int i; // CORREÇÃO
    
    // Verificação do aluno
    do {
        printf("RA do aluno: ");
        if (scanf("%d", &ra) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
            printf("RA invalido.\n");
            return;
        }
        pos_aluno = encontra_aluno(alunos, tam_alunos, ra);
        
        if (pos_aluno == -1) {
            printf("Aluno nao encontrado!\n");
            return;
        }
    } while (pos_aluno == -1);
    
    for (i = 0; i < dimensao; i++) {
        if (vetor[i].aluno.ra == ra) {
            compromissos_aluno[qtd++] = vetor[i];
        }
    }
    
    if (qtd == 0) {
        printf("O aluno nao possui compromissos cadastrados.\n");
        return;
    }
    
    // ordena por data e hora
    qsort(compromissos_aluno, qtd, sizeof(td_compromisso), compara_compromissos_data_hora);
    
    // imprime relatório
    printf("\nCompromissos do aluno %s (RA: %d):\n", alunos[pos_aluno].nome, ra);
    printf("Data        Hora  Descricao\n");

    for (i = 0; i < qtd; i++) {
        printf("%02d/%02d/%04d %02d:%02d %s\n", 
               compromissos_aluno[i].data.dia, compromissos_aluno[i].data.mes, compromissos_aluno[i].data.ano,
               compromissos_aluno[i].horario.hora, compromissos_aluno[i].horario.min,
               compromissos_aluno[i].descricao);
    }
}

void relatorio_compromissos_todos(td_compromisso vetor[], int dimensao) {
    int i; // CORREÇÃO
    if (dimensao == 0) {
        printf("Nao ha compromissos cadastrados.\n");
        return;
    }
    // Ordena por RA, data e hora
    qsort(vetor, dimensao, sizeof(td_compromisso), compara_compromissos_ra_data_hora);
    // Imprime relatório
    printf("\nTodos os compromissos (ordenados por RA, data e hora):\n");
    printf("RA      Data        Hora  Aluno                 Descricao\n");
   
    for (i = 0; i < dimensao; i++) {
        printf("%-7d %02d/%02d/%04d %02d:%02d %-20s %s\n", 
              vetor[i].aluno.ra,
              vetor[i].data.dia, vetor[i].data.mes, vetor[i].data.ano,
              vetor[i].horario.hora, vetor[i].horario.min,
              vetor[i].aluno.nome,
              vetor[i].descricao);
    }
}

void relatorio_compromissos_data(td_compromisso vetor[], int dimensao) {
    td_data data;
    td_compromisso compromissos_data[100];
    int qtd = 0;
    int i; // CORREÇÃO

    do {
        le_data(&data);
    } while (!verifica_data(&data));

    // Filtra compromissos da data
    for (i = 0; i < dimensao; i++) {
        if (vetor[i].data.dia == data.dia && vetor[i].data.mes == data.mes && vetor[i].data.ano == data.ano) {
            compromissos_data[qtd++] = vetor[i];
        }
    }
    
    if (qtd == 0) {
        printf("Nao ha compromissos cadastrados para esta data.\n");
        return;
    }
    
    // ordena por hora e ra
    qsort(compromissos_data, qtd, sizeof(td_compromisso), compara_compromissos_hora_ra);
    // imprime relatório
    printf("\nCompromissos do dia %02d/%02d/%04d (ordenados por hora e RA):\n", data.dia, data.mes, data.ano);
    printf("Hora  RA      Aluno                 Descricao\n");

    for (i = 0; i < qtd; i++) {
        printf("%02d:%02d %-7d %-20s %s\n", 
            compromissos_data[i].horario.hora, compromissos_data[i].horario.min,
            compromissos_data[i].aluno.ra,
            compromissos_data[i].aluno.nome,
            compromissos_data[i].descricao);
    }
}

void relatorio_compromissos_todas_datas(td_compromisso vetor[], int dimensao) {
    int i; // CORREÇÃO
    if (dimensao == 0) {
        printf("Nao ha compromissos cadastrados.\n");
        return;
    }
    // ordena por data, hora e RA
    qsort(vetor, dimensao, sizeof(td_compromisso), compara_compromissos_data_hora_ra);
    // imprime relatório
    printf("\nTodos os compromissos (ordenados por data, hora e RA):\n");
    printf("Data        Hora  RA      Aluno                 Descricao\n");

    for (i = 0; i < dimensao; i++) {
        printf("%02d/%02d/%04d %02d:%02d %-7d %-20s %s\n", 
               vetor[i].data.dia, vetor[i].data.mes, vetor[i].data.ano,
               vetor[i].horario.hora, vetor[i].horario.min,
               vetor[i].aluno.ra,
               vetor[i].aluno.nome,
               vetor[i].descricao);
    }
}

void relatorio_dados_aluno(td_aluno vetor[], int dimensao, td_matricula matriculas[], int tam_matriculas, td_disciplina disciplinas[], int tam_disciplinas) {
    int ra, pos_aluno = -1;
    int i; // CORREÇÃO
    int tem_matriculas = 0;

    // verificação do aluno
    do {
        printf("RA do aluno: ");
        if (scanf("%d", &ra) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
            printf("RA invalido.\n");
            return;
        }
        pos_aluno = encontra_aluno(vetor, dimensao, ra);

        if (pos_aluno == -1) {
            printf("Aluno nao encontrado!\n");
            return;
        }
    } while (pos_aluno == -1);
    
    // imprime dados do aluno
    printf("\nDados do aluno:\n");
    printf("RA: %d\n", vetor[pos_aluno].ra);
    printf("Nome: %s\n", vetor[pos_aluno].nome);
    printf("Email: %s\n", vetor[pos_aluno].email);
    
    // busca matrículas do aluno
    printf("\nMatriculas:\n");
    printf("Cod. Disciplina  Nome Disciplina          Notas\n");
    
    for (i = 0; i < tam_matriculas; i++) {
        if (matriculas[i].ra == ra) {
            tem_matriculas = 1;
            // buscar nome da disciplina
            int pos_disciplina = encontra_disciplina(disciplinas, tam_disciplinas, matriculas[i].codigo_dis);
            char nome_disciplina[100] = "Desconhecida";
            if (pos_disciplina != -1) {
                strcpy(nome_disciplina, disciplinas[pos_disciplina].disciplina);
            }
            // Imprimir os dados da matrícula
            printf("%-14d %-24s %.1f, %.1f, %.1f, %.1f\n",
                   matriculas[i].codigo_dis,
                   nome_disciplina,
                   matriculas[i].notas[0],
                   matriculas[i].notas[1],
                   matriculas[i].notas[2],
                   matriculas[i].notas[3]);
        }
    }
    if (!tem_matriculas) {
        printf("O aluno nao possui matriculas cadastradas.\n");
    }
}

void relatorio_dados_todos_alunos(td_aluno vetor[], int dimensao) {
    int i; // CORREÇÃO
    if (dimensao == 0) {
        printf("Nao ha alunos cadastrados.\n");
        return;
    }
    qsort(vetor, dimensao, sizeof(td_aluno), compara_alunos_ra);// ordena os alunos por ra
    printf("\nLista de todos os alunos (ordenados por RA):\n");
    printf("RA      Nome                     Email\n");
    for (i = 0; i < dimensao; i++) {
        printf("%-7d %-25s %s\n", 
               vetor[i].ra,
               vetor[i].nome,
               vetor[i].email);
    }
}

void imprime_vetor_de_alunos(td_aluno vetor[], int dimensao) {
    int i; // CORREÇÃO
    printf("\nLista de Alunos:\n");
    printf("RA      Nome                     Email\n");
    for (i = 0; i < dimensao; i++) {
        printf("%-7d %-25s %s\n", 
               vetor[i].ra,
               vetor[i].nome,
               vetor[i].email);
    }
}