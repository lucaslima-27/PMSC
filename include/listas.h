#ifndef LISTAS_H
#define LISTAS_H

#include <stdint.h>
#include "tipos.h"

void inicializar_lista_viaturas(controle_lista_viaturas_t *viaturas);
void inicializar_lista_ocorrencias(controle_lista_ocorrencias_t *ocorrencias);

uint16_t proximo_codigo_viatura(controle_lista_viaturas_t *lista);
uint16_t proximo_codigo_ocorrencia(controle_lista_ocorrencias_t *lista);

viatura_t criar_nova_viatura(controle_lista_viaturas_t *lista);
ocorrencia_t criar_nova_ocorrencia(controle_lista_ocorrencias_t *lista);

no_viatura_t *criar_novo_no_viatura(viatura_t viatura);
no_ocorrencia_t *criar_novo_no_ocorrencia(ocorrencia_t ocorrencia);

void inserir_no_lista_viatura(controle_lista_viaturas_t *lista, no_viatura_t *no_viatura);
void inserir_no_lista_ocorrencia(controle_lista_ocorrencias_t *lista, no_ocorrencia_t *no_ocorrencia);

int dar_baixa_viatura(controle_lista_viaturas_t *lista, uint16_t codigo);
no_viatura_t *buscar_viatura_rec(no_viatura_t *no, uint16_t codigo);
no_viatura_t *buscar_viatura_por_codigo(controle_lista_viaturas_t *lista, uint16_t codigo);

no_ocorrencia_t *buscar_ocorrencia_por_codigo(controle_lista_ocorrencias_t *lista, uint16_t codigo);

int atender_ocorrencia(controle_lista_ocorrencias_t *ocorrencias,
                       controle_lista_viaturas_t *viaturas,
                       uint16_t codigo_ocorrencia,
                       uint16_t codigo_viatura);
            
no_ocorrencia_t *localizar_anterior_ocorrencia(no_ocorrencia_t *no, no_ocorrencia_t *lista);
no_viatura_t *localizar_anterior_viatura(no_viatura_t *no, no_viatura_t *lista);

int excluir_ocorrencia(controle_lista_ocorrencias_t *lista, uint16_t codigo);
int excluir_viatura(controle_lista_viaturas_t *lista_viaturas,
                    controle_lista_ocorrencias_t *lista_ocorrencias,
                    uint16_t codigo);

#endif