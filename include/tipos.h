#ifndef TIPOS_H
#define TIPOS_H

#include <stdbool.h>
#include <stdint.h>
#include "conf.h"

typedef char string[T_STR];

typedef struct
{
    uint8_t dia;
    uint8_t mes;
    uint16_t ano;
} data_t;

typedef struct
{
    uint16_t codigo;
    string tipo;
    string fabricante;
    string modelo;
    uint16_t ano_fabricacao;
    float valor_aquisicao;
    bool status;
} viatura_t;

typedef struct
{
    uint16_t codigo;
    string tipo;
    data_t data;
    string nome_registrante;
    bool status;
    uint16_t codigo_viatura;
} ocorrencia_t;

typedef struct no_viatura
{
    viatura_t viatura;
    struct no_viatura *prox;
} no_viatura_t;

typedef struct
{
    no_viatura_t *primeiro;
    no_viatura_t *ultimo;
} controle_lista_viaturas_t;

typedef struct no_ocorrencia
{
    ocorrencia_t ocorrencia;
    struct no_ocorrencia *prox;
} no_ocorrencia_t;

typedef struct
{
    no_ocorrencia_t *primeiro;
    no_ocorrencia_t *ultimo;
} controle_lista_ocorrencias_t;

#endif