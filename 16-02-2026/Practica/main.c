#include <stdio.h>
#include "reactor.h"

int main() {
    Reactor reactor_principal;
    int opcion = 0;
    int temp = 0;
    int offset = 0;
    int guardada = 0;
    int estado = 0;

    estado = crear_reactor(&reactor_principal, 302, 4);
    if (estado != SUCCESS) {
        printf("No se pudo iniciar el reactor (error %d).\n", estado);
        return 1;
    }
    printf("Sensor %d iniciado.\n", reactor_principal.id_sensor);

    do {
        printf("\n=== REACTOR #%d (Lecturas: %d/%d) ===\n", reactor_principal.id_sensor, reactor_principal.cantidad_lecturas, reactor_principal.capacidad_maxima);
        printf("1. Registrar Lectura Directa\n");
        printf("2. Registrar Lectura Calibrada\n");
        printf("3. Evaluar Estabilidad Termica\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                printf("Ingrese temperatura (C): ");
                scanf("%d", &temp);
                estado = registrar_lectura_directa(&reactor_principal, temp, &guardada);
                if (estado == SUCCESS) {
                    printf("Lectura directa: %d C\n", guardada);
                } else if (estado == ERR_SENSOR_FAULT) {
                    printf("Error: Falla de sensor (< -273 C).\n");
                } else {
                    printf("Error: Buffer lleno!\n");
                }
                break;

            case 2:
                printf("Ingrese temperatura cruda (C): ");
                scanf("%d", &temp);
                printf("Ingrese offset calibracion: ");
                scanf("%d", &offset);
                estado = registrar_lectura_calibrada(&reactor_principal, temp, offset, &guardada);
                if (estado == SUCCESS) {
                    printf("Lectura calibrada: %d C\n", guardada);
                } else if (estado == ERR_SENSOR_FAULT) {
                    printf("Error: Falla de sensor tras calibrar.\n");
                } else {
                    printf("Error: Buffer lleno!\n");
                }
                break;

            case 3:
                printf("Ingrese temperatura a evaluar (C): ");
                scanf("%d", &temp);
                printf("Estabilidad termica: %d\n", evaluar_estabilidad_termica(temp));
                break;

            case 0:
                break;

            default:
                printf("Opcion invalida.\n");
                break;
        }
    } while (opcion != 0);

    destruir_reactor(&reactor_principal);
    return 0;
}