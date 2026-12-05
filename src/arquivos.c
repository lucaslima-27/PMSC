#include "../include/arquivos.h"
#include "../include/conf.h"
#include "../include/listas.h"
#include "../include/relatorios.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>

void salvar_dados_viaturas(no_viatura_t *viatura)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_VIATURAS, "wb");
    if (!fp)
    {
        return;
    }

    while (viatura)
    {
        fwrite(&viatura->viatura, sizeof(viatura_t), 1, fp);
        viatura = viatura->prox;
    }

    fclose(fp);
}

void salvar_dados_ocorrencias(no_ocorrencia_t *ocorrencia)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_OCORRENCIAS, "wb");
    if (!fp)
    {
        return;
    }

    while (ocorrencia)
    {
        fwrite(&ocorrencia->ocorrencia, sizeof(ocorrencia_t), 1, fp);
        ocorrencia = ocorrencia->prox;
    }

    fclose(fp);
}

void ler_dados_viaturas(controle_lista_viaturas_t *controle)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_VIATURAS, "rb");
    if (!fp)
    {
        return;
    }

    viatura_t nova_viatura;
    no_viatura_t *novo_no_viatura = NULL;

    while (fread(&nova_viatura, sizeof(viatura_t), 1, fp) == 1)
    {
        novo_no_viatura = criar_novo_no_viatura(nova_viatura);
        if (novo_no_viatura)
        {
            inserir_no_lista_viatura(controle, novo_no_viatura);
        }
    }

    fclose(fp);
}

void ler_dados_ocorrencias(controle_lista_ocorrencias_t *controle)
{
    FILE *fp = NULL;

    fp = fopen(ARQ_OCORRENCIAS, "rb");
    if (!fp)
    {
        return;
    }

    ocorrencia_t nova_ocorrencia;
    no_ocorrencia_t *novo_no_ocorrencia = NULL;

    while (fread(&nova_ocorrencia, sizeof(ocorrencia_t), 1, fp) == 1)
    {
        novo_no_ocorrencia = criar_novo_no_ocorrencia(nova_ocorrencia);
        if (novo_no_ocorrencia)
        {
            inserir_no_lista_ocorrencia(controle, novo_no_ocorrencia);
        }
    }

    fclose(fp);
}

void exportar_dados_viaturas_csv(no_viatura_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(VIATURAS_CSV, "w");
    if (!fp)
    {
        return;
    }

    fprintf(fp, "Codigo;Tipo;Fabricante;Modelo;Ano;Valor;Status\n");

    while (lista)
    {
        fprintf(fp, "%hu;", lista->viatura.codigo);
        fprintf(fp, "%s;", lista->viatura.tipo);
        fprintf(fp, "%s;", lista->viatura.fabricante);
        fprintf(fp, "%s;", lista->viatura.modelo);
        fprintf(fp, "%hu;", lista->viatura.ano_fabricacao);
        fprintf(fp, "%.2f;", lista->viatura.valor_aquisicao);

        if (lista->viatura.status)
        {
            fprintf(fp, "ATIVA\n");
        }
        else
        {
            fprintf(fp, "BAIXADA\n");
        }

        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_viaturas_txt(no_viatura_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(VIATURAS_TXT, "w");
    if (!fp)
    {
        return;
    }

    while (lista)
    {
        exibir_viatura_fp(lista->viatura, fp);
        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_viaturas_html(no_viatura_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(VIATURAS_HTML, "w");
    if (!fp)
    {
        return;
    }

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");
    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>\n");
    fprintf(fp, "<th>Codigo</th>\n");
    fprintf(fp, "<th>Tipo</th>\n");
    fprintf(fp, "<th>Fabricante</th>\n");
    fprintf(fp, "<th>Modelo</th>\n");
    fprintf(fp, "<th>Ano</th>\n");
    fprintf(fp, "<th>Valor</th>\n");
    fprintf(fp, "<th>Status</th>\n");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");
    fprintf(fp, "<tbody>\n");

    while (lista)
    {
        fprintf(fp, "<tr>\n");
        fprintf(fp, "<td>%hu</td>\n", lista->viatura.codigo);
        fprintf(fp, "<td>%s</td>\n", lista->viatura.tipo);
        fprintf(fp, "<td>%s</td>\n", lista->viatura.fabricante);
        fprintf(fp, "<td>%s</td>\n", lista->viatura.modelo);
        fprintf(fp, "<td>%hu</td>\n", lista->viatura.ano_fabricacao);
        fprintf(fp, "<td>%.2f</td>\n", lista->viatura.valor_aquisicao);

        if (lista->viatura.status)
        {
            fprintf(fp, "<td>ATIVA</td>\n");
        }
        else
        {
            fprintf(fp, "<td>BAIXADA</td>\n");
        }

        fprintf(fp, "</tr>\n");
        lista = lista->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);
}

void exportar_dados_ocorrencias_csv(no_ocorrencia_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(OCORRENCIAS_CSV, "w");
    if (!fp)
    {
        return;
    }

    fprintf(fp, "Codigo;Tipo;Data;Registrante;Status;Viatura\n");

    while (lista)
    {
        fprintf(fp, "%hu;", lista->ocorrencia.codigo);
        fprintf(fp, "%s;", lista->ocorrencia.tipo);
        fprintf(fp, "%02hu/%02hu/%04hu;",
                lista->ocorrencia.data.dia,
                lista->ocorrencia.data.mes,
                lista->ocorrencia.data.ano);
        fprintf(fp, "%s;", lista->ocorrencia.nome_registrante);

        if (lista->ocorrencia.status)
        {
            fprintf(fp, "ATENDIDA;%hu\n", lista->ocorrencia.codigo_viatura);
        }
        else
        {
            fprintf(fp, "PENDENTE;N/A\n");
        }

        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_ocorrencias_txt(no_ocorrencia_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(OCORRENCIAS_TXT, "w");
    if (!fp)
    {
        return;
    }

    while (lista)
    {
        exibir_ocorrencia_fp(lista->ocorrencia, fp);
        lista = lista->prox;
    }

    fclose(fp);
}

void exportar_dados_ocorrencias_html(no_ocorrencia_t *lista)
{
    FILE *fp = NULL;

    fp = fopen(OCORRENCIAS_HTML, "w");
    if (!fp)
    {
        return;
    }

    fprintf(fp, "<html>\n");
    fprintf(fp, "<head><meta charset=\"UTF-8\"></head>\n");
    fprintf(fp, "<body>\n");
    fprintf(fp, "<table border=\"1\">\n");
    fprintf(fp, "<thead>\n");
    fprintf(fp, "<tr>\n");
    fprintf(fp, "<th>Codigo</th>\n");
    fprintf(fp, "<th>Tipo</th>\n");
    fprintf(fp, "<th>Data</th>\n");
    fprintf(fp, "<th>Registrante</th>\n");
    fprintf(fp, "<th>Status</th>\n");
    fprintf(fp, "<th>Viatura</th>\n");
    fprintf(fp, "</tr>\n");
    fprintf(fp, "</thead>\n");
    fprintf(fp, "<tbody>\n");

    while (lista)
    {
        fprintf(fp, "<tr>\n");
        fprintf(fp, "<td>%hu</td>\n", lista->ocorrencia.codigo);
        fprintf(fp, "<td>%s</td>\n", lista->ocorrencia.tipo);
        fprintf(fp, "<td>%02hu/%02hu/%04hu</td>\n",
                lista->ocorrencia.data.dia,
                lista->ocorrencia.data.mes,
                lista->ocorrencia.data.ano);
        fprintf(fp, "<td>%s</td>\n", lista->ocorrencia.nome_registrante);

        if (lista->ocorrencia.status)
        {
            fprintf(fp, "<td>ATENDIDA</td>\n");
            fprintf(fp, "<td>%hu</td>\n", lista->ocorrencia.codigo_viatura);
        }
        else
        {
            fprintf(fp, "<td>PENDENTE</td>\n");
            fprintf(fp, "<td>N/A</td>\n");
        }

        fprintf(fp, "</tr>\n");
        lista = lista->prox;
    }

    fprintf(fp, "</tbody>\n");
    fprintf(fp, "</table>\n");
    fprintf(fp, "</body>\n");
    fprintf(fp, "</html>\n");

    fclose(fp);
}