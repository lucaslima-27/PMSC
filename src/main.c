#include <stdio.h>
#include "../include/menus.h"
#include "../include/listas.h"
#include "../include/utils.h"
#include "../include/relatorios.h"
#include "../include/arquivos.h"

int main()
{
    controle_lista_viaturas_t lista_viaturas;
    controle_lista_ocorrencias_t lista_ocorrencias;

    inicializar_lista_viaturas(&lista_viaturas);
    inicializar_lista_ocorrencias(&lista_ocorrencias);

    int opc_menu_principal, opc_menu_viaturas, opc_menu_ocorrencias, opc_menu_atendimento, opc_menu_exportacao;

    uint16_t codigo_busca, codigo_ocorrencia, codigo_viatura;
    string modelo_busca;
    string tipo_busca;
    no_viatura_t *viatura_encontrada = NULL;
    no_ocorrencia_t *ocorrencia_encontrada = NULL;

    limpar_tela();

    ler_dados_viaturas(&lista_viaturas);
    ler_dados_ocorrencias(&lista_ocorrencias);

    do {
        limpar_tela();
        opc_menu_principal = menu_principal();

        switch (opc_menu_principal) {
            case 1: do {
                        limpar_tela();
                        opc_menu_viaturas = menu_viaturas();

                        switch (opc_menu_viaturas) {
                            case 1: limpar_tela();
                                    inserir_no_lista_viatura(&lista_viaturas, criar_novo_no_viatura(criar_nova_viatura(&lista_viaturas)));
                                    break;
                            case 2: limpar_tela();
                                    listar_todas_viaturas(&lista_viaturas);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;
                            case 3: limpar_tela();
                                    listar_viaturas_ativas(&lista_viaturas);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;
                            case 4: limpar_tela();
                                    printf("Modelo da viatura? ");
                                    fgets(modelo_busca, T_STR, stdin);
                                    retirar_enter(modelo_busca);
                                    formatar_maiuscula(modelo_busca);
                                    listar_viaturas_por_modelo(&lista_viaturas, modelo_busca);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;
                            case 5: limpar_tela();
                                    printf("Codigo da viatura para dar baixa? ");
                                    scanf("%hu", &codigo_busca);
                                    getchar();
                                    if (dar_baixa_viatura(&lista_viaturas, codigo_busca)) {
                                        mostrar_mensagem("Baixa realizada com sucesso. Pressione ENTER para continuar");
                                    } else {
                                        mostrar_mensagem("Viatura nao encontrada. Pressione ENTER para continuar");
                                    }
                                    break;
                            case 6: limpar_tela();
                                    printf("Codigo da viatura? ");
                                    scanf("%hu", &codigo_busca);
                                    getchar();
                                    viatura_encontrada = buscar_viatura_por_codigo(&lista_viaturas, codigo_busca);
                                    if (!viatura_encontrada) {
                                        mostrar_mensagem("Viatura nao encontrada. Pressione ENTER para continuar");
                                        break;
                                    }
                                    exibir_viatura(viatura_encontrada->viatura);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;
                            case 7: limpar_tela();
                                    printf("Codigo da viatura para excluir? ");
                                    scanf("%hu", &codigo_busca);
                                    getchar();
                                    if (excluir_viatura(&lista_viaturas, &lista_ocorrencias, codigo_busca)) {
                                        mostrar_mensagem("Viatura e ocorrencias vinculadas excluidas. Pressione ENTER para continuar");
                                    } else {
                                        mostrar_mensagem("Viatura nao encontrada. Pressione ENTER para continuar");
                                    }
                                    break;

                            case 8: do
                                    {
                                        limpar_tela();
                                        opc_menu_exportacao = menu_exportacao_dados();
                                        switch(opc_menu_exportacao)
                                        {
                                            case 1: exportar_dados_viaturas_txt(lista_viaturas.primeiro);
                                                    mostrar_mensagem("Viaturas exportadas para TXT. Pressione ENTER para continuar");
                                                    break;
                                            case 2: exportar_dados_viaturas_html(lista_viaturas.primeiro);
                                                    mostrar_mensagem("Viaturas exportadas para HTML. Pressione ENTER para continuar");
                                                    break;
                                            case 3: exportar_dados_viaturas_csv(lista_viaturas.primeiro);
                                                    mostrar_mensagem("Viaturas exportadas para CSV. Pressione ENTER para continuar");
                                                    break;
                                            case 4: exportar_dados_viaturas_txt(lista_viaturas.primeiro);
                                                    exportar_dados_viaturas_html(lista_viaturas.primeiro);
                                                    exportar_dados_viaturas_csv(lista_viaturas.primeiro);
                                                    mostrar_mensagem("Viaturas exportadas para TXT, HTML e CSV. Pressione ENTER para continuar");
                                                    break;
                                        }
                                    } while(opc_menu_exportacao != 0);
                                    break;
                        }

                    } while (opc_menu_viaturas != 0);
                    break;

            case 2: do {
                        limpar_tela();
                        opc_menu_ocorrencias = menu_ocorrencias();

                        switch (opc_menu_ocorrencias) {
                            case 1: limpar_tela();
                                    inserir_no_lista_ocorrencia(&lista_ocorrencias, criar_novo_no_ocorrencia(criar_nova_ocorrencia(&lista_ocorrencias)));
                                    break;
                            case 2: limpar_tela();
                                    listar_todas_ocorrencias(&lista_ocorrencias);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;
                            case 3: limpar_tela();
                                    listar_ocorrencias_atendidas(&lista_ocorrencias);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;
                            case 4: limpar_tela();
                                    listar_ocorrencias_pendentes(&lista_ocorrencias);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;
                            case 5: limpar_tela();
                                    printf("Codigo da ocorrencia? ");
                                    scanf("%hu", &codigo_busca);
                                    getchar();
                                    ocorrencia_encontrada = buscar_ocorrencia_por_codigo(&lista_ocorrencias, codigo_busca);
                                    if (!ocorrencia_encontrada) {
                                        mostrar_mensagem("Ocorrencia nao encontrada. Pressione ENTER para continuar");
                                        break;
                                    }
                                    exibir_ocorrencia(ocorrencia_encontrada->ocorrencia);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;
                            case 6: limpar_tela();
                                    printf("Tipo da ocorrencia? ");
                                    fgets(tipo_busca, T_STR, stdin);
                                    retirar_enter(tipo_busca);
                                    formatar_maiuscula(tipo_busca);
                                    consultar_ocorrencias_por_tipo(&lista_ocorrencias, tipo_busca);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 7: limpar_tela();
                                    printf("Codigo da ocorrencia para excluir? ");
                                    scanf("%hu", &codigo_busca);
                                    getchar();
                                    if (excluir_ocorrencia(&lista_ocorrencias, codigo_busca)) {
                                        mostrar_mensagem("Ocorrencia excluida com sucesso. Pressione ENTER para continuar");
                                    } else {
                                        mostrar_mensagem("Ocorrencia nao encontrada. Pressione ENTER para continuar");
                                    }
                                    break;

                            case 8: do
                                        {
                                            limpar_tela();
                                            opc_menu_exportacao = menu_exportacao_dados();
                                            switch(opc_menu_exportacao)
                                            {
                                                case 1: exportar_dados_ocorrencias_txt(lista_ocorrencias.primeiro);
                                                        mostrar_mensagem("Ocorrencias exportadas para TXT. Pressione ENTER para continuar");
                                                        break;
                                                case 2: exportar_dados_ocorrencias_html(lista_ocorrencias.primeiro);
                                                        mostrar_mensagem("Ocorrencias exportadas para HTML. Pressione ENTER para continuar");
                                                        break;
                                                case 3: exportar_dados_ocorrencias_csv(lista_ocorrencias.primeiro);
                                                        mostrar_mensagem("Ocorrencias exportadas para CSV. Pressione ENTER para continuar");
                                                        break;
                                                case 4: exportar_dados_ocorrencias_txt(lista_ocorrencias.primeiro);
                                                        exportar_dados_ocorrencias_html(lista_ocorrencias.primeiro);
                                                        exportar_dados_ocorrencias_csv(lista_ocorrencias.primeiro);
                                                        mostrar_mensagem("Ocorrencias exportadas para TXT, HTML e CSV. Pressione ENTER para continuar");
                                                        break;
                                            }
                                        } while(opc_menu_exportacao != 0);
                                        break;
                                      }

                    } while (opc_menu_ocorrencias != 0);
                    break;

            case 3: do{
                        limpar_tela();
                        opc_menu_atendimento = menu_atendimento();

                            switch (opc_menu_atendimento) {
                            case 1: limpar_tela();
                                    printf("Codigo da ocorrencia pendente? ");
                                    scanf("%hu", &codigo_ocorrencia);
                                    getchar();
                                    printf("Codigo da viatura ativa? ");
                                    scanf("%hu", &codigo_viatura);
                                    getchar();
                                    if (atender_ocorrencia(&lista_ocorrencias, &lista_viaturas, codigo_ocorrencia, codigo_viatura))
                                    {
                                        mostrar_mensagem("Ocorrencia atendida com sucesso. Pressione ENTER para continuar");
                                    }
                                    else
                                    {
                                        mostrar_mensagem("Pressione ENTER para continuar");
                                    }
                                    break;

                            case 2: limpar_tela();
                                    printf("Codigo da viatura? ");
                                    scanf("%hu", &codigo_viatura);
                                    getchar();
                                    listar_ocorrencias_atendidas_por_viatura(&lista_ocorrencias, codigo_viatura);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 3: limpar_tela();
                                    printf("Tipo da ocorrencia? ");
                                    fgets(tipo_busca, T_STR, stdin);
                                    retirar_enter(tipo_busca);
                                    formatar_maiuscula(tipo_busca);
                                    listar_ocorrencias_atendidas_por_tipo(&lista_ocorrencias, tipo_busca);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;

                            case 4: limpar_tela();
                                    listar_ocorrencias_atend_data(&lista_ocorrencias);
                                    mostrar_mensagem("Pressione ENTER para continuar");
                                    break;
                            case 5: do
                                    {
                                        limpar_tela();
                                        opc_menu_exportacao = menu_exportacao_dados();
                                        switch(opc_menu_exportacao)
                                        {
                                            case 1: break; // txt
                                            case 2: break; // html
                                            case 3: break; // csv
                                            case 4: break; // todos
                                        }
                                    } while(opc_menu_exportacao != 0);
                                    break;
                        }

                    }while(opc_menu_atendimento != 0);
                    break;
        }

    } while (opc_menu_principal != 0);

    salvar_dados_viaturas(lista_viaturas.primeiro);
    salvar_dados_ocorrencias(lista_ocorrencias.primeiro);

    return 0;
}