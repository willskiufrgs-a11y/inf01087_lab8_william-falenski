#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

// Le um numero inteiro informado pelo usuario
int ler_numero(unsigned long long *numero) {
    char entrada[128];
    char *fim;

    if (fgets(entrada, sizeof(entrada), stdin) == NULL)
        return 0;

    errno = 0;

    char *inicio = entrada;
    while (isspace((unsigned char)*inicio))
        inicio++;

    if (*inicio == '-')
        return -1;

    unsigned long long valor = strtoull(inicio, &fim, 10);

    if (inicio == fim || errno == ERANGE)
        return -1;

    while (isspace((unsigned char)*fim))
        fim++;

    if (*fim != '\0')
        return -1;

    *numero = valor;
    return 1;
}

// Exibe o tempo restante
void exibir_tempo(unsigned long long segundos) {
    unsigned long long horas = segundos / 3600;
    unsigned long long minutos = (segundos % 3600) / 60;
    unsigned long long seg = segundos % 60;

    printf("\rTempo restante: %02llu:%02llu:%02llu",
           horas, minutos, seg);

    fflush(stdout);
}

// Executa o timer
void iniciar_timer(unsigned long long total) {
    printf("\nIniciando timer...\n");

    while (total > 0) {
        exibir_tempo(total);
        sleep(1);
        total--;
    }

    exibir_tempo(0);

    printf("\n\nTEMPO ESGOTADO!\n");

    // Alerta sonoro
    printf("\a\a\a");
    fflush(stdout);
}

int main() {
    unsigned long long opcao, quantidade;
    unsigned long long multiplicador;
    int resultado;

    while (1) {
        printf("\n============================\n");
        printf("       TIMER EM C\n");
        printf("============================\n");
        printf("1 - Segundos\n");
        printf("2 - Minutos\n");
        printf("3 - Horas\n");
        printf("0 - Sair\n");
        printf("============================\n");
        printf("Escolha uma opcao: ");

        resultado = ler_numero(&opcao);

        if (resultado == 0)
            break;

        if (resultado < 0 || opcao > 3) {
            printf("\nOpcao invalida!\n");
            continue;
        }

        if (opcao == 0) {
            printf("\nEncerrando timer...\n");
            break;
        }

        // Define a unidade de tempo
        switch (opcao) {
            case 1:
                multiplicador = 1;
                printf("\nQuantidade de segundos: ");
                break;

            case 2:
                multiplicador = 60;
                printf("\nQuantidade de minutos: ");
                break;

            case 3:
                multiplicador = 3600;
                printf("\nQuantidade de horas: ");
                break;
        }

        resultado = ler_numero(&quantidade);

        if (resultado == 0)
            break;

        if (resultado < 0 || quantidade == 0 ||
            quantidade > ULLONG_MAX / multiplicador) {
            printf("\nValor invalido!\n");
            continue;
        }

        // Converte tudo para segundos
        unsigned long long total = quantidade * multiplicador;

        iniciar_timer(total);

        printf("\nTimer finalizado!\n");
    }

    return 0;
}

