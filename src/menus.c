#include "../include/menus.h"
#include <stdio.h>

int menu_principal()
{
    int opc_geral;

    printf("====================\n");
    printf(" GERENCIAMENTO \033[32mPM\033[31mSC\033[0m\n");
    printf("====================\n");
    printf("1. Cadastro de viaturas\n");
    printf("2. Cadastro de ocorrências\n");
    printf("3. Atendimento de ocorrências\n");
    printf("0. Sair do programa\n");
    printf("Digite a operação desejada: ");
    scanf("%i", &opc_geral);
    getchar();
    printf("\n");

    return opc_geral;
}

int menu_viaturas(void)
{
    int opc;

    
    printf("======================\n");
    printf(" CADASTRO DE VIATURAS \n");
    printf("======================\n");
    printf("1. Incluir nova viatura\n");
    printf("2. Listar todas as viaturas\n");
    printf("3. Listar viaturas ativas\n");
    printf("4. Listar viaturas por modelo\n");
    printf("5. Dar baixa em uma viatura\n");
    printf("6. Consultar viatura pelo código\n");
    printf("7. Excluir viatura\n");
    printf("8. Exportação de dados\n");
    printf("0. Voltar ao menu principal\n");
    printf("Selecione a operação desejada: ");
    scanf("%i", &opc);
    getchar();

    printf("\n");

    return opc;
}

int menu_ocorrencias(void)
{
    int opc;

    
    printf("=========================\n");
    printf(" CADASTRO DE OCORRÊNCIAS \n");
    printf("=========================\n");
    printf("1. Incluir nova ocorrência\n");
    printf("2. Listar todas as ocorrências\n");
    printf("3. Listar ocorrências atendidas\n");
    printf("4. Listar ocorrências pendentes\n");
    printf("5. Consultar ocorrência por código\n");
    printf("6. Consultar ocorrência por tipo\n");
    printf("7. Excluir ocorrência\n");
    printf("8. Exportação de dados\n");
    printf("0. Voltar ao menu principal\n");
    printf("Selecione a operação desejada: ");
    scanf("%i", &opc);
    getchar();

    printf("\n");

    return opc;
}

int menu_atendimento(void)
{
     int opc;

    
    printf("============================\n");
    printf(" ATENDIMENTO DE OCORRÊNCIAS \n");
    printf("============================\n");
    printf("1. Atender uma ocorrência pendente\n");
    printf("2. Listar ocorrências atendidas por uma determinada viatura\n");
    printf("3. Listar ocorrências atendidas por tipo\n");
    printf("4. Listar ocorrências atendidas por intervalo de data\n");
    printf("5. Exportação de dados\n");
    printf("0. Voltar ao menu principal\n");
    printf("Selecione a operação desejada: ");
    scanf("%i", &opc);
    getchar();

    printf("\n");

    return opc;
}

int menu_exportacao_dados()
{
    int opc;

    printf("=====================\n");
    printf(" EXPORTAÇÃO DE DADOS \n");
    printf("=====================\n");
    printf("1. Exportar para .txt\n");
    printf("2. Exportar para .csv\n");
    printf("3. Exportar para .html\n");
    printf("0. Voltar ao menu principal\n");
    printf("Selecione a operação desejada: ");
    scanf("%i", &opc);
    getchar();

    printf("\n");

    return opc;
}