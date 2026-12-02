#include <stdio.h>
#define DEBUG 1
int main(void) {
float nota1 = 8.0;
float nota2 = 6.0;
#if DEBUG
printf("[DEBUG] Nota 1: %.1f\n", nota1);
printf("[DEBUG] Nota 2: %.1f\n", nota2);
#endif
float media = (nota1 + nota2) / 2;
#if DEBUG
printf("[DEBUG] Media calculada: %.1f\n",
media);
#endif
printf("Media final: %.1f\n", media);
return 0;
}