#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main(void) {

#define NUM_GIOCATTOLI 10

        int pipeAB[2];
        int pipeBC[2];

        pipe(pipeAB);
        pipe(pipeBC);

        srand(time(NULL));      //n casuali


        if (fork() == 0) {      //nel figlio Elfo A
            close(pipeAB[0]); // scrive solo
            close(pipeBC[0]);       //Elfo A non usa pipeBC
            close(pipeBC[1]);

            for (int i = 0; i < NUM_GIOCATTOLI; i++) {          //produce 10 giocattoli  l'Elfo A
                int peso = rand() % 20 + 1;
                printf("Elfo A: invio giocattolo da %d kg\n", peso);
                write(pipeAB[1], &peso, sizeof(int));           //invia il peso all'Elfo B con la pipe
                sleep(1);
            }

            close(pipeAB[1]);
            exit(0);
        }



        if (fork() == 0) {
            close(pipeAB[1]); // legge solo
            close(pipeBC[0]);

            int peso;
            while (read(pipeAB[0], &peso, sizeof(int)) > 0) {
                if (peso <= 15) {
                    printf("Elfo B: giocattolo da %d kg accettato\n", peso);
                    write(pipeBC[1], &peso, sizeof(int));
                } else {
                    printf("Elfo B: giocattolo da %d kg scartato\n", peso);
                }
            }

            close(pipeAB[0]);
            close(pipeBC[1]);
            exit(0);
        }



        //Elfo C
        close(pipeAB[0]);
        close(pipeAB[1]);
        close(pipeBC[1]);

        int peso;
        int peso_totale = 0;
        int count = 0;

        while (read(pipeBC[0], &peso, sizeof(int)) > 0) {
            printf("Elfo C: ricevuto giocattolo da %d kg\n", peso);
            peso_totale += peso;
            count++;
        }

        printf("\nPeso totale della slitta: %d kg con %d giocattoli\n",
               peso_totale, count);
        
        wait(NULL);
        wait(NULL);
    return 0;
}