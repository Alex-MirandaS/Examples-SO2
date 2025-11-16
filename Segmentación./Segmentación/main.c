#include <stdio.h>
#include <stdlib.h>

#define MAX_SEGMENTOS 10

typedef struct {
    unsigned base;
    unsigned limite;
    char nombre[30];
} Segmento;

Segmento tabla[MAX_SEGMENTOS];
int n = 0;

void agregarSegmento() {
    if (n >= MAX_SEGMENTOS) {
        printf("⚠️  Tabla llena.\n");
        return;
    }
    printf("Nombre del segmento: ");
    scanf("%s", tabla[n].nombre);
    printf("Direccion base: ");
    scanf("%u", &tabla[n].base);
    printf("Limite (tamano): ");
    scanf("%u", &tabla[n].limite);
    n++;
    printf("Segmento agregado correctamente.\n");
}

void mostrarTabla() {
    printf("\n=== Tabla de Segmentos ===\n");
    for (int i = 0; i < n; i++) {
        printf("[%d] %-10s | Base: %5u | Limite: %5u\n",
               i, tabla[i].nombre, tabla[i].base, tabla[i].limite);
    }
}

void accederMemoria() {
    unsigned s, d;
    printf("Segmento (indice): ");
    scanf("%u", &s);
    printf("Desplazamiento: ");
    scanf("%u", &d);
    if (s >= n) {
        printf("Segmento inexistente.\n");
        return;
    }
    if (d >= tabla[s].limite) {
        printf("Error: Segmentation fault en '%s'\n", tabla[s].nombre);
        return;
    }
    unsigned fisica = tabla[s].base + d;
    printf("Acceso correcto a '%s'. Direccion fisica: %u\n",
           tabla[s].nombre, fisica);
}

int main() {
    int op;
    do {
        printf("\n=== MENU SEGMENTACION PURA ===\n");
        printf("1. Agregar segmento\n");
        printf("2. Mostrar tabla de segmentos\n");
        printf("3. Acceder a memoria\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        scanf("%d", &op);
        switch (op) {
            case 1: agregarSegmento(); break;
            case 2: mostrarTabla(); break;
            case 3: accederMemoria(); break;
            case 0: printf("Saliendo...\n"); break;
            default: printf("Opcion invalida.\n");
        }
    } while (op != 0);
    return 0;
}
