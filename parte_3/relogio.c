#include <stdio.h>
#include <time.h>
#include <unistd.h>

int main() {
    while (1) {  // Loop infinito
        time_t agora; // criamos essa variável 'agora' do tipo 'time_t'
        struct tm *horario; // criamos o struct 'tm', sendo apontado por 'horario'

        time(&agora);  // funcao que recebe o endereço de 'agora', escrevendo ali o horário atual em segundos. (numero de segundos des do primeiro de janeiro de 1970...
        horario = localtime(&agora);  // Transformamos aquele numero de segundos para algo mais legivel (ano, mes, dia, ... minutos, segundos; Salvos então dentro do struct tm apontado por 'horario'

        printf("\r%02d:%02d:%02d",  // fazemos a string formatada, com três variaveis de digitos, separados por ':', declarados respectivamente abaixo
               horario->tm_hour, // Cada uma sendo um campo do struct apontado por 'horario'
               horario->tm_min,
               horario->tm_sec);

        fflush(stdout); // a string gerada por printf pode ficar 'esperando' em um buffer, fflush(stdout) força que esse buffer seja 'esvaziado' ( nesse caso escrito no terminal ) imediatamente
        sleep(1); // Funcao que pausa o programa por um segundo
    }

    return 0;
}

