#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "usuarios.h"
#include "log.h"

//OCHOA PEREZ ENMANUEL IGNACIO
//CHUNG VELASTEGUI KENNY NOE

int main() {
    Usuario nuevoUsuario;
    //Al iniciar el programa carga todos los usuarios en memoria
    cargar_usuarios() ;

    char o; 

    do {
        printf("\n==========================================\n");
        printf("    SISTEMA DE GESTION DE USUARIOS LINUX    \n");
        printf("==========================================\n");
        printf("[1] Crear usuario\n");
        printf("[2] Listar todos los usuarios\n");
        printf("[3] Modificar usuario\n");
        printf("[4] Bloquear / Desbloquear usuario\n");
        printf("[5] Eliminar usuario\n");
        printf("[0] Salir y guardar\n");
        printf("==========================================\n");
        printf("Ingrese una opcion: ");
        
        leer_opcion(&o);

        switch (o) {
            case '1': crear_usuario(); break;
            case '2': listar_usuarios(); break;
            case '3': modificar_usuario(); break;
            case '4': bloquear_desbloquear_usuario(); break;
            case '5': eliminar_usuario(); break;
            case '0':
                guardar_usuarios();
                printf("Archivos guardados. Saliendo del sistema...\n");
            return 0;    
            default:
                printf("\n[ERROR] Opcion invalida. Intente nuevamente.\n");
        }
    }while (o != '0');
}
