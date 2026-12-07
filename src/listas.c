#include "../include/listas.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>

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

uint16_t proximo_codigo_viatura(controle_lista_viaturas_t *lista)
{
    no_viatura_t *no = lista->primeiro;
    uint16_t maior = 0;

    while (no != NULL)
    {
        if (no->viatura.codigo > maior)
        {
            maior = no->viatura.codigo;
        }
        no = no->prox;
    }

    return maior + 1;
}

uint16_t proximo_codigo_ocorrencia(controle_lista_ocorrencias_t *lista)
{
    no_ocorrencia_t *no = lista->primeiro;
    uint16_t maior = 0;

    while (no != NULL)
    {
        if (no->ocorrencia.codigo > maior)
        {
            maior = no->ocorrencia.codigo;
        }
        no = no->prox;
    }

    return maior + 1;
}

viatura_t criar_nova_viatura(controle_lista_viaturas_t *lista)
{
    viatura_t viatura;

    viatura.codigo = proximo_codigo_viatura(lista);
    printf("Codigo.............: %hu\n", viatura.codigo);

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

ocorrencia_t criar_nova_ocorrencia(controle_lista_ocorrencias_t *lista)
{
    ocorrencia_t ocorrencia;

    ocorrencia.codigo = proximo_codigo_ocorrencia(lista);
    printf("Codigo.............: %hu\n", ocorrencia.codigo);

    printf("Tipo...............: ");
    fgets(ocorrencia.tipo, T_STR, stdin);
    retirar_enter(ocorrencia.tipo);
    formatar_maiuscula(ocorrencia.tipo);

    printf("Data (DD MM AAAA)..: ");
    scanf("%hhu %hhu %hu", &ocorrencia.data.dia, &ocorrencia.data.mes, &ocorrencia.data.ano);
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
    if (lista->primeiro == NULL && lista->ultimo == NULL)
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
    if (lista->primeiro == NULL && lista->ultimo == NULL)
    {
        lista->primeiro = lista->ultimo = no_ocorrencia;
    }
    else
    {
        lista->ultimo->prox = no_ocorrencia;
        lista->ultimo       = no_ocorrencia;
    }
}

no_viatura_t *buscar_viatura_rec(no_viatura_t *no, uint16_t codigo)
{
    if (no == NULL)
    {
        return NULL;
    }

    if (no->viatura.codigo == codigo)
    {
        return no;
    }

    return buscar_viatura_rec(no->prox, codigo);
}

no_viatura_t *buscar_viatura_por_codigo(controle_lista_viaturas_t *lista, uint16_t codigo)
{
    return buscar_viatura_rec(lista->primeiro, codigo);
}

int dar_baixa_viatura(controle_lista_viaturas_t *lista, uint16_t codigo)
{
    no_viatura_t *no = buscar_viatura_por_codigo(lista, codigo);

    if (no == NULL)
    {
        return 0;
    }

    no->viatura.status = false;
    return 1;
}

no_ocorrencia_t *buscar_ocorrencia_por_codigo(controle_lista_ocorrencias_t *lista, uint16_t codigo)
{
    no_ocorrencia_t *no = lista->primeiro;

    while (no != NULL)
    {
        if (no->ocorrencia.codigo == codigo)
        {
            return no;
        }
        no = no->prox;
    }

    return NULL;
}

int atender_ocorrencia(controle_lista_ocorrencias_t *ocorrencias,
                       controle_lista_viaturas_t *viaturas,
                       uint16_t codigo_ocorrencia,
                       uint16_t codigo_viatura)
{
    no_ocorrencia_t *no_oc = buscar_ocorrencia_por_codigo(ocorrencias, codigo_ocorrencia);
    no_viatura_t *no_vt = buscar_viatura_por_codigo(viaturas, codigo_viatura);

    if (no_oc == NULL)
    {
        printf("Ocorrencia nao encontrada.\n");
        return 0;
    }

    if (no_oc->ocorrencia.status)
    {
        printf("Essa ocorrencia ja foi atendida.\n");
        return 0;
    }

    if (no_vt == NULL)
    {
        printf("Viatura nao encontrada.\n");
        return 0;
    }

    if (!no_vt->viatura.status)
    {
        printf("A viatura informada esta baixada e nao pode atender.\n");
        return 0;
    }

    no_oc->ocorrencia.codigo_viatura = codigo_viatura;
    no_oc->ocorrencia.status = true;

    return 1;
}

no_ocorrencia_t *localizar_anterior_ocorrencia(no_ocorrencia_t *no, no_ocorrencia_t *lista)
{
    while (lista->prox != no)
    {
        lista = lista->prox;
    }

    return lista;
}

no_viatura_t *localizar_anterior_viatura(no_viatura_t *no, no_viatura_t *lista)
{
    while (lista->prox != no)
    {
        lista = lista->prox;
    }

    return lista;
}

int excluir_ocorrencia(controle_lista_ocorrencias_t *lista, uint16_t codigo)
{
    no_ocorrencia_t *aux = buscar_ocorrencia_por_codigo(lista, codigo);
    no_ocorrencia_t *anterior = NULL;

    if (aux == NULL)
    {
        return 0;
    }

    if (aux == lista->primeiro)
    {
        lista->primeiro = aux->prox;
        if (lista->primeiro == NULL)
        {
            lista->ultimo = NULL;
        }
    }
    else
    {
        anterior = localizar_anterior_ocorrencia(aux, lista->primeiro);
        anterior->prox = aux->prox;
        if (aux == lista->ultimo)
        {
            lista->ultimo = anterior;
        }
    }

    free(aux);
    return 1;
}

int excluir_viatura(controle_lista_viaturas_t *lista_viaturas,
                    controle_lista_ocorrencias_t *lista_ocorrencias,
                    uint16_t codigo)
{
    no_viatura_t *aux_vt = buscar_viatura_por_codigo(lista_viaturas, codigo);
    no_viatura_t *anterior_vt = NULL;
    no_ocorrencia_t *aux_oc = NULL;
    no_ocorrencia_t *prox_oc = NULL;

    if (aux_vt == NULL)
    {
        return 0;
    }

    aux_oc = lista_ocorrencias->primeiro;
    while (aux_oc != NULL)
    {
        prox_oc = aux_oc->prox;
        if (aux_oc->ocorrencia.status == true && aux_oc->ocorrencia.codigo_viatura == codigo)
        {
            excluir_ocorrencia(lista_ocorrencias, aux_oc->ocorrencia.codigo);
        }
        aux_oc = prox_oc;
    }

    if (aux_vt == lista_viaturas->primeiro)
    {
        lista_viaturas->primeiro = aux_vt->prox;
        if (lista_viaturas->primeiro == NULL)
        {
            lista_viaturas->ultimo = NULL;
        }
    }
    else
    {
        anterior_vt = localizar_anterior_viatura(aux_vt, lista_viaturas->primeiro);
        anterior_vt->prox = aux_vt->prox;
        if (aux_vt == lista_viaturas->ultimo)
        {
            lista_viaturas->ultimo = anterior_vt;
        }
    }

    free(aux_vt);
    return 1;
}