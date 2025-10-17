#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    FILE *archivo;
    int gruas, i,j;
    int num_gruas, x, y, r;

    srand(time(NULL));  // Inicializa la semilla aleatoria

    gruas = (rand() % 15) + 1;  // Número aleatorio entre 1 y 15

    archivo = fopen("entrada.txt", "w");
    if (archivo == NULL) {
        printf("No se pudo crear el archivo.\n");
        return 1;
    }

    fprintf(archivo, "%d\n", gruas);

    for (i = 0; i < gruas; i++) {
        num_gruas = (rand() % 15) + 1;
        fprintf(archivo, "%d\n", num_gruas);

        for (j=0; j<num_gruas; j++){
        x = (rand() % 20001)-10000;               // Coordenada x
        y = (rand() % 20001)-10000;               // Coordenada y
        r = (rand() % 5000) + 1;                    // Radio entre 1 y 5000

        fprintf(archivo, "%d %d %d\n", x, y, r);}
    }

    fclose(archivo);
    printf("Archivo 'entrada.txt' generado con %d gruas.\n", gruas);

    return 0;
}
