#include "log.h"
#include "usuario.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void cargar_usuarios(const char *ruta_archivo);
void guardar_usuarios(const char *ruta_archivo);
int  buscar_usuario(const char *termino);
void crear_usuario();
void listar_usuarios();
void modificar_usuario();
void bloquear_desbloquear_usuario();
void eliminar_usuario();
void liberar_usuarios();

Usuario *usuarios = NULL;  // Array dinámico de usuarios
int total_usuarios = 0;
int idUsuario = 1;
int max_usuarios_capacity = MAX_USERS;

int buscar_usuario(const char *termino) {
    int id_buscado = atoi(termino);
    
    for (int i = 0; i < total_usuarios; i++) {
        if (usuarios[i].id == id_buscado || strcmp(usuarios[i].usuario, termino) == 0) {
            return i;
        }
    }
    return -1;
}
void guardar_usuarios(const char *ruta_archivo) {
    FILE *archivo = fopen(ruta_archivo, "w");
    if (archivo == NULL) {
        printf("[ERROR] No se pudo guardar usuarios.dat\n");
        return;
    }
    
    for (int i = 0; i < total_usuarios; i++) {
        fprintf(archivo, "%d,%s,%s,%d,%s,%s,%d\n",
                usuarios[i].id, usuarios[i].usuario, usuarios[i].nombre_completo,
                usuarios[i].edad, usuarios[i].grupo, usuarios[i].contrasena, usuarios[i].estado);
    }
    fclose(archivo);
    registrar_log("GUARDAR", ruta_archivo);
}
//Al crear un usuario se valida que no este repetido
void crear_usuario() {
    if (total_usuarios >= max_usuarios_capacity) {
        printf("\n[ERROR] Limite maximo de usuarios (%d) alcanzado.\n", MAX_USERS);
        return;
    }

    // Necesitamos redimensionar el array si es necesario
    if (usuarios == NULL) {
        usuarios = (Usuario *)malloc(MAX_USERS * sizeof(Usuario));
        if (usuarios == NULL) {
            printf("[ERROR] No se pudo asignar memoria para usuarios.\n");
            return;
        }
    }

    Usuario nuevo_usr;
    nuevo_usr.id = idUsuario; 
    idUsuario++;
    nuevo_usr.estado = 1;

    // Asignar memoria para los campos de texto
    nuevo_usr.usuario = (char *)malloc(LEN_USUARIO);
    nuevo_usr.nombre_completo = (char *)malloc(LEN_NOMBRE);
    nuevo_usr.grupo = (char *)malloc(LEN_GRUPO);
    nuevo_usr.contrasena = (char *)malloc(LEN_CONTRASENA);

    if (!nuevo_usr.usuario || !nuevo_usr.nombre_completo || !nuevo_usr.grupo || !nuevo_usr.contrasena) {
        printf("[ERROR] No se pudo asignar memoria para los campos del usuario.\n");
        free(nuevo_usr.usuario);
        free(nuevo_usr.nombre_completo);
        free(nuevo_usr.grupo);
        free(nuevo_usr.contrasena);
        idUsuario--;
        return;
    }

    printf("\n--- CREAR NUEVO USUARIO ---\n");
    printf("Username (max 6 car.): ");
    leer_cadena(nuevo_usr.usuario, LEN_USUARIO);
    
    if (buscar_usuario(nuevo_usr.usuario) != -1) {
        printf("[ERROR] El usuario '%s' ya existe.\n", nuevo_usr.usuario);
        free(nuevo_usr.usuario);
        free(nuevo_usr.nombre_completo);
        free(nuevo_usr.grupo);
        free(nuevo_usr.contrasena);
        idUsuario--;
        return;
    }

    printf("Nombre completo (max 15 car.): ");
    leer_cadena(nuevo_usr.nombre_completo, LEN_NOMBRE);
    printf("Edad: ");
    scanf("%d", &nuevo_usr.edad);
    getchar();  // Consumir el salto de línea después del scanf
    printf("Grupo (max 6 car.): ");
    leer_cadena(nuevo_usr.grupo, LEN_GRUPO);
    printf("Contrasena (max 8 car.): ");
    leer_cadena(nuevo_usr.contrasena, LEN_CONTRASENA);

    usuarios[total_usuarios++] = nuevo_usr;

    printf("\n[EXITO] Usuario %s creado con ID: %d\n", nuevo_usr.usuario, nuevo_usr.id);
    registrar_log("CREAR", nuevo_usr.usuario);
}
void listar_usuarios() {
    printf("\n--- LISTA DE USUARIOS ---\n");
    if (total_usuarios == 0) {
        printf("No hay usuarios registrados.\n");
        return;
    }

    printf("%-5s | %-8s | %-17s | %-5s | %-8s | %-10s\n", "ID", "USUARIO", "NOMBRE COMPLETO", "EDAD", "GRUPO", "ESTADO");
    printf("--------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < total_usuarios; i++) {
        printf("%-5d | %-8s | %-17s | %-5d | %-8s | %-10s\n",
               usuarios[i].id,
               usuarios[i].usuario,
               usuarios[i].nombre_completo,
               usuarios[i].edad,
               usuarios[i].grupo,
               usuarios[i].estado == 1 ? "Activo" : "Bloqueado");
    }
    registrar_log("LISTAR", "TODOS");
}
void modificar_usuario() {
    char termino[LEN_USUARIO];
    printf("\n--- MODIFICAR USUARIO ---\n");
    printf("Ingrese Username o ID del usuario a modificar: ");
    leer_cadena(termino, LEN_USUARIO);

    int idx = buscar_usuario(termino);
    if (idx == -1) {
        printf("[ERROR] Usuario no encontrado.\n");
        return;
    }

    printf("\nUsuario encontrado: %s\n", usuarios[idx].usuario);
    
    char op;
    
    do{
        printf("¿Qué desea modificar?\n");
        printf("1. Nombre completo\n2. Edad\n3. Grupo\n4. Contrasena\n 0. Salir \nOpcion: ");
    
        leer_opcion(&op);

        switch (op) {
            case '1':
                printf("Nuevo Nombre completo: ");
                leer_cadena(usuarios[idx].nombre_completo, LEN_NOMBRE);    
                printf("\n[EXITO] Usuario modificado correctamente.\n");
                break;
            case '2':
                printf("Nueva Edad: ");
                scanf("%d", &usuarios[idx].edad);
                getchar();  // Consumir salto de línea
                printf("\n[EXITO] Usuario modificado correctamente.\n");
                break;
            case '3':
                printf("Nuevo Grupo: ");
                leer_cadena(usuarios[idx].grupo, LEN_GRUPO);
                printf("\n[EXITO] Usuario modificado correctamente.\n");
                break;
            case '4':
                printf("Nueva Contrasena: ");
                leer_cadena(usuarios[idx].contrasena, LEN_CONTRASENA);
                printf("\n[EXITO] Usuario modificado correctamente.\n");
                break;
            case '0':
                printf("[SALIENDO]... ");
                return;
            default:
                printf("Opcion invalida.\n");
        }
    }while (op != '0');

    registrar_log("MODIFICAR", usuarios[idx].usuario);
}
void bloquear_desbloquear_usuario() {
    char termino[LEN_USUARIO];
    printf("\n--- BLOQUEAR / DESBLOQUEAR USUARIO ---\n");
    printf("Ingrese Username o ID del usuario: ");
    leer_cadena(termino, LEN_USUARIO);

    int idx = buscar_usuario(termino);
    if (idx == -1) {
        printf("[ERROR] Usuario no encontrado.\n");
        return;
    }

    usuarios[idx].estado = !usuarios[idx].estado;
    
    if (usuarios[idx].estado == 1) {
        printf("\n[EXITO] Usuario %s HA SIDO DESBLOQUEADO.\n", usuarios[idx].usuario);
        registrar_log("DESBLOQUEAR", usuarios[idx].usuario);
    } else {
        printf("\n[EXITO] Usuario %s HA SIDO BLOQUEADO.\n", usuarios[idx].usuario);
        registrar_log("BLOQUEAR", usuarios[idx].usuario);
    }
}
void eliminar_usuario() {
    char termino[LEN_USUARIO];
    char confirmacion;
    printf("\n--- ELIMINAR USUARIO ---\n");
    printf("Ingrese Username o ID del usuario a eliminar: ");
    leer_cadena(termino, LEN_USUARIO);

    int idx = buscar_usuario(termino);
    if (idx == -1) {
        printf("[ERROR] Usuario no encontrado.\n");
        return;
    }
    do{
        printf("¿Esta seguro de eliminar permanentemente al usuario '%s'? (s/n): ", usuarios[idx].usuario);
        leer_opcion(&confirmacion);

        if (tolower(confirmacion) == 's') {
            char usr_eliminado[LEN_USUARIO];
            strcpy(usr_eliminado, usuarios[idx].usuario);

            // Liberar memoria del usuario a eliminar
            free(usuarios[idx].usuario);
            free(usuarios[idx].nombre_completo);
            free(usuarios[idx].grupo);
            free(usuarios[idx].contrasena);

            for (int i = idx; i < total_usuarios - 1; i++) {
                usuarios[i] = usuarios[i + 1];
            }
            total_usuarios--;

            printf("\n[EXITO] Usuario eliminado.\n[SALIENDO]...\n");
            registrar_log("ELIMINAR", usr_eliminado);
            break;
        } else if (tolower(confirmacion) == 'n'){
            printf("\n[CANCELADO] El usuario no fue eliminado.\n[SALIENDO]...\n");
        } else{printf("\n[Aviso] Entrada invalida.\n");}
    }while (confirmacion != 'n');
}
void cargar_usuarios(const char *ruta_archivo) {
    // Inicializar el array de usuarios si es la primera vez
    if (usuarios == NULL) {
        usuarios = (Usuario *)malloc(MAX_USERS * sizeof(Usuario));
        if (usuarios == NULL) {
            printf("[ERROR] No se pudo asignar memoria para usuarios.\n");
            return;
        }
    }

    FILE *archivo = fopen(ruta_archivo, "r");
    if (archivo == NULL) return; 

    char linea[128];

    while (fgets(linea, sizeof(linea), archivo) && total_usuarios < MAX_USERS) {
        Usuario u;
        char usuario_temp[LEN_USUARIO];
        char nombre_temp[LEN_NOMBRE];
        char grupo_temp[LEN_GRUPO];
        char contrasena_temp[LEN_CONTRASENA];

        if (sscanf(linea, "%d,%6[^,],%15[^,],%d,%6[^,],%8[^,],%d",
                   &u.id, usuario_temp, nombre_temp, &u.edad, grupo_temp, contrasena_temp, &u.estado) == 7) {
            
            // Asignar memoria para cada campo
            u.usuario = (char *)malloc(LEN_USUARIO);
            u.nombre_completo = (char *)malloc(LEN_NOMBRE);
            u.grupo = (char *)malloc(LEN_GRUPO);
            u.contrasena = (char *)malloc(LEN_CONTRASENA);

            if (u.usuario && u.nombre_completo && u.grupo && u.contrasena) {
                strncpy(u.usuario, usuario_temp, LEN_USUARIO - 1);
                u.usuario[LEN_USUARIO - 1] = '\0';
                
                strncpy(u.nombre_completo, nombre_temp, LEN_NOMBRE - 1);
                u.nombre_completo[LEN_NOMBRE - 1] = '\0';
                
                strncpy(u.grupo, grupo_temp, LEN_GRUPO - 1);
                u.grupo[LEN_GRUPO - 1] = '\0';
                
                strncpy(u.contrasena, contrasena_temp, LEN_CONTRASENA - 1);
                u.contrasena[LEN_CONTRASENA - 1] = '\0';
                
                usuarios[total_usuarios++] = u;
                if (u.id >= idUsuario) {
                    idUsuario = u.id + 1;
                }
            } else {
                printf("[ERROR] No se pudo asignar memoria para los campos del usuario.\n");
                free(u.usuario);
                free(u.nombre_completo);
                free(u.grupo);
                free(u.contrasena);
            }
        }
    }
    fclose(archivo);
}

// Libera la memoria asignada dinámicamente para todos los usuarios
// Se debe llamar al salir del programa para evitar fugas de memoria
void liberar_usuarios() {
    if (usuarios != NULL) {
        for (int i = 0; i < total_usuarios; i++) {
            free(usuarios[i].usuario);
            free(usuarios[i].nombre_completo);
            free(usuarios[i].grupo);
            free(usuarios[i].contrasena);
        }
        free(usuarios);
        usuarios = NULL;
        total_usuarios = 0;
        idUsuario = 1;
    }
}
