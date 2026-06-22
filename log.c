#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <sys/stat.h>

static const char *archivo_log_actual = NULL;

// Función auxiliar para rotar el archivo de log cuando supera 1KB (1024 bytes)
// Crea una copia del log con timestamp y limpia el log actual
static void verificar_rotacion_log() {
    if (archivo_log_actual == NULL) return;

    struct stat st;
    if (stat(archivo_log_actual, &st) != 0) {
        return;  // El archivo no existe aún, no hay necesidad de rotar
    }

    // Si el archivo pesa más de 1KB (1024 bytes), hacer rotación
    if (st.st_size > 1024) {
        time_t t = time(NULL);
        struct tm *tm = localtime(&t);
        
        // Crear nombre del archivo histórico: original_nombre_YYYYMMDD_HHMMSS
        char archivo_historico[256];
        snprintf(archivo_historico, sizeof(archivo_historico), 
                 "%s_%04d%02d%02d_%02d%02d%02d",
                 archivo_log_actual,
                 tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday,
                 tm->tm_hour, tm->tm_min, tm->tm_sec);

        // Copiar el contenido del archivo actual al histórico
        FILE *original = fopen(archivo_log_actual, "r");
        if (original == NULL) {
            printf("[ERROR] No se pudo abrir el log para rotación\n");
            return;
        }

        FILE *historico = fopen(archivo_historico, "w");
        if (historico == NULL) {
            printf("[ERROR] No se pudo crear archivo histórico\n");
            fclose(original);
            return;
        }

        int c;
        while ((c = fgetc(original)) != EOF) {
            fputc(c, historico);
        }

        fclose(original);
        fclose(historico);

        // Limpiar el archivo de log actual
        FILE *nuevo_log = fopen(archivo_log_actual, "w");
        if (nuevo_log != NULL) {
            fprintf(nuevo_log, "--- LOG ROTADO - NUEVO ARCHIVO ---\n");
            fprintf(nuevo_log, "--- INICIO DE SESIÓN DEL SISTEMA ---\n");
            fclose(nuevo_log);
            printf("[INFO] Log rotado correctamente. Archivo histórico: %s\n", archivo_historico);
        }
    }
}

void inicializar_log(const char *ruta_log) {
    archivo_log_actual = ruta_log;
    
    // Verificar si es necesario rotar el log
    verificar_rotacion_log();
    
    // Probar si se puede escribir en el archivo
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
    } else {
        *destino = '\n';
    }

    while ((c = getchar()) != '\n' && c != EOF);
}

void registrar_log(const char *accion, const char *usuario_afectado) {
    // Verificar rotación antes de registrar
    verificar_rotacion_log();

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
