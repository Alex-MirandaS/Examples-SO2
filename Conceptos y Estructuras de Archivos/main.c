#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARCHIVOS 20
#define MAX_USUARIOS 5
#define MAX_NOMBRE 30

// ==================== ESTRUCTURAS ====================

// Estructura para archivo individual
typedef struct {
    char nombre[MAX_NOMBRE];
} Archivo;

// --- Directorio de nivel único ---
Archivo directorioUnico[MAX_ARCHIVOS];
int totalArchivos = 0;

// --- Directorio de dos niveles ---
typedef struct {
    char usuario[MAX_NOMBRE];
    Archivo archivos[MAX_ARCHIVOS];
    int n;
} DirectorioUsuario;

DirectorioUsuario sistema[MAX_USUARIOS];
int totalUsuarios = 0;

// ==================== FUNCIONES NIVEL ÚNICO ====================
void crearArchivoUnico() {
    if (totalArchivos >= MAX_ARCHIVOS) {
        printf("Directorio lleno.\n");
        return;
    }
    char nombre[MAX_NOMBRE];
    printf("Nombre del archivo: ");
    scanf("%s", nombre);

    for (int i = 0; i < totalArchivos; i++) {
        if (strcmp(directorioUnico[i].nombre, nombre) == 0) {
            printf("Ya existe un archivo llamado '%s'.\n", nombre);
            return;
        }
    }
    strcpy(directorioUnico[totalArchivos++].nombre, nombre);
    printf("Archivo '%s' creado.\n", nombre);
}

void listarArchivosUnico() {
    printf("\nArchivos en el directorio:\n");
    if (totalArchivos == 0) {
        printf("  (sin archivos)\n");
        return;
    }
    for (int i = 0; i < totalArchivos; i++)
        printf("  - %s\n", directorioUnico[i].nombre);
}

void eliminarArchivoUnico() {
    char nombre[MAX_NOMBRE];
    printf("Nombre del archivo a eliminar: ");
    scanf("%s", nombre);
    for (int i = 0; i < totalArchivos; i++) {
        if (strcmp(directorioUnico[i].nombre, nombre) == 0) {
            for (int j = i; j < totalArchivos - 1; j++)
                directorioUnico[j] = directorioUnico[j + 1];
            totalArchivos--;
            printf("Archivo '%s' eliminado.\n", nombre);
            return;
        }
    }
    printf("Archivo no encontrado.\n");
}

void menuUnico() {
    int op;
    do {
        printf("\n=== DIRECTORIO DE NIVEL ÚNICO ===\n");
        printf("1. Crear archivo\n");
        printf("2. Listar archivos\n");
        printf("3. Eliminar archivo\n");
        printf("0. Volver al menú principal\n");
        printf("Opcion: ");
        scanf("%d", &op);
        switch (op) {
            case 1: crearArchivoUnico(); break;
            case 2: listarArchivosUnico(); break;
            case 3: eliminarArchivoUnico(); break;
            case 0: printf("Regresando al menú principal...\n"); break;
            default: printf("Opción inválida.\n");
        }
    } while (op != 0);
}

// ==================== FUNCIONES DOS NIVELES ====================
int buscarUsuario(char *nombre) {
    for (int i = 0; i < totalUsuarios; i++)
        if (strcmp(sistema[i].usuario, nombre) == 0) return i;
    return -1;
}

void crearUsuario() {
    if (totalUsuarios >= MAX_USUARIOS) {
        printf("No se pueden agregar más usuarios.\n");
        return;
    }
    char nombre[MAX_NOMBRE];
    printf("Nombre del usuario: ");
    scanf("%s", nombre);
    if (buscarUsuario(nombre) != -1) {
        printf("El usuario ya existe.\n");
        return;
    }
    strcpy(sistema[totalUsuarios].usuario, nombre);
    sistema[totalUsuarios].n = 0;
    totalUsuarios++;
    printf("Usuario '%s' creado.\n", nombre);
}

void crearArchivoUsuario() {
    char usuario[MAX_NOMBRE], archivo[MAX_NOMBRE];
    printf("Usuario: ");
    scanf("%s", usuario);
    int idx = buscarUsuario(usuario);
    if (idx == -1) {
        printf("Usuario no encontrado.\n");
        return;
    }
    if (sistema[idx].n >= MAX_ARCHIVOS) {
        printf("Directorio de '%s' lleno.\n", usuario);
        return;
    }
    printf("Nombre del archivo: ");
    scanf("%s", archivo);
    strcpy(sistema[idx].archivos[sistema[idx].n++].nombre, archivo);
    printf("Archivo '%s/%s' creado.\n", usuario, archivo);
}

void listarSistema() {
    printf("\n=== ESTRUCTURA DE DIRECTORIOS ===\n");
    if (totalUsuarios == 0) {
        printf("  (no hay usuarios registrados)\n");
        return;
    }
    for (int i = 0; i < totalUsuarios; i++) {
        printf("Usuario: %s\n", sistema[i].usuario);
        if (sistema[i].n == 0) {
            printf("   (sin archivos)\n");
        } else {
            for (int j = 0; j < sistema[i].n; j++)
                printf("   - %s\n", sistema[i].archivos[j].nombre);
        }
    }
}

void menuDosNiveles() {
    int op;
    do {
        printf("\n=== DIRECTORIO DE DOS NIVELES ===\n");
        printf("1. Crear usuario\n");
        printf("2. Crear archivo para un usuario\n");
        printf("3. Listar estructura completa\n");
        printf("0. Volver al menú principal\n");
        printf("Opcion: ");
        scanf("%d", &op);
        switch (op) {
            case 1: crearUsuario(); break;
            case 2: crearArchivoUsuario(); break;
            case 3: listarSistema(); break;
            case 0: printf("↩️  Regresando al menú principal...\n"); break;
            default: printf("Opción inválida.\n");
        }
    } while (op != 0);
}

// ==================== MENÚ PRINCIPAL ====================
int main() {
    int opcion;
    do {
        printf("\n======================================\n");
        printf(" SISTEMA DE ESTRUCTURAS DE DIRECTORIOS\n");
        printf("======================================\n");
        printf("1. Directorio de Nivel Único\n");
        printf("2. Directorio de Dos Niveles\n");
        printf("0. Salir\n");
        printf("Seleccione una opción: ");
        scanf("%d", &opcion);
        switch (opcion) {
            case 1: menuUnico(); break;
            case 2: menuDosNiveles(); break;
            case 0: printf("Saliendo del programa...\n"); break;
            default: printf("Opción inválida.\n");
        }
    } while (opcion != 0);
    return 0;
}
