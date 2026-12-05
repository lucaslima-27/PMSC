#include "../include/listas.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void inicializar_lista_viaturas(controle_lista_viaturas_t *viaturas)
{
    viaturas->primeiro = NULL;
    viaturas->ultimo   = NULL;
}

void inicializar_lista_ocorrencias(controle_lista_ocorrencias_t *ocorrencias)
{
    ocorrencias->primeiro = NULL;
    ocorrencias->ultimo   = NULL;
}

viatura_t criar_nova_viatura(void)
{
    viatura_t viatura;

    printf("Codigo.............: ");
    scanf("%hu", &viatura.codigo);
    getchar();

    printf("Tipo (Carro/Moto)..: ");
    fgets(viatura.tipo, T_STR, stdin);
    retirar_enter(viatura.tipo);
    formatar_maiuscula(viatura.tipo);

    printf("Fabricante.........: ");
    fgets(viatura.fabricante, T_STR, stdin);
    retirar_enter(viatura.fabricante);
    formatar_maiuscula(viatura.fabricante);

    printf("Modelo.............: ");
    fgets(viatura.modelo, T_STR, stdin);
    retirar_enter(viatura.modelo);
    formatar_maiuscula(viatura.modelo);

    printf("Ano fabricacao.....: ");
    scanf("%hu", &viatura.ano_fabricacao);
    getchar();

    printf("Valor aquisicao....: ");
    scanf("%f", &viatura.valor_aquisicao);
    getchar();

    viatura.status = true;

    return viatura;
}

ocorrencia_t criar_nova_ocorrencia(void)
{
    ocorrencia_t ocorrencia;

    printf("Codigo.............: ");
    scanf("%hu", &ocorrencia.codigo);
    getchar();

    printf("Tipo...............: ");
    fgets(ocorrencia.tipo, T_STR, stdin);
    retirar_enter(ocorrencia.tipo);
    formatar_maiuscula(ocorrencia.tipo);

    printf("Data (DD MM AAAA)..: ");
    scanf("%hhu/%hhu/%hu", &ocorrencia.data.dia, &ocorrencia.data.mes, &ocorrencia.data.ano);
    getchar();

    printf("Nome registrante...: ");
    fgets(ocorrencia.nome_registrante, T_STR, stdin);
    retirar_enter(ocorrencia.nome_registrante);
    formatar_maiuscula(ocorrencia.nome_registrante);

    ocorrencia.status = false;
    ocorrencia.codigo_viatura = 0;

    return ocorrencia;
}

no_viatura_t *criar_novo_no_viatura(viatura_t viatura)
{
    no_viatura_t *novo_no = NULL;

    novo_no = malloc(sizeof(no_viatura_t));

    novo_no->viatura = viatura;
    novo_no->prox    = NULL;

    return novo_no;
}

no_ocorrencia_t *criar_novo_no_ocorrencia(ocorrencia_t ocorrencia)
{
    no_ocorrencia_t *novo_no = NULL;

    novo_no = malloc(sizeof(no_ocorrencia_t));

    novo_no->ocorrencia = ocorrencia;
    novo_no->prox       = NULL;

    return novo_no;
}

void inserir_no_lista_viatura(controle_lista_viaturas_t *lista, no_viatura_t *no_viatura)
{
    if (!lista->primeiro && !lista->ultimo)
    {
        lista->primeiro = lista->ultimo = no_viatura;
    }
    else
    {
        lista->ultimo->prox = no_viatura;
        lista->ultimo       = no_viatura;
    }
}

void inserir_no_lista_ocorrencia(controle_lista_ocorrencias_t *lista, no_ocorrencia_t *no_ocorrencia)
{
    if (!lista->primeiro && !lista->ultimo)
    {
        lista->primeiro = lista->ultimo = no_ocorrencia;
    }
    else
    {
        lista->ultimo->prox = no_ocorrencia;
        lista->ultimo       = no_ocorrencia;
    }
}

void exibir_viatura(viatura_t viatura)
{
    printf("----------------------------------------\n");
    printf("Codigo.........: %hu\n", viatura.codigo);
    printf("Tipo...........: %s\n", viatura.tipo);
    printf("Fabricante.....: %s\n", viatura.fabricante);
    printf("Modelo.........: %s\n", viatura.modelo);
    printf("Ano fabricacao.: %hu\n", viatura.ano_fabricacao);
    printf("Valor aquisicao: R$ %.2f\n", viatura.valor_aquisicao);

    if (viatura.status)
    {
        printf("Status.........: ATIVA\n");
    }
    else
    {
        printf("Status.........: BAIXADA\n");
    }
}

void listar_todas_viaturas(controle_lista_viaturas_t *lista)
{
    no_viatura_t *no = lista->primeiro;

    if (!no)
    {
        printf("Nenhuma viatura cadastrada.\n");
        return;
    }

    while (no)
    {
        exibir_viatura(no->viatura);
        no = no->prox;
    }
}

void listar_viaturas_ativas(controle_lista_viaturas_t *lista)
{
    no_viatura_t *no = lista->primeiro;
    bool encontrou = false;

    while (no)
    {
        if (no->viatura.status)
        {
            exibir_viatura(no->viatura);
            encontrou = true;
        }
        no = no->prox;
    }

    if (!encontrou)
    {
        printf("Nenhuma viatura ativa encontrada.\n");
    }
}

void listar_viaturas_por_modelo(controle_lista_viaturas_t *lista, const char *modelo)
{
    no_viatura_t *no = lista->primeiro;
    bool encontrou = false;
    string modelo_busca;

    snprintf(modelo_busca, T_STR, "%s", modelo);
    formatar_maiuscula(modelo_busca);

    while (no)
    {
        if (strcmp(no->viatura.modelo, modelo_busca) == 0)
        {
            exibir_viatura(no->viatura);
            encontrou = true;
        }
        no = no->prox;
    }

    if (!encontrou)
    {
        printf("Nenhuma viatura encontrada para o modelo \"%s\".\n", modelo_busca);
    }
}

no_viatura_t *buscar_viatura_por_codigo(controle_lista_viaturas_t *lista, uint16_t codigo)
{
    no_viatura_t *no = lista->primeiro;

    while (no)
    {
        if (no->viatura.codigo == codigo)
        {
            return no;
        }
        no = no->prox;
    }

    return NULL;
}

bool dar_baixa_viatura(controle_lista_viaturas_t *lista, uint16_t codigo)
{
    no_viatura_t *no = buscar_viatura_por_codigo(lista, codigo);

    if (!no)
    {
        return false;
    }

    no->viatura.status = false;
    return true;
}

void exibir_ocorrencia(ocorrencia_t ocorrencia)
{
    printf("----------------------------------------\n");
    printf("Codigo...........: %hu\n", ocorrencia.codigo);
    printf("Tipo.............: %s\n", ocorrencia.tipo);
    printf("Data.............: %02hhu/%02hhu/%04hu\n",
           ocorrencia.data.dia, ocorrencia.data.mes, ocorrencia.data.ano);
    printf("Registrante......: %s\n", ocorrencia.nome_registrante);

    if (ocorrencia.status)
    {
        printf("Status...........: ATENDIDA\n");
        printf("Viatura responsav: %hu\n", ocorrencia.codigo_viatura);
    }
    else
    {
        printf("Status...........: PENDENTE\n");
        printf("Viatura responsav: N/A\n");
    }
}

void listar_todas_ocorrencias(controle_lista_ocorrencias_t *lista)
{
    no_ocorrencia_t *no = lista->primeiro;

    if (!no)
    {
        printf("Nenhuma ocorrencia cadastrada.\n");
        return;
    }

    while (no)
    {
        exibir_ocorrencia(no->ocorrencia);
        no = no->prox;
    }
}

void listar_ocorrencias_atendidas(controle_lista_ocorrencias_t *lista)
{
    no_ocorrencia_t *no = lista->primeiro;
    bool encontrou = false;

    while (no)
    {
        if (no->ocorrencia.status)
        {
            exibir_ocorrencia(no->ocorrencia);
            encontrou = true;
        }
        no = no->prox;
    }

    if (!encontrou)
    {
        printf("Nenhuma ocorrencia atendida encontrada.\n");
    }
}

void listar_ocorrencias_pendentes(controle_lista_ocorrencias_t *lista)
{
    no_ocorrencia_t *no = lista->primeiro;
    bool encontrou = false;

    while (no)
    {
        if (!no->ocorrencia.status)
        {
            exibir_ocorrencia(no->ocorrencia);
            encontrou = true;
        }
        no = no->prox;
    }

    if (!encontrou)
    {
        printf("Nenhuma ocorrencia pendente encontrada.\n");
    }
}

no_ocorrencia_t *buscar_ocorrencia_por_codigo(controle_lista_ocorrencias_t *lista, uint16_t codigo)
{
    no_ocorrencia_t *no = lista->primeiro;

    while (no)
    {
        if (no->ocorrencia.codigo == codigo)
        {
            return no;
        }
        no = no->prox;
    }

    return NULL;
}

void consultar_ocorrencias_por_tipo(controle_lista_ocorrencias_t *lista, const char *tipo)
{
    no_ocorrencia_t *no = lista->primeiro;
    bool encontrou = false;
    string tipo_busca;

    snprintf(tipo_busca, T_STR, "%s", tipo);
    formatar_maiuscula(tipo_busca);

    while (no)
    {
        if (strcmp(no->ocorrencia.tipo, tipo_busca) == 0)
        {
            exibir_ocorrencia(no->ocorrencia);
            encontrou = true;
        }
        no = no->prox;
    }

    if (!encontrou)
    {
        printf("Nenhuma ocorrencia do tipo \"%s\" encontrada.\n", tipo_busca);
    }
}