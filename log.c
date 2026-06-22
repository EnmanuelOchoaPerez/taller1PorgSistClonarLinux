#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

static const char *archivo_log_actual = NULL;

void inicializar_log(const char *ruta_log) {
    archivo_log_actual = ruta_log;
    
    // Opcional: Probar si se puede escribir en el archivo o dejar una marca de inicio
    FILE *file = fopen(archivo_log_actual, "a");
    if (file != NULL) {
        fprintf(file, "--- INICIO DE SESIÓN DEL SISTEMA ---\n");
        fclose(file);
    } else {
        printf("[ERROR] No se puede escribir en el archivo de log: %s\n", ruta_log);
    }
}

void leer_cadena(char *destino, int max_len) {
    fgets(destino, max_len, stdin);
    size_t len = strlen(destino);
    if (len > 0 && destino[len - 1] == '\n') {
        destino[len - 1] = '\0'; 
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
}
void leer_opcion(char *destino) {
    int c = getchar();
    if (c != EOF && c != '\n') {
        *destino = (char)c;
    }else {
        *destino = '\n';
    }

    while ((c = getchar()) != '\n' && c != EOF);
}
void registrar_log(const char *accion, const char *usuario_afectado) {
    FILE *archivo = fopen(archivo_log_actual, "a");
    if (archivo == NULL) {
        printf("[ERROR] No se pudo abrir transacciones.log\n");
        return;
    }

    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    fprintf(archivo, "%04d-%02d-%02d %02d:%02d:%02d | admin | %s | %s\n",
            tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday,
            tm->tm_hour, tm->tm_min, tm->tm_sec,
            accion, usuario_afectado);
    
    fclose(archivo);
}
