#ifndef RELATORIOS_H
#define RELATORIOS_H

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "tipos.h"

void exibir_viatura_fp(viatura_t viatura, FILE *fp);
void exibir_viatura(viatura_t viatura);

void listar_todas_viaturas(controle_lista_viaturas_t *lista);
void listar_viaturas_ativas(controle_lista_viaturas_t *lista);
void listar_viaturas_por_modelo(controle_lista_viaturas_t *lista, const char *modelo);

void exibir_ocorrencia_fp(ocorrencia_t ocorrencia, FILE *fp);
void exibir_ocorrencia(ocorrencia_t ocorrencia);

void listar_todas_ocorrencias(controle_lista_ocorrencias_t *lista);
void listar_ocorrencias_atendidas(controle_lista_ocorrencias_t *lista);
void listar_ocorrencias_pendentes(controle_lista_ocorrencias_t *lista);
void consultar_ocorrencias_por_tipo(controle_lista_ocorrencias_t *lista, const char *tipo);
void listar_ocorrencias_atendidas_por_viatura(controle_lista_ocorrencias_t *lista, uint16_t codigo_viatura);
void listar_ocorrencias_atendidas_por_tipo(controle_lista_ocorrencias_t *lista, const char *tipo);
void listar_ocorrencias_atend_data(controle_lista_ocorrencias_t *lista);

#endif