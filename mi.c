#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Функция проверки: является ли строка натуральным числом
int proverka_na_naturalnoe(const char *stroka) {
    if (stroka[0] == '\0' || stroka[0] == '0' || stroka[0] == '-') return 0;
    for (int i = 0; stroka[i] != '\0'; i++) {
        if (stroka[i] < '0' || stroka[i] > '9') return 0;
    }
    return 1;
}

int main() {
    char *stroka_N = NULL;
    char *stroka_M = NULL;
    int stroki_N = 0;
    int stolbcy_M = 0;

    while (1) {
        printf("Введите N: ");
        if (scanf("%ms", &stroka_N) != 1) { continue; }
        if (proverka_na_naturalnoe(stroka_N)) {
            stroki_N = atoi(stroka_N);
            free(stroka_N);
            break;
        }
        else {
            printf("Число должно быть натуральным!\n");
            free(stroka_N);
        }
    }

    while (1) {
        printf("Введите M: ");
        if (scanf("%ms", &stroka_M) != 1) { continue; }
        if (proverka_na_naturalnoe(stroka_M)) {
            stolbcy_M = atoi(stroka_M);
            free(stroka_M);
            break;
        }
        else {
            printf("Число должно быть натуральным!\n");
            free(stroka_M);
        }
    }

    // Dыделение памяти под массив
    double *matrica = (double*)malloc(stroki_N * stolbcy_M * sizeof(double));
    if (matrica == NULL) {
        printf("Ошибка выделения памяти!\n");
        return 1;
    }

    int i, j;
    double summa_S = 0.0;
    double max_chislo = 0.0;
    int stroka_max = 0;
    int stolbec_max = 0;

    printf("\nВведите элементы матрицы:\n");
    for (i = 0; i < stroki_N; i++) {
        for (j = 0; j < stolbcy_M; j++) {
            printf("matrica[%d][%d] = ", i, j);
            while (scanf("%lf", &matrica[i * stolbcy_M + j]) != 1) {
                printf("Ошибка! Введите число: ");
                while (getchar() != '\n');
            }
        }
    }

    printf("\nДо:\n");
    for (i = 0; i < stroki_N; i++) {
        for (j = 0; j < stolbcy_M; j++) {
            printf("%8.2f", matrica[i * stolbcy_M + j]);
        }
        printf("\n");
    }

    // Вычисление S
    for (i = 0; i < stroki_N; i++) {
        for (j = 0; j < stolbcy_M - 1; j++) {
            double chislitel = matrica[i * stolbcy_M + j];
            double znamenatel = matrica[i * stolbcy_M + j + 1];
            if (znamenatel == 0) {
                printf("Не делится на нуль!\n");
                free(matrica); 
                return 1;
            }
            double stepen = chislitel * (chislitel / znamenatel);
            summa_S += exp(stepen);
        }
    }
    printf("\nПолученное S: %.4f\n", summa_S);

    // Поиск максимума
    max_chislo = matrica[0];
    for (i = 0; i < stroki_N; i++) {
        for (j = 0; j < stolbcy_M; j++) {
            if (matrica[i * stolbcy_M + j] > max_chislo) {
                max_chislo = matrica[i * stolbcy_M + j];
                stroka_max = i;
                stolbec_max = j;
            }
        }
    }
    printf("Максимальное: %.2f\n", max_chislo);

    // Замена макс элемента
    matrica[stroka_max * stolbcy_M + stolbec_max] = summa_S;

    printf("\nПосле:\n");
    for (i = 0; i < stroki_N; i++) {
        for (j = 0; j < stolbcy_M; j++) {
            printf("%8.2f", matrica[i * stolbcy_M + j]);
        }
        printf("\n");
    }

    free(matrica);
    return 0;
}
