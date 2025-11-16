#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HOLES 100
#define MEM_SIZE 1000  // Memoria total de ejemplo

typedef struct {
    int start;
    int size;
} Hole;

typedef struct {
    Hole h[MAX_HOLES];
    int n;
} HoleList;

typedef struct {
    int pid;
    int start;
    int size;
} Allocation;

// Inicializa la memoria con un solo hueco libre
void init_holes(HoleList *L) {
    L->n = 1;
    L->h[0].start = 0;
    L->h[0].size = MEM_SIZE;
}

// Mostrar el estado actual de los huecos
void print_holes(HoleList *L) {
    printf("\nHuecos libres:\n");
    for (int i = 0; i < L->n; ++i)
        printf("  #%d -> Inicio: %d, Tamaño: %d\n", i, L->h[i].start, L->h[i].size);
    printf("\n");
}

// Mostrar las asignaciones actuales
void print_allocations(Allocation *A, int n) {
    printf("\nAsignaciones activas:\n");
    for (int i = 0; i < n; ++i)
        printf("  PID %d -> Inicio: %d, Tamaño: %d\n", A[i].pid, A[i].start, A[i].size);
    printf("\n");
}

// Algoritmo FIRST-FIT
int first_fit_allocate(HoleList *L, int req_size) {
    for (int i = 0; i < L->n; ++i) {
        if (L->h[i].size >= req_size) {
            int addr = L->h[i].start;
            if (L->h[i].size == req_size) {
                // eliminar hueco exacto
                for (int j = i; j + 1 < L->n; ++j)
                    L->h[j] = L->h[j+1];
                L->n--;
            } else {
                L->h[i].start += req_size;
                L->h[i].size  -= req_size;
            }
            return addr;
        }
    }
    return -1; // fallo
}

// Algoritmo NEXT-FIT
int next_fit_allocate(HoleList *L, int req_size, int *last_index) {
    if (L->n == 0) return -1;
    int start_idx = (*last_index + 1) % L->n;
    int i = start_idx;
    do {
        if (L->h[i].size >= req_size) {
            int addr = L->h[i].start;
            if (L->h[i].size == req_size) {
                for (int j = i; j + 1 < L->n; ++j)
                    L->h[j] = L->h[j+1];
                L->n--;
                if (*last_index >= L->n)
                    *last_index = L->n - 1;
            } else {
                L->h[i].start += req_size;
                L->h[i].size  -= req_size;
                *last_index = i;
            }
            return addr;
        }
        i = (i + 1) % L->n;
    } while (i != start_idx);
    return -1;
}

// Liberar un bloque de memoria
void deallocate(HoleList *L, Allocation *A, int *n, int pid) {
    for (int i = 0; i < *n; ++i) {
        if (A[i].pid == pid) {
            // Crear un nuevo hueco
            L->h[L->n].start = A[i].start;
            L->h[L->n].size  = A[i].size;
            L->n++;

            // Eliminar del arreglo de asignaciones
            for (int j = i; j + 1 < *n; ++j)
                A[j] = A[j+1];
            (*n)--;

            printf("→ Proceso %d liberado.\n", pid);
            return;
        }
    }
    printf("⚠️ No se encontró el PID %d.\n", pid);
}

// Menú principal
int main() {
    HoleList holes_first, holes_next;
    Allocation allocs[100];
    int alloc_count = 0;
    int last_index_next = -1;

    init_holes(&holes_first);
    init_holes(&holes_next);

    int choice;
    do {
        printf("=== SIMULADOR DE ASIGNACIÓN DE MEMORIA ===\n");
        printf("1. Mostrar huecos\n");
        printf("2. Asignar proceso (comparar First-Fit y Next-Fit)\n");
        printf("3. Liberar proceso\n");
        printf("4. Mostrar asignaciones\n");
        printf("0. Salir\n");
        printf("Seleccione una opción: ");
        scanf("%d", &choice);

        if (choice == 1) {
            print_holes(&holes_first);
        }
        else if (choice == 2) {
            int pid, size;
            printf("PID del proceso: ");
            scanf("%d", &pid);
            printf("Tamaño a asignar: ");
            scanf("%d", &size);

            // Copiamos estado para comparar ambos
            HoleList temp_first = holes_first;
            HoleList temp_next  = holes_next;

            int addr1 = first_fit_allocate(&temp_first, size);
            int addr2 = next_fit_allocate(&temp_next, size, &last_index_next);

            printf("\n[RESULTADOS DE COMPARACIÓN]\n");
            if (addr1 != -1)
                printf("First-Fit asignó en dirección: %d\n", addr1);
            else
                printf("First-Fit: Memoria insuficiente\n");

            if (addr2 != -1)
                printf("Next-Fit asignó en dirección: %d\n", addr2);
            else
                printf("Next-Fit: Memoria insuficiente\n");

            // Aplicamos al modelo real (Next-Fit)
            if (addr2 != -1) {
                allocs[alloc_count].pid = pid;
                allocs[alloc_count].start = addr2;
                allocs[alloc_count].size = size;
                alloc_count++;
                holes_next = temp_next;
                holes_first = temp_first;
            }

            printf("\n");
        }
        else if (choice == 3) {
            int pid;
            printf("PID a liberar: ");
            scanf("%d", &pid);
            deallocate(&holes_first, allocs, &alloc_count, pid);
            deallocate(&holes_next, allocs, &alloc_count, pid);
        }
        else if (choice == 4) {
            print_allocations(allocs, alloc_count);
        }
    } while (choice != 0);

    printf("Finalizando simulación...\n");
    return 0;
}
