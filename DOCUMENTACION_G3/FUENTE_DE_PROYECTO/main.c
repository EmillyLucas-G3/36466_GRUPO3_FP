#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define CARPETA "ALFALINK_ISP_CRUD"
#define ARCHIVO "ALFALINK_ISP_CRUD/CLIENTES_ALFALINK.txt"

typedef struct {
    int codigo;
    char nombre[50];
    char telefono[15];
    char plan[20];
    float mensualidad;
    int dia_pago;
    char estado[15];
} Cliente;

void crearCarpeta(void);
void limpiarBuffer(void);
int validarTelefono(char tel[]);
void registrarCliente(void);
void mostrarClientes(void);
void buscarCliente(void);
void modificarCliente(void);
void eliminarCliente(void);
void registrarPago(void);
void filtrarPorEstado(char estadoBuscado[], char titulo[]);

int main() {
    int opcion;
    crearCarpeta();

    do {
        printf("\n========================================\n");
        printf("              ALFALINK ISP\n");
        printf("       CONTROL DE CLIENTES Y PAGOS\n");
        printf("========================================\n\n");
        printf("             MENU PRINCIPAL\n\n");
        printf("1. Registrar cliente\n");
        printf("2. Mostrar clientes\n");
        printf("3. Buscar cliente\n");
        printf("4. Modificar cliente\n");
        printf("5. Eliminar cliente\n");
        printf("6. Registrar pago\n");
        printf("7. Clientes puntuales\n");
        printf("8. Clientes morosos\n");
        printf("9. Clientes pendientes\n");
        printf("10. Salir\n\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        limpiarBuffer();

        switch (opcion) {
            case 1: registrarCliente(); break;
            case 2: mostrarClientes(); break;
            case 3: buscarCliente(); break;
            case 4: modificarCliente(); break;
            case 5: eliminarCliente(); break;
            case 6: registrarPago(); break;
            case 7: filtrarPorEstado("PUNTUAL", "CLIENTES PUNTUALES"); break;
            case 8: filtrarPorEstado("MOROSO", "CLIENTES MOROSOS"); break;
            case 9: filtrarPorEstado("PENDIENTE", "CLIENTES PENDIENTES"); break;
            case 10: printf("\nSaliendo del sistema ALFALINK ISP...\n"); break;
            default: printf("\nOpcion no valida. Intente de nuevo.\n");
        }
    } while (opcion != 10);

    return 0;
}

void crearCarpeta(void) {
    _mkdir(CARPETA);
}

void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int validarTelefono(char tel[]) {
    int i;
    if (strlen(tel) != 10) return 0;
    for (i = 0; i < 10; i++) {
        if (!isdigit(tel[i])) return 0;
    }
    return 1;
}

void registrarCliente(void) {
    FILE *archivo;
    Cliente c;

    printf("\n----------------------------------------\n");
    printf("          REGISTRO DE CLIENTES\n");
    printf("----------------------------------------\n\n");

    printf("Ingrese codigo del cliente: ");
    scanf("%d", &c.codigo);
    limpiarBuffer();

    printf("Ingrese nombre completo: ");
    fgets(c.nombre, sizeof(c.nombre), stdin);
    c.nombre[strcspn(c.nombre, "\n")] = '\0';

    do {
        printf("Ingrese telefono (10 digitos): ");
        scanf("%14s", c.telefono);
        limpiarBuffer();
        if (!validarTelefono(c.telefono))
            printf("ERROR: El telefono debe tener 10 numeros.\n");
    } while (!validarTelefono(c.telefono));

    printf("Ingrese plan de internet (Basico/Premium): ");
    fgets(c.plan, sizeof(c.plan), stdin);
    c.plan[strcspn(c.plan, "\n")] = '\0';

    printf("Ingrese valor mensual: ");
    scanf("%f", &c.mensualidad);
    limpiarBuffer();

    do {
        printf("Ingrese dia de pago (1-31): ");
        scanf("%d", &c.dia_pago);
        limpiarBuffer();
        if (c.dia_pago < 1 || c.dia_pago > 31)
            printf("ERROR: El dia debe estar entre 1 y 31.\n");
    } while (c.dia_pago < 1 || c.dia_pago > 31);

    strcpy(c.estado, "PENDIENTE");

    archivo = fopen(ARCHIVO, "a");
    if (archivo == NULL) {
        printf("ERROR: No se pudo abrir el archivo.\n");
        return;
    }

    fprintf(archivo, "%d|%s|%s|%s|%.2f|%d|%s\n",
            c.codigo, c.nombre, c.telefono, c.plan,
            c.mensualidad, c.dia_pago, c.estado);

    fclose(archivo);
    printf("\nCliente registrado y guardado correctamente.\n");
}

void mostrarClientes(void) {
    FILE *archivo;
    Cliente c;
    int hayDatos = 0;

    printf("\n========================================\n");
    printf("       LISTA DE CLIENTES ALFALINK\n");
    printf("========================================\n\n");

    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL) {
        printf("Aun no hay clientes registrados en el archivo.\n");
        return;
    }

    while (fscanf(archivo, "%d|%49[^|]|%14[^|]|%19[^|]|%f|%d|%14[^\n]\n",
                  &c.codigo, c.nombre, c.telefono, c.plan,
                  &c.mensualidad, &c.dia_pago, c.estado) == 7) {
        printf("Codigo: %d\n", c.codigo);
        printf("Nombre: %s\n", c.nombre);
        printf("Telefono: %s\n", c.telefono);
        printf("Plan: %s\n", c.plan);
        printf("Mensualidad: $%.2f\n", c.mensualidad);
        printf("Dia de pago: %d\n", c.dia_pago);
        printf("Estado: %s\n", c.estado);
        printf("----------------------------------------\n\n");
        hayDatos = 1;
    }

    if (!hayDatos) printf("El archivo esta vacio.\n");
    fclose(archivo);
}
void buscarCliente(void) {
    FILE *archivo;
    Cliente c;
    int codBuscar, encontrado = 0;

    printf("\n----------------------------------------\n");
    printf("            BUSCAR CLIENTE\n");
    printf("----------------------------------------\n\n");
    printf("Ingrese codigo del cliente: ");
    scanf("%d", &codBuscar);
    limpiarBuffer();

    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL) {
        printf("No existe el archivo de clientes.\n");
        return;
    }

    while (fscanf(archivo, "%d|%49[^|]|%14[^|]|%19[^|]|%f|%d|%14[^\n]\n",
                  &c.codigo, c.nombre, c.telefono, c.plan,
                  &c.mensualidad, &c.dia_pago, c.estado) == 7) {
        if (c.codigo == codBuscar) {
            printf("\nCliente encontrado:\n");
            printf("Nombre: %s\n", c.nombre);
            printf("Telefono: %s\n", c.telefono);
            printf("Plan: %s\n", c.plan);
            printf("Mensualidad: $%.2f\n", c.mensualidad);
            printf("Dia de pago: %d\n", c.dia_pago);
            printf("Estado: %s\n", c.estado);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) printf("\nCliente con codigo %d no encontrado.\n", codBuscar);
    fclose(archivo);
}

void modificarCliente(void) {
    FILE *archivo;
    Cliente lista[100];
    int total = 0, i, codBuscar, encontrado = 0;

    printf("\n----------------------------------------\n");
    printf("           MODIFICAR CLIENTE\n");
    printf("----------------------------------------\n\n");
    printf("Ingrese codigo del cliente a modificar: ");
    scanf("%d", &codBuscar);
    limpiarBuffer();

    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL) {
        printf("No existe el archivo de clientes.\n");
        return;
    }

    while (fscanf(archivo, "%d|%49[^|]|%14[^|]|%19[^|]|%f|%d|%14[^\n]\n",
                  &lista[total].codigo, lista[total].nombre, lista[total].telefono,
                  lista[total].plan, &lista[total].mensualidad,
                  &lista[total].dia_pago, lista[total].estado) == 7) {
        total++;
    }
    fclose(archivo);

    for (i = 0; i < total; i++) {
        if (lista[i].codigo == codBuscar) {
            printf("\nCliente actual: %s\n", lista[i].nombre);
            printf("Ingrese nuevo nombre completo: ");
            fgets(lista[i].nombre, sizeof(lista[i].nombre), stdin);
            lista[i].nombre[strcspn(lista[i].nombre, "\n")] = '\0';

            do {
                printf("Ingrese nuevo telefono (10 digitos): ");
                scanf("%14s", lista[i].telefono);
                limpiarBuffer();
                if (!validarTelefono(lista[i].telefono))
                    printf("ERROR: El telefono debe tener 10 numeros.\n");
            } while (!validarTelefono(lista[i].telefono));

            printf("Ingrese nuevo plan de internet: ");
            fgets(lista[i].plan, sizeof(lista[i].plan), stdin);
            lista[i].plan[strcspn(lista[i].plan, "\n")] = '\0';

            printf("Ingrese nueva mensualidad: ");
            scanf("%f", &lista[i].mensualidad);
            limpiarBuffer();

            do {
                printf("Ingrese nuevo dia de pago (1-31): ");
                scanf("%d", &lista[i].dia_pago);
                limpiarBuffer();
            } while (lista[i].dia_pago < 1 || lista[i].dia_pago > 31);

            encontrado = 1;
            break;
        }
    }

    if (encontrado) {
        archivo = fopen(ARCHIVO, "w");
        for (i = 0; i < total; i++) {
            fprintf(archivo, "%d|%s|%s|%s|%.2f|%d|%s\n",
                    lista[i].codigo, lista[i].nombre, lista[i].telefono,
                    lista[i].plan, lista[i].mensualidad,
                    lista[i].dia_pago, lista[i].estado);
        }
        fclose(archivo);
        printf("\nDatos modificados y guardados en el archivo.\n");
    } else {
        printf("\nCliente no encontrado.\n");
    }
}
void eliminarCliente(void) {
    FILE *archivo;
    Cliente lista[100];
    int total = 0, i, codBuscar, encontrado = 0;
    char confirmar;

    printf("\n----------------------------------------\n");
    printf("            ELIMINAR CLIENTE\n");
    printf("----------------------------------------\n\n");
    printf("Ingrese codigo del cliente a eliminar: ");
    scanf("%d", &codBuscar);
    limpiarBuffer();

    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL) {
        printf("No existe el archivo de clientes.\n");
        return;
    }

    while (fscanf(archivo, "%d|%49[^|]|%14[^|]|%19[^|]|%f|%d|%14[^\n]\n",
                  &lista[total].codigo, lista[total].nombre, lista[total].telefono,
                  lista[total].plan, &lista[total].mensualidad,
                  &lista[total].dia_pago, lista[total].estado) == 7) {
        total++;
    }
    fclose(archivo);

    archivo = fopen(ARCHIVO, "w");
    for (i = 0; i < total; i++) {
        if (lista[i].codigo == codBuscar) {
            printf("Seguro que desea eliminar a %s? (s/n): ", lista[i].nombre);
            scanf(" %c", &confirmar);
            limpiarBuffer();
            if (confirmar == 's' || confirmar == 'S') {
                encontrado = 1;
                continue;
            }
        }
        fprintf(archivo, "%d|%s|%s|%s|%.2f|%d|%s\n",
                lista[i].codigo, lista[i].nombre, lista[i].telefono,
                lista[i].plan, lista[i].mensualidad,
                lista[i].dia_pago, lista[i].estado);
    }
    fclose(archivo);

    if (encontrado) printf("\nCliente eliminado correctamente del archivo.\n");
    else printf("\nNo se elimino ningun registro.\n");
}

void registrarPago(void) {
    FILE *archivo;
    Cliente lista[100];
    int total = 0, i, codBuscar, diaRealizado, encontrado = 0;

    printf("\n----------------------------------------\n");
    printf("           REGISTRO DE PAGOS\n");
    printf("----------------------------------------\n\n");
    printf("Ingrese codigo del cliente: ");
    scanf("%d", &codBuscar);
    limpiarBuffer();

    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL) {
        printf("No existe el archivo de clientes.\n");
        return;
    }

    while (fscanf(archivo, "%d|%49[^|]|%14[^|]|%19[^|]|%f|%d|%14[^\n]\n",
                  &lista[total].codigo, lista[total].nombre, lista[total].telefono,
                  lista[total].plan, &lista[total].mensualidad,
                  &lista[total].dia_pago, lista[total].estado) == 7) {
        total++;
    }
    fclose(archivo);

    for (i = 0; i < total; i++) {
        if (lista[i].codigo == codBuscar) {
            printf("\nCliente: %s\n", lista[i].nombre);
            printf("Mensualidad: $%.2f\n", lista[i].mensualidad);
            printf("Dia limite de pago: %d\n", lista[i].dia_pago);
            printf("Ingrese dia que realizo el pago (1-31): ");
            scanf("%d", &diaRealizado);
            limpiarBuffer();

            if (diaRealizado <= lista[i].dia_pago) {
                strcpy(lista[i].estado, "PUNTUAL");
                printf("\nPago registrado. Estado: PUNTUAL\n");
            } else {
                strcpy(lista[i].estado, "MOROSO");
                printf("\nPago registrado con atraso. Estado: MOROSO\n");
            }
            encontrado = 1;
            break;
        }
    }

    if (encontrado) {
        archivo = fopen(ARCHIVO, "w");
        for (i = 0; i < total; i++) {
            fprintf(archivo, "%d|%s|%s|%s|%.2f|%d|%s\n",
                    lista[i].codigo, lista[i].nombre, lista[i].telefono,
                    lista[i].plan, lista[i].mensualidad,
                    lista[i].dia_pago, lista[i].estado);
        }
        fclose(archivo);
    } else {
        printf("\nCliente no encontrado.\n");
    }
}

void filtrarPorEstado(char estadoBuscado[], char titulo[]) {
    FILE *archivo;
    Cliente c;
    int encontrado = 0;

    printf("\n========================================\n");
    printf("           %s\n", titulo);
    printf("========================================\n\n");

    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL) {
        printf("No existe el archivo de clientes.\n");
        return;
    }

    while (fscanf(archivo, "%d|%49[^|]|%14[^|]|%19[^|]|%f|%d|%14[^\n]\n",
                  &c.codigo, c.nombre, c.telefono, c.plan,
                  &c.mensualidad, &c.dia_pago, c.estado) == 7) {
        if (strcmp(c.estado, estadoBuscado) == 0) {
            printf("Codigo: %d | Nombre: %s | Plan: %s | Mensualidad: $%.2f\n",
                   c.codigo, c.nombre, c.plan, c.mensualidad);
            encontrado = 1;
        }
    }

    if (!encontrado) printf("No hay clientes en estado %s.\n", estadoBuscado);
    fclose(archivo);
}
