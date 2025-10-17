#include <stdio.h>
#include <stdlib.h>

#define MAX_G 15

// Estructura para representar una grúa
typedef struct {
    int x, y, r;
} Grua;

// Función para verificar si dos grúas colisionan
char colisionan(Grua a, Grua b) {
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    unsigned int distancia2 = dx * dx + dy * dy;        // Distancia entre centros al cuadrado
    unsigned int suma_r = a.r + b.r;
    unsigned int suma_r2 = suma_r * suma_r;             // (r1 + r2)^2
    return distancia2 <= suma_r2;                       // Devuelve 1 si colisionan, 0 si no
}

// Función para calcular la suma de r² de las grúas activas según la máscara
int calcularSumaArea(Grua gruas[], int C, int mascara) {
    int suma = 0;
    for (int i = 0; i < C; i++) {
        if (mascara & (1 << i)) {
            suma += gruas[i].r * gruas[i].r;
        }
    }
    return suma;
}

int main() {
    // Ejecutar generador externo si hace falta
    system("generador_aleatorio.exe");

    FILE *entrada = fopen("entrada.txt", "r");
    FILE *salida = fopen("salida.txt", "w");

    if (!entrada || !salida) {
        printf("No se pudo abrir o generar el archivo.\n");
        return 1;
    }

    int Cp; // Cantidad de casos de prueba
    fscanf(entrada, "%d", &Cp);

    Grua gruas[MAX_G];

    for (int caso = 0; caso < Cp; caso++) {
        int C;  // Cantidad de grúas para este caso
        fscanf(entrada, "%d", &C);



        for (int i = 0; i < C; i++) {
            fscanf(entrada, "%d %d %d", &gruas[i].x, &gruas[i].y, &gruas[i].r);
        }

        int mejor_area_cuadrada = 0;
        int total_combinaciones = 1 << C;

        for (int mascara = 1; mascara < total_combinaciones; mascara++) {
            int ok = 1;

            // Verificar colisiones entre grúas activas en esta combinación
            for (int i = 0; i < C; i++) {
                if (!(mascara & (1 << i))) continue;
                for (int j = i + 1; j < C; j++) {
                    if (!(mascara & (1 << j))) continue;
                    if (colisionan(gruas[i], gruas[j])) {
                        ok = 0;
                        break;
                    }
                }
                if (!ok) break;
            }

            // Si no colisionan, calcular el área total cubierta
            if (ok) {
                int suma = calcularSumaArea(gruas, C, mascara);
                if (suma > mejor_area_cuadrada) {
                    mejor_area_cuadrada = suma;
                }
            }
        }

        // Mostrar y escribir resultado
        printf("%d\n", mejor_area_cuadrada);
        fprintf(salida, "%d\n", mejor_area_cuadrada);
    }

    fclose(entrada);
    fclose(salida);

    return 0;
}
