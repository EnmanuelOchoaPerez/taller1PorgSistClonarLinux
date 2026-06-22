#include <stdio.h>
#include <unistd.h>
#include "usuario.h"
#include "log.h"
#include <bits/getopt_core.h>

//CHUNG VELASTEGUI KENNY NOE
//OCHOA PEREZ ENMANUEL IGNACIO

int main(int argc, char *argv[]) {
    // Archivos por defecto (cuando no se envían opciones)
    char *archivo_usuarios = "usuarios.dat"; 
    char *archivo_log = "transacciones.log";
    int eliminar_log_previo = 0;
    
    int opt;

    // Procesar las opciones de la línea de comandos
    // "u:a:n" significa: -u requiere argumento, -a requiere argumento, -n no requiere
    while ((opt = getopt(argc, argv, "u:a:n")) != -1) {
        switch (opt) {
            case 'u':
                archivo_usuarios = optarg;
                break;
            case 'a':
                archivo_log = optarg;
                break;
            case 'n':
                eliminar_log_previo = 1;
                break;
            default:
                fprintf(stderr, "Uso: %s [-u archivo_usuarios] [-a archivo_log] [-n]\n", argv[0]);
                return 1;
        }
    }

    // Lógica para eliminar el log anterior si se pasa la opción -n
    if (eliminar_log_previo) {
        // Intentamos eliminar el archivo (remove devuelve 0 si tiene éxito)
        if (remove(archivo_log) == 0) {
            printf("[INFO] Log anterior eliminado correctamente.\n");
        } else {
            // No siempre es un error crítico (puede que el archivo simplemente no existiera aún)
            printf("[INFO] No se pudo eliminar el log anterior (puede que no exista).\n");
        }
    }

    // Al iniciar el programa se cargan los datos usando las variables asignadas
    // NOTA: Asegúrate de adaptar tus funciones para que acepten estos strings si no lo hacían.
    cargar_usuarios(archivo_usuarios); 
    inicializar_log(archivo_log);

    Usuario nuevoUsuario;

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
                guardar_usuarios(archivo_usuarios);
                printf("Archivos guardados. Saliendo del sistema...\n");
            return 0;    
            default:
                printf("\n[ERROR] Opcion invalida. Intente nuevamente.\n");
        }
    }while (o != '0');
}
