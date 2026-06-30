#include <stdio.h>
#include <string.h>




typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct{
    char login[10];
    char senha[31];
} Usuario;

typedef struct{
    int matricula;
    char nome_completo[100];
    char curso[100];
    int periodo;
    char situacao[10];
    Data data_nascimento;
    Data data_cadastro;
} Aluno;


FILE *usuarios;
FILE *alunos;

int abrir_arquivo(char arquivo[10], char modo[4]) {
    if(strcmp(arquivo, "usuarios")==0) {
        usuarios = fopen("usuarios.txt", modo);
        if(usuarios==NULL) return 0;
        else return 1;
    }
    if(strcmp(arquivo, "alunos")==0) {
        alunos = fopen("alunos.txt", modo);
        if(alunos==NULL) return 0;
        else return 1;
    }
    return 0;
}
int ja_existe(int matricula) {
    Aluno sla;
    alunos = fopen("alunos.txt", "rb");

    while(fread(&sla, sizeof(Aluno), 1, alunos)==1) {
        if(sla.matricula==matricula) return 1;
    }
    return 0;

    
}

void inserir_aluno() {
    Aluno aluno;
    printf("\n\n///INSERIR ALUNO///\n\n");

    printf("Digite a matrícula: ");
    scanf("%d", &aluno.matricula);
    printf("\n");

    if(ja_existe(aluno.matricula)) {
        printf("Já existe um aluno com essa matrícula!");
        return;
    }
    
    printf("Digite o nome completo: ");
    scanf(" %[^\n]s", aluno.nome_completo);
    printf("\n");

    printf("Digite o curso: ");
    scanf(" %[^\n]s", aluno.curso);
    printf("\n");

    printf("Digite o período: ");
    scanf(" %d", &aluno.periodo);
    printf("\n");

    strcpy(aluno.situacao, "Ativo");

    printf("Digite o dia, mês e ano de nascimento do aluno: ");
    scanf(" %d %d %d", &aluno.data_nascimento.dia, &aluno.data_nascimento.mes, &aluno.data_nascimento.ano);
    printf("\n");

    printf("Digite o dia, mês e ano do cadastro: ");
    scanf(" %d %d %d", &aluno.data_cadastro.dia, &aluno.data_cadastro.mes, &aluno.data_cadastro.ano);
    printf("\n");

    if(abrir_arquivo("alunos", "ab")!=1) {
        printf("Erro ao abrir arquivo!");
        return;
    }

    fwrite(&aluno, sizeof(aluno), 1, alunos);
    if(fclose(alunos)!=0) printf("Erro ao cadastrar aluno");
    else printf("Aluno cadastrado com sucesso!");
}



void editar_aluno() {
    int matricula;
    printf("Digite a matrícula: ");
    scanf(" %d", &matricula);
    Aluno aluno;
    if(abrir_arquivo("alunos", "rb+")!=1) {
        printf("Erro ao abrir arquivo!");
        return;
    }


    int encontrou = 0;

    while(fread(&aluno, sizeof(Aluno), 1, alunos)==1) {
        if(aluno.matricula==matricula) {
            encontrou = 1;
            char r;

            printf("\n///ALUNO ENCONTRADO///\n");


            printf("Matrícula: %d\n", aluno.matricula);
            printf("Editar matrícula? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Nova matricula: ");
                scanf(" %d", &aluno.matricula); 
            }

            printf("Nome Completo: %s\n", aluno.nome_completo);
            printf("Editar nome? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Novo nome: ");
                scanf(" %[^\n]s", aluno.nome_completo); 
            }


            printf("Curso: %s\n", aluno.curso);
            printf("Editar curso? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Novo curso: ");
                scanf(" %[^\n]s", aluno.curso); 
            }


            printf("Período: %d\n", aluno.periodo);
            printf("Editar período? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Novo período: ");
                scanf("%d", &aluno.periodo); 
            }

            printf("Situação: %s\n", aluno.situacao);
            printf("Editar situação? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Nova situação: ");
                scanf(" %[^\n]s", aluno.situacao); 
            }


            printf("Data de Nascimento:");
            printf("%d/", aluno.data_nascimento.dia);
            printf("%d/", aluno.data_nascimento.mes);
            printf("%d\n", aluno.data_nascimento.ano);

            printf("Editar data de nascimento? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Nova data de nascimento: \n");
                printf("Dia: ");
                scanf(" %d", &aluno.data_nascimento.dia);
                
                printf("Mês: ");
                scanf(" %d", &aluno.data_nascimento.mes);

                printf("Ano: ");
                scanf(" %d", &aluno.data_nascimento.ano);
            }
            

            printf("Data de Cadastro: ");
            printf("%d/", aluno.data_cadastro.dia);
            printf("%d/", aluno.data_cadastro.mes);
            printf("%d\n", aluno.data_cadastro.ano);

            printf("Editar data de cadastro? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Nova data de cadastro: \n");
                printf("Dia: ");
                scanf(" %d", &aluno.data_cadastro.dia);
                
                printf("Mês: ");
                scanf(" %d", &aluno.data_cadastro.mes);

                printf("Ano: ");
                scanf(" %d", &aluno.data_cadastro.ano);
            }

            fseek(alunos, -sizeof(Aluno), SEEK_CUR);

            fwrite(&aluno, sizeof(Aluno), 1, alunos);
            printf("Dados atualizados!");
            break;
        }
    }
    
    if(!encontrou) {
        printf("Aluno com a matrícula %d não encontrado", matricula);
    }
    if(fclose(alunos)!=0) printf("Erro ao fechar arquivo!");
}

void editar_k_esimo_aluno() {
    int k;
    printf("Digite a posição: ");
    scanf(" %d", &k);
    

    if (k <= 0) {
        printf("Posição inválida!\n");
        return;
    }

    if (abrir_arquivo("alunos", "rb+") != 1) {
        printf("Erro ao abrir arquivo\n");
        return;
    }

    Aluno aluno;

    fseek(alunos, (k-1) * sizeof(Aluno), SEEK_SET);

    
    if (fread(&aluno, sizeof(Aluno), 1, alunos) != 1) {
        printf("Não existe aluno na posição %d.\n", k);
        fclose(alunos);
        return;
    }

    
    char r;

            printf("\n///ALUNO ENCONTRADO///\n");


            printf("Matrícula: %d\n", aluno.matricula);
            printf("Editar matrícula? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Nova matricula: ");
                scanf(" %d", &aluno.matricula); 
            }

            printf("Nome Completo: %s\n", aluno.nome_completo);
            printf("Editar nome? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Novo nome: ");
                scanf(" %[^\n]s", aluno.nome_completo); 
            }


            printf("Curso: %s\n", aluno.curso);
            printf("Editar curso? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Novo curso: ");
                scanf(" %[^\n]s", aluno.curso); 
            }


            printf("Período: %d\n", aluno.periodo);
            printf("Editar período? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Novo período: ");
                scanf("%d", &aluno.periodo); 
            }

            printf("Situação: %s\n", aluno.situacao);
            printf("Editar situação? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Nova situação: ");
                scanf(" %[^\n]s", aluno.situacao); 
            }


            printf("Data de Nascimento:");
            printf("%d/", aluno.data_nascimento.dia);
            printf("%d/", aluno.data_nascimento.mes);
            printf("%d\n", aluno.data_nascimento.ano);

            printf("Editar data de nascimento? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Nova data de nascimento: \n");
                printf("Dia: ");
                scanf(" %d", &aluno.data_nascimento.dia);
                
                printf("Mês: ");
                scanf(" %d", &aluno.data_nascimento.mes);

                printf("Ano: ");
                scanf(" %d", &aluno.data_nascimento.ano);
            }
            

            printf("Data de Cadastro: ");
            printf("%d/", aluno.data_cadastro.dia);
            printf("%d/", aluno.data_cadastro.mes);
            printf("%d\n", aluno.data_cadastro.ano);

            printf("Editar data de cadastro? (s para sim, n para não) ");
            scanf(" %c", &r);
            if(r=='s') {
                printf("Nova data de cadastro: \n");
                printf("Dia: ");
                scanf(" %d", &aluno.data_cadastro.dia);
                
                printf("Mês: ");
                scanf(" %d", &aluno.data_cadastro.mes);

                printf("Ano: ");
                scanf(" %d", &aluno.data_cadastro.ano);
            }

            fseek(alunos, -sizeof(Aluno), SEEK_CUR);

            fwrite(&aluno, sizeof(Aluno), 1, alunos);
            printf("Dados atualizados!");

}

void listar_todos() {
    Aluno aluno;
    if(abrir_arquivo("alunos","rb")!=1) {
        printf("Erro ao abrir arquivo");
        return;
    }
    while(fread(&aluno, sizeof(Aluno), 1, alunos)==1) {
        printf("///////////////////////////////\n");
        printf("Matrícula: %d\n", aluno.matricula);
        printf("Nome: %s\n", aluno.nome_completo);
        printf("Curso: %s\n", aluno.curso);
        printf("Período: %d\n", aluno.periodo);
        printf("Situação: %s\n", aluno.situacao);

        printf("Data de Nascimento: ");
        printf("%d/",aluno.data_nascimento.dia);
        printf("%d/",aluno.data_nascimento.mes);
        printf("%d\n",aluno.data_nascimento.ano);


        printf("Data de Cadastro: ");
        printf("%d/",aluno.data_cadastro.dia);
        printf("%d/",aluno.data_cadastro.mes);
        printf("%d\n",aluno.data_cadastro.ano);
        printf("///////////////////////////////\n");
    }



}

void menu() {
    printf("\n\n/////MENU////\n\n");
    printf("1. Inserir novo aluno\n");
    printf("2. Editar aluno\n");
    printf("3. Editar o k-esimo aluno\n");
    printf("4. Remover aluno\n");
    printf("5. Listar todos os alunos\n");
    printf("6. Listar apenas os alunos ativos.\n");
    printf("7. Listar apenas os alunos inativos.\n");
    printf("8. Listar os alunos ordenados por matricula\n");
    printf("9. Listar os alunos ordenados por nome\n");
    printf("0. Sair do sistema\n");
    printf("Digite o número da opção que deseja: ");
    int op;
    scanf("%i", &op);
    while(op>9||op<0) {
        printf("Opção inválida! Digite Novamente: ");
        scanf(" %i", &op);
    }
    switch (op) {
        case 1: 
            inserir_aluno();
            break;
        case 2:
            editar_aluno();
            break;
        case 3:
            editar_k_esimo_aluno();
            break;
        case 5:
            listar_todos();
            break;
    }
    menu();
}
int main() {
    menu();
}