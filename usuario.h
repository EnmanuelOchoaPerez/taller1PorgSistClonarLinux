#pragma once

void cargar_usuarios(const char *ruta_archivo);
void guardar_usuarios(const char *ruta_archivo);
int  buscar_usuario(const char *termino);
void crear_usuario();
void listar_usuarios();
void modificar_usuario();
void bloquear_desbloquear_usuario();
void eliminar_usuario();

#define MAX_USERS 20
#define MAX_STR_LEN 16

typedef struct {
    int id;
    char usuario[MAX_STR_LEN];
    char nombre_completo[MAX_STR_LEN];
    char grupo[MAX_STR_LEN];
    char contrasena[MAX_STR_LEN];
    int estado;
} Usuario;

