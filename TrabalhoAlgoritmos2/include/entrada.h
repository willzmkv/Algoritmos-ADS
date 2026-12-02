#ifndef ENTRADA_H
#define ENTRADA_H

#include <stddef.h>

// Limpa o buffer do teclado
void limparBuffer(void);

// Lê um texto não vazio e trata textos maiores que o limite
void lerTexto(const char *mensagem, char *destino, size_t tamanho);

// Lê um número inteiro válido entre min e max
int lerInteiro(const char *mensagem, int min, int max);

// Lê um número real válido dentro do intervalo permitido
double lerReal(const char *mensagem, double min, double max, int minInclusivo);

// Lê confirmação S ou N e retorna 1 para sim ou 0 para não
int lerConfirmacao(const char *mensagem);

#endif