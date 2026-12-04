#include "../include/menus.h"
#include "../include/utils.h"

int main()
{
    int opc_menu_principal, opc_menu_viaturas,
        opc_menu_ocorrencias, opc_menu_atend_ocorrencias, opc_menu_exportacao;

    do{
        limpar_tela();
        opc_menu_principal = menu_principal();
        switch(opc_menu_principal)
        {
        case 1: do{
                    limpar_tela();
                    opc_menu_viaturas = menu_viaturas();
                    switch(opc_menu_viaturas)
                    {
                    case 1: 
                            break;
                    case 2: break;
                    case 3: break;
                    case 4: break;
                    case 5: break;
                    case 6: break;
                    case 7: do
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
                }while(opc_menu_viaturas != 0);
                break;

        case 2: do{
                    limpar_tela();
                    opc_menu_ocorrencias = menu_ocorrencias();
                    switch(opc_menu_ocorrencias)
                    {
                    case 1: 
                            break;
                    case 2: break;
                    case 3: break;
                    case 4: break;
                    case 5: break;
                    case 6: break;
                    case 7: do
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
                }while(opc_menu_ocorrencias != 0);
                break;

        case 3: do{
                    limpar_tela();
                    opc_menu_atend_ocorrencias = menu_atendimento();
                    switch(opc_menu_atend_ocorrencias)
                    {
                    case 1: 
                            break;
                    case 2: break;
                    case 3: break;
                    case 4: break;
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
                }while(opc_menu_atend_ocorrencias != 0);
                break;
        }
    }while(opc_menu_principal != 0);


    return 0;
}