#include "log.h"
#include <stdio.h>
#include <ctype.h>

void cargar_usuarios();
void guardar_usuarios();
int  buscar_usuario(const char *termino);
void crear_usuario();
void listar_usuarios();
void modificar_usuario();
void bloquear_desbloquear_usuario();
void eliminar_usuario();

Usuario usuarios[MAX_USERS];
int total_usuarios = 0;
int idUsuario = 1;

typedef struct {
    int id;
    char usuario[MAX_STR_LEN];
    char nombre_completo[MAX_STR_LEN];
    char grupo[MAX_STR_LEN];
    char contrasena[MAX_STR_LEN];
    int estado;
} Usuario;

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
        fprintf(archivo, "%d,%s,%s,%s,%s,%d\n",
                usuarios[i].id, usuarios[i].usuario, usuarios[i].nombre_completo,
                usuarios[i].grupo, usuarios[i].contrasena, usuarios[i].estado);
    }
    fclose(archivo);
}
//Al crear un usuario se valida que no este repetido
void crear_usuario() {
    if (total_usuarios >= MAX_USERS) {
        printf("\n[ERROR] Limite maximo de usuarios (%d) alcanzado.\n", MAX_USERS);
        return;
    }

    Usuario nuevo_usr;
    nuevo_usr.id = idUsuario; 
    idUsuario++;
    nuevo_usr.estado = 1;

    printf("\n--- CREAR NUEVO USUARIO ---\n");
    printf("Username (max 15 car.): ");
    leer_cadena(nuevo_usr.usuario, MAX_STR_LEN);
    
    if (buscar_usuario(nuevo_usr.usuario) != -1) {
        printf("[ERROR] El usuario '%s' ya existe.\n", nuevo_usr.usuario);
        idUsuario--;
        return;
    }

    printf("Nombre completo (max 15 car.): ");
    leer_cadena(nuevo_usr.nombre_completo, MAX_STR_LEN);
    printf("Grupo (max 15 car.): ");
    leer_cadena(nuevo_usr.grupo, MAX_STR_LEN);
    printf("Contrasena (max 15 car.): ");
    leer_cadena(nuevo_usr.contrasena, MAX_STR_LEN);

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

    printf("%-5s | %-15s | %-15s | %-15s | %-10s\n", "ID", "USUARIO", "NOMBRE COMPLETO", "GRUPO", "ESTADO");
    printf("-------------------------------------------------------------------------\n");
    for (int i = 0; i < total_usuarios; i++) {
        printf("%-5d | %-15s | %-15s | %-15s | %-10s\n",
               usuarios[i].id,
               usuarios[i].usuario,
               usuarios[i].nombre_completo,
               usuarios[i].grupo,
               usuarios[i].estado == 1 ? "Activo" : "Bloqueado");
    }
    registrar_log("LISTAR", "TODOS");
}
void modificar_usuario() {
    char termino[MAX_STR_LEN];
    printf("\n--- MODIFICAR USUARIO ---\n");
    printf("Ingrese Username o ID del usuario a modificar: ");
    leer_cadena(termino, MAX_STR_LEN);

    int idx = buscar_usuario(termino);
    if (idx == -1) {
        printf("[ERROR] Usuario no encontrado.\n");
        return;
    }

    printf("\nUsuario encontrado: %s\n", usuarios[idx].usuario);
    
    char op;
    
    do{
        printf("¿Qué desea modificar?\n");
        printf("1. Nombre completo\n2. Grupo\n3. Contrasena\n 0. Salir \nOpcion: ");
    
        leer_opcion(&op);

        switch (op) {
            case '1':
                printf("Nuevo Nombre completo: ");
                leer_cadena(usuarios[idx].nombre_completo, MAX_STR_LEN);    
                printf("\n[EXITO] Usuario modificado correctamente.\n");

                break;
            case '2':
                printf("Nuevo Grupo: ");
                leer_cadena(usuarios[idx].grupo, MAX_STR_LEN);
                printf("\n[EXITO] Usuario modificado correctamente.\n");
                
                break;
            case '3':
                printf("Nueva Contrasena: ");
                leer_cadena(usuarios[idx].contrasena, MAX_STR_LEN);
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
    char termino[MAX_STR_LEN];
    printf("\n--- BLOQUEAR / DESBLOQUEAR USUARIO ---\n");
    printf("Ingrese Username o ID del usuario: ");
    leer_cadena(termino, MAX_STR_LEN);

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
    char termino[MAX_STR_LEN];
    char confirmacion;
    printf("\n--- ELIMINAR USUARIO ---\n");
    printf("Ingrese Username o ID del usuario a eliminar: ");
    leer_cadena(termino, MAX_STR_LEN);

    int idx = buscar_usuario(termino);
    if (idx == -1) {
        printf("[ERROR] Usuario no encontrado.\n");
        return;
    }
    do{
        printf("¿Esta seguro de eliminar permanentemente al usuario '%s'? (s/n): ", usuarios[idx].usuario);
        leer_opcion(&confirmacion);

        if (tolower(confirmacion) == 's') {
            char usr_eliminado[MAX_STR_LEN];
            strcpy(usr_eliminado, usuarios[idx].usuario);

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
    FILE *archivo = fopen(ruta_archivo, "r");
    if (archivo == NULL) return; 

    char linea[128];

    while (fgets(linea, sizeof(linea), archivo) && total_usuarios < MAX_USERS) {
        Usuario u;

        if (sscanf(linea, "%d,%15[^,],%15[^,],%15[^,],%15[^,],%d",
                   &u.id, u.usuario, u.nombre_completo, u.grupo, u.contrasena, &u.estado) == 6) {
            usuarios[total_usuarios++] = u;
            if (u.id >= idUsuario) {
                idUsuario = u.id + 1;
            }
        }
    }
    fclose(archivo);
}
