#include "../include/utils.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>

void limpar_tela()
{
    system("clear");
}

void formatar_maiuscula(char *str)
{
    for (int i = 0; i < strlen(str); i++) {
        *(str+i) = toupper(*(str+i));
    }
}

void retirar_enter(char *str)
{
    *(str+strlen(str)-1) = '\0';
}

void mostrar_mensagem(char *mensagem)
{
    printf("\n*** %s ***\n", mensagem);
    getchar();
}