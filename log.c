#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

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
    FILE *archivo = fopen("transacciones.log", "a");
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
