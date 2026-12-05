#ifndef LISTAS_H
#define LISTAS_H

#include <stdbool.h>
#include <stdint.h>
#include "tipos.h"

void inicializar_lista_viaturas(controle_lista_viaturas_t *viaturas);
void inicializar_lista_ocorrencias(controle_lista_ocorrencias_t *ocorrencias);

viatura_t criar_nova_viatura(void);
ocorrencia_t criar_nova_ocorrencia(void);

no_viatura_t *criar_novo_no_viatura(viatura_t viatura);
no_ocorrencia_t *criar_novo_no_ocorrencia(ocorrencia_t ocorrencia);

void inserir_no_lista_viatura(controle_lista_viaturas_t *lista, no_viatura_t *no_viatura);
void inserir_no_lista_ocorrencia(controle_lista_ocorrencias_t *lista, no_ocorrencia_t *no_ocorrencia);

void listar_todas_viaturas(controle_lista_viaturas_t *lista);
void listar_viaturas_ativas(controle_lista_viaturas_t *lista);
void listar_viaturas_por_modelo(controle_lista_viaturas_t *lista, const char *modelo);
bool dar_baixa_viatura(controle_lista_viaturas_t *lista, uint16_t codigo);
no_viatura_t *buscar_viatura_por_codigo(controle_lista_viaturas_t *lista, uint16_t codigo);
void exibir_viatura(viatura_t viatura);

void listar_todas_ocorrencias(controle_lista_ocorrencias_t *lista);
void listar_ocorrencias_atendidas(controle_lista_ocorrencias_t *lista);
void listar_ocorrencias_pendentes(controle_lista_ocorrencias_t *lista);
no_ocorrencia_t *buscar_ocorrencia_por_codigo(controle_lista_ocorrencias_t *lista, uint16_t codigo);
void consultar_ocorrencias_por_tipo(controle_lista_ocorrencias_t *lista, const char *tipo);
void exibir_ocorrencia(ocorrencia_t ocorrencia);

#endif