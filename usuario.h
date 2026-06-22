#pragma once

void cargar_usuarios(const char *ruta_archivo);
void guardar_usuarios(const char *ruta_archivo);
int  buscar_usuario(const char *termino);
void crear_usuario();
void listar_usuarios();
void modificar_usuario();
void bloquear_desbloquear_usuario();
void eliminar_usuario();
void liberar_usuarios();

#define MAX_USERS 20
// Tamaños que dice para el taller 3 para cada campo (con espacio para null terminator)
#define LEN_USUARIO 7      // máximo 6 caracteres
#define LEN_NOMBRE 16      // máximo 15 caracteres
#define LEN_EDAD 6         // para la edad (int, pero se usa en scanf)
#define LEN_GRUPO 7        // máximo 6 caracteres
#define LEN_CONTRASENA 9   // máximo 8 caracteres

//Ordenado de mayor a menor por uso de memoria para que sea mas eficiente, por eso escogimos ese orden.
typedef struct {
    int id;
    int edad;
    int estado;
    char *usuario;           // Dinámico: malloc(LEN_USUARIO)
    char *nombre_completo;   // Dinámico: malloc(LEN_NOMBRE)
    char *grupo;             // Dinámico: malloc(LEN_GRUPO)
    char *contrasena;        // Dinámico: malloc(LEN_CONTRASENA)
} Usuario;