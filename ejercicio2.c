#include <stdio.h>
#include <stdlib.h>

/*
 Lee una imagen PGM y guarda sus datos.
*/
unsigned char *read_pgm(const char *filename,
                        int *width,
                        int *height,
                        int *max_val) {

    FILE *file;

    // Abre el archivo
    file = fopen(filename, "r");

    if (file == NULL) {
        printf("No se pudo abrir el archivo.\n");
        return NULL;
    }

    char format[3];

    // Lee el encabezado de la imagen
    fscanf(file, "%2s", format);
    fscanf(file, "%d %d", width, height);
    fscanf(file, "%d", max_val);

    int total = (*width) * (*height);

    // Reserva memoria para los píxeles
    unsigned char *pixels;

    pixels = malloc(total * sizeof(unsigned char));

    if (pixels == NULL) {
        printf("Error al reservar memoria.\n");
        fclose(file);
        return NULL;
    }

    // Guarda los píxeles en memoria
    for (int i = 0; i < total; i++) {
        fscanf(file, "%hhu", (pixels + i));
    }

    fclose(file);

    return pixels;
}
/*
 Aplica un umbral a la imagen.
*/
void apply_threshold(unsigned char *pixels,
                     int total,
                     int threshold) {

    // Recorre todos los píxeles
    for (int i = 0; i < total; i++) {

        if (*(pixels + i) >= threshold) {
            *(pixels + i) = 255;
        } else {
            *(pixels + i) = 0;
        }
    }
}
/*
 Crea el negativo de la imagen.
*/
unsigned char *make_negative(unsigned char *pixels,
                             int total) {

    unsigned char *negative;

    // Reserva memoria 
    negative = malloc(total * sizeof(unsigned char));

    if (negative == NULL) {
        printf("Error al reservar memoria.\n");
        return NULL;
    }

    // Calcula el negativo
    for (int i = 0; i < total; i++) {
        *(negative + i) = 255 - *(pixels + i);
    }

    return negative;
}
/*
 Guarda una imagen PGM.
*/
void write_pgm(const char *filename,
               unsigned char *pixels,
               int width,
               int height,
               int max_val) {

    FILE *file;

    // Abre el archivo de salida
    file = fopen(filename, "w");

    if (file == NULL) {
        printf("No se pudo crear el archivo.\n");
        return;
    }

    // Escribe el encabezado
    fprintf(file, "P2\n");
    fprintf(file, "%d %d\n", width, height);
    fprintf(file, "%d\n", max_val);

    // Escribe los píxeles
    for (int i = 0; i < width * height; i++) {

        fprintf(file, "%d ", *(pixels + i));

        // Salto de línea cada fila
        if ((i + 1) % width == 0) {
            fprintf(file, "\n");
        }
    }

    fclose(file);
}
/*
 Imprime estadísticas de la imagen.
*/
void print_stats(unsigned char *original,
                 unsigned char *thresholded,
                 int total) {

    int white = 0;
    int black = 0;
    int sum = 0;

    for (int i = 0; i < total; i++) {
        sum += *(original + i);

        if (*(thresholded + i) == 255) {
            white++;
        } else {
            black++;
        }
    }

    printf("Pixeles blancos: %d\n", white);
    printf("Pixeles negros: %d\n", black);
    printf("Promedio original: %.2f\n", (float) sum / total);
}
int main(void) {

    int width;
    int height;
    int max_val;

    unsigned char *pixels = NULL;
    unsigned char *negative = NULL;
    unsigned char *original = NULL;
 // Carga la imagen
    pixels = read_pgm("input.pgm",
                      &width,
                      &height,
                      &max_val);

    if (pixels == NULL) {
        return 1;
    }
    original = malloc(width * height * sizeof(unsigned char));

if (original == NULL) {
    free(pixels);
    return 1;
}

for (int i = 0; i < width * height; i++) {
    *(original + i) = *(pixels + i);
}
    // Muestra los datos de la imagen
    printf("Imagen cargada correctamente.\n");
    printf("Ancho: %d\n", width);
    printf("Alto: %d\n", height);
    printf("Valor máximo: %d\n", max_val);
    int threshold;

printf("Ingrese el valor del umbral: ");
scanf("%d", &threshold);

apply_threshold(pixels,
                width * height,
                threshold);

printf("Umbral aplicado correctamente.\n");
negative = make_negative(pixels,
                         width * height);

if (negative == NULL) {
    free(pixels);
    return 1;
}

printf("Negativo creado correctamente.\n");    
write_pgm("output_threshold.pgm",
          pixels,
          width,
          height,
          max_val);

write_pgm("output_negative.pgm",
          negative,
          width,
          height,
          max_val);

printf("Archivos guardados correctamente.\n");
print_stats(original,
            pixels,
            width * height);
// Libera la memoria
    free(original);
    free(negative);
    free(pixels);
    
    return 0;
}
