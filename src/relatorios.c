#include "../include/relatorios.h"
#include "../include/utils.h"
#include <string.h>

void exibir_viatura_fp(viatura_t viatura, FILE *fp)
{
    fprintf(fp, "----------------------------------------\n");
    fprintf(fp, "Codigo.........: %hu\n", viatura.codigo);
    fprintf(fp, "Tipo...........: %s\n", viatura.tipo);
    fprintf(fp, "Fabricante.....: %s\n", viatura.fabricante);
    fprintf(fp, "Modelo.........: %s\n", viatura.modelo);
    fprintf(fp, "Ano fabricacao.: %hu\n", viatura.ano_fabricacao);
    fprintf(fp, "Valor aquisicao: R$ %.2f\n", viatura.valor_aquisicao);

    if (viatura.status)
    {
        fprintf(fp, "Status.........: ATIVA\n");
    }
    else
    {
        fprintf(fp, "Status.........: BAIXADA\n");
    }
}

void exibir_viatura(viatura_t viatura)
{
    exibir_viatura_fp(viatura, stdout);
}

void listar_todas_viaturas(controle_lista_viaturas_t *lista)
{
    no_viatura_t *no = lista->primeiro;

    if (no == NULL)
    {
        printf("Nenhuma viatura cadastrada.\n");
        return;
    }

    while (no != NULL)
    {
        exibir_viatura(no->viatura);
        no = no->prox;
    }
}

void listar_viaturas_ativas(controle_lista_viaturas_t *lista)
{
    no_viatura_t *no = lista->primeiro;
    int encontrou = 0;

    while (no != NULL)
    {
        if (no->viatura.status)
        {
            exibir_viatura(no->viatura);
            encontrou = 1;
        }
        no = no->prox;
    }

    if (encontrou == 0)
    {
        printf("Nenhuma viatura ativa encontrada.\n");
    }
}

void listar_viaturas_por_modelo(controle_lista_viaturas_t *lista, char *modelo)
{
    no_viatura_t *no = lista->primeiro;
    int encontrou = 0;
    string modelo_busca;

    strcpy(modelo_busca, modelo);
    formatar_maiuscula(modelo_busca);

    while (no != NULL)
    {
        if (strcmp(no->viatura.modelo, modelo_busca) == 0)
        {
            exibir_viatura(no->viatura);
            encontrou = 1;
        }
        no = no->prox;
    }

    if (encontrou == 0)
    {
        printf("Nenhuma viatura encontrada para o modelo \"%s\".\n", modelo_busca);
    }
}

void exibir_ocorrencia_fp(ocorrencia_t ocorrencia, FILE *fp)
{
    fprintf(fp, "----------------------------------------\n");
    fprintf(fp, "Codigo...........: %hu\n", ocorrencia.codigo);
    fprintf(fp, "Tipo.............: %s\n", ocorrencia.tipo);
    fprintf(fp, "Data.............: %02hhu/%02hhu/%04hu\n",
            ocorrencia.data.dia, ocorrencia.data.mes, ocorrencia.data.ano);
    fprintf(fp, "Registrante......: %s\n", ocorrencia.nome_registrante);

    if (ocorrencia.status)
    {
        fprintf(fp, "Status...........: ATENDIDA\n");
        fprintf(fp, "Viatura responsav: %hu\n", ocorrencia.codigo_viatura);
    }
    else
    {
        fprintf(fp, "Status...........: PENDENTE\n");
        fprintf(fp, "Viatura responsav: N/A\n");
    }
}

void exibir_ocorrencia(ocorrencia_t ocorrencia)
{
    exibir_ocorrencia_fp(ocorrencia, stdout);
}

void listar_todas_ocorrencias(controle_lista_ocorrencias_t *lista)
{
    no_ocorrencia_t *no = lista->primeiro;

    if (no == NULL)
    {
        printf("Nenhuma ocorrencia cadastrada.\n");
        return;
    }

    while (no != NULL)
    {
        exibir_ocorrencia(no->ocorrencia);
        no = no->prox;
    }
}

void listar_ocorrencias_atendidas(controle_lista_ocorrencias_t *lista)
{
    no_ocorrencia_t *no = lista->primeiro;
    int encontrou = 0;

    while (no != NULL)
    {
        if (no->ocorrencia.status)
        {
            exibir_ocorrencia(no->ocorrencia);
            encontrou = 1;
        }
        no = no->prox;
    }

    if (encontrou == 0)
    {
        printf("Nenhuma ocorrencia atendida encontrada.\n");
    }
}

void listar_ocorrencias_pendentes(controle_lista_ocorrencias_t *lista)
{
    no_ocorrencia_t *no = lista->primeiro;
    int encontrou = 0;

    while (no != NULL)
    {
        if (!no->ocorrencia.status)
        {
            exibir_ocorrencia(no->ocorrencia);
            encontrou = 1;
        }
        no = no->prox;
    }

    if (encontrou == 0)
    {
        printf("Nenhuma ocorrencia pendente encontrada.\n");
    }
}

void consultar_ocorrencias_por_tipo(controle_lista_ocorrencias_t *lista, char *tipo)
{
    no_ocorrencia_t *no = lista->primeiro;
    int encontrou = 0;
    string tipo_busca;

    strcpy(tipo_busca, tipo);
    formatar_maiuscula(tipo_busca);

    while (no != NULL)
    {
        if (strcmp(no->ocorrencia.tipo, tipo_busca) == 0)
        {
            exibir_ocorrencia(no->ocorrencia);
            encontrou = 1;
        }
        no = no->prox;
    }

    if (encontrou == 0)
    {
        printf("Nenhuma ocorrencia do tipo \"%s\" encontrada.\n", tipo_busca);
    }
}

void listar_ocorrencias_atendidas_por_viatura(controle_lista_ocorrencias_t *lista, uint16_t codigo_viatura)
{
    no_ocorrencia_t *no = lista->primeiro;
    int encontrou = 0;

    while (no != NULL)
    {
        if (no->ocorrencia.status && no->ocorrencia.codigo_viatura == codigo_viatura)
        {
            exibir_ocorrencia(no->ocorrencia);
            encontrou = 1;
        }
        no = no->prox;
    }

    if (encontrou == 0)
    {
        printf("Nenhuma ocorrencia atendida pela viatura %hu.\n", codigo_viatura);
    }
}

void listar_ocorrencias_atendidas_por_tipo(controle_lista_ocorrencias_t *lista, char *tipo)
{
    no_ocorrencia_t *no = lista->primeiro;
    int encontrou = 0;
    string tipo_busca;

    strcpy(tipo_busca, tipo);
    formatar_maiuscula(tipo_busca);

    while (no != NULL)
    {
        if (no->ocorrencia.status && strcmp(no->ocorrencia.tipo, tipo_busca) == 0)
        {
            exibir_ocorrencia(no->ocorrencia);
            encontrou = 1;
        }
        no = no->prox;
    }

    if (encontrou == 0)
    {
        printf("Nenhuma ocorrencia atendida do tipo \"%s\".\n", tipo_busca);
    }
}

void listar_ocorrencias_atend_data(controle_lista_ocorrencias_t *lista)
{
    uint16_t dia, mes, ano, dia_2, mes_2, ano_2;
    uint16_t encontrou = 0;
    no_ocorrencia_t *no = lista->primeiro;

    printf("Informe um intervalo de data:\n");
    printf("Data 1 (DD/MM/AAAA): ");
    scanf("%hu/%hu/%hu", &dia, &mes, &ano);
    getchar();

    printf("Data 2 (DD/MM/AAAA): ");
    scanf("%hu/%hu/%hu", &dia_2, &mes_2, &ano_2);
    getchar();

    while (no != NULL)
    {
        uint16_t d = no->ocorrencia.data.dia;
        uint16_t m = no->ocorrencia.data.mes;
        uint16_t a = no->ocorrencia.data.ano;

        uint16_t maior_ou_igual_inicio = (a > ano) || (a == ano && m > mes) || (a == ano && m == mes && d >= dia);
        uint16_t menor_ou_igual_fim = (a < ano_2) || (a == ano_2 && m < mes_2) || (a == ano_2 && m == mes_2 && d <= dia_2);

        if (no->ocorrencia.status && maior_ou_igual_inicio && menor_ou_igual_fim)
        {
            if (encontrou == 0)
            {
                printf("\nOcorrencias atendidas do intervalo de %hu/%hu/%hu a %hu/%hu/%hu:\n\n",
                       dia, mes, ano, dia_2, mes_2, ano_2);
            }
            exibir_ocorrencia(no->ocorrencia);
            encontrou++;
        }

        no = no->prox;
    }

    if (encontrou == 0)
    {
        printf("\nNenhuma ocorrencia atendida do intervalo de %hu/%hu/%hu a %hu/%hu/%hu foi encontrada.\n\n",
               dia, mes, ano, dia_2, mes_2, ano_2);
    }
}