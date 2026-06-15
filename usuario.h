#pragma once

void cargar_usuarios();
void guardar_usuarios();
int  buscar_usuario(const char *termino);
void crear_usuario();
void listar_usuarios();
void modificar_usuario();
void bloquear_desbloquear_usuario();
void eliminar_usuario();

typedef struct {
    int id;
    char usuario[MAX_STR_LEN];
    char nombre_completo[MAX_STR_LEN];
    char grupo[MAX_STR_LEN];
    char contrasena[MAX_STR_LEN];
    int estado;
} Usuario;

#define MAX_USERS 20
#define MAX_STR_LEN 16

Usuario usuarios[MAX_USERS];
int total_usuarios = 0;
int idUsuario = 1;

#endif