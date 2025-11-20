#include <stdio.h>
#include <string.h>

struct Industria {
    char nomeResponsavel[50];
    char nomeEmpresa[50];
    char cnpj[20];
    char razaoSocial[100];
    char nomeFantasia[100];
    char telefone[20];
    char enderecoRua[100];
    int enderecoNumero;
    char enderecoBairro[50];
    char enderecoCidade[50];
    char enderecoEstado[3];
    char cep[10];
    char email[50];
    char dataAbertura[11];
};

struct DadosMensais {
    int mes;
    int ano;
    float quantidadeResiduos;
    float custoEstimado;
};


int realizarLogin() {
    char usuario[50], senha[50];
    char usuarioCorreto[] = "admin";
    char senhaCorreta[] = "12345";

    printf("Usuário: ");
    scanf("%s", usuario);
    printf("Senha: ");
    scanf("%s", senha);

    if (strcmp(usuario, usuarioCorreto) == 0 && strcmp(senha, senhaCorreta) == 0) {
        printf("Login realizado com sucesso!\n");
        return 1;
    } else {
        printf("Usuário ou senha incorretos.\n");
        return 0;
    }
}


void cadastrarIndustria(struct Industria *industria) {
    printf("Nome do responsável: ");
    scanf(" %[^\n]", industria->nomeResponsavel);
    printf("Nome da empresa: ");
    scanf(" %[^\n]", industria->nomeEmpresa);
    printf("CNPJ: ");
    scanf(" %[^\n]", industria->cnpj);
    printf("Razão social: ");
    scanf(" %[^\n]", industria->razaoSocial);
    printf("Nome fantasia: ");
    scanf(" %[^\n]", industria->nomeFantasia);
    printf("Telefone: ");
    scanf(" %[^\n]", industria->telefone);
    printf("Endereço (Rua): ");
    scanf(" %[^\n]", industria->enderecoRua);
    printf("Número: ");
    scanf("%d", &industria->enderecoNumero);
    printf("Bairro: ");
    scanf(" %[^\n]", industria->enderecoBairro);
    printf("Cidade: ");
    scanf(" %[^\n]", industria->enderecoCidade);
    printf("Estado: ");
    scanf(" %[^\n]", industria->enderecoEstado);
    printf("CEP: ");
    scanf(" %[^\n]", industria->cep);
    printf("E-mail: ");
    scanf(" %[^\n]", industria->email);
    printf("Data de abertura (DD/MM/AAAA): ");
    scanf(" %[^\n]", industria->dataAbertura);

    printf("\nCadastro realizado com sucesso!\n");
}


void atualizarDadosMensais(struct DadosMensais *dados, float *totalResiduosSemestral, float *totalGastosSemestral, struct DadosMensais historico[], int *contador) {
    printf("Mês (1-12): ");
    scanf("%d", &dados->mes);
    printf("Ano: ");
    scanf("%d", &dados->ano);
    printf("Quantidade de resíduos tratados (em toneladas): ");
    scanf("%f", &dados->quantidadeResiduos);
    printf("Custo estimado do tratamento (em moeda local): ");
    scanf("%f", &dados->custoEstimado);


    if (dados->mes <= 6) {
        *totalResiduosSemestral += dados->quantidadeResiduos;
        *totalGastosSemestral += dados->custoEstimado;
    }


    historico[*contador] = *dados;
    (*contador)++;

    printf("Dados mensais atualizados com sucesso!\n");
    printf("Total de insumos tratados no semestre até agora: %.2f toneladas\n", *totalResiduosSemestral);
    printf("Total de gastos no semestre até agora: %.2f\n", *totalGastosSemestral);
}


void exibirDadosDetalhados(struct DadosMensais historico[], int contador) {
    printf("\n--- Dados Detalhados ---\n");
    for (int i = 0; i < contador; i++) {
        printf("Mês: %d/%d\n", historico[i].mes, historico[i].ano);
        printf("  Quantidade de resíduos: %.2f toneladas\n", historico[i].quantidadeResiduos);
        printf("  Custo estimado: %.2f\n", historico[i].custoEstimado);
    }
    printf("------------------------\n");
}

int main() {
    struct Industria novaIndustria;
    struct DadosMensais dadosMensais;
    struct DadosMensais historico[12];
    int contador = 0;
    int opcao;
    float totalResiduosSemestral = 0.0;
    float totalGastosSemestral = 0.0;

    if (realizarLogin()) {
        cadastrarIndustria(&novaIndustria);

        while (1) {
            printf("\nEscolha uma opção:\n");
            printf("1. Atualizar dados mensais\n");
            printf("2. Exibir dados detalhados\n");
            printf("3. Sair\n");
            printf("Opção: ");
            scanf("%d", &opcao);

            switch (opcao) {
                case 1:
                    atualizarDadosMensais(&dadosMensais, &totalResiduosSemestral, &totalGastosSemestral, historico, &contador);
                    break;
                case 2:
                    exibirDadosDetalhados(historico, contador);
                    break;
                case 3:
                    printf("Saindo do sistema.\n");
                    return 0;
                default:
                    printf("Opção inválida. Tente novamente.\n");
            }
        }
    } else {
        printf("Acesso negado.\n");
    }

    return 0;
}
