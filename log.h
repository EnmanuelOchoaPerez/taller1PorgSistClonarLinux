#pragma once

void inicializar_log(const char *ruta_log);
void registrar_log(const char *accion, const char *usuario_afectado);
void leer_cadena(char *destino, int max_len);
void leer_opcion(char *destino);