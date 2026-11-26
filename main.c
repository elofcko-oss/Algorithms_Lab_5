#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VERTICES 20

void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int readInt(const char *prompt, int min, int max) {
    int value, result;
    for (;;) {
        printf("%s", prompt);
        result = scanf("%d", &value);
        if (result == EOF) { printf("\nВвод завершён. Программа закрывается.\n"); exit(0); }
        if (result == 1 && value >= min && value <= max) {
            clearInput();
            return value;
        }
        printf("Ошибка: введите целое число от %d до %d.\n", min, max);
        clearInput();
    }
}

void generateGraph(int a[MAX_VERTICES][MAX_VERTICES], int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        a[i][i] = 0;
        for (j = i + 1; j < n; j++) {
            a[i][j] = rand() % 2;
            a[j][i] = a[i][j];
        }
    }
}

void printAdjacencyMatrix(int a[MAX_VERTICES][MAX_VERTICES], int n) {
    int i, j;
    printf("\nМатрица смежности:\n    ");
    for (j = 0; j < n; j++) printf("%3d", j + 1);
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("%3d ", i + 1);
        for (j = 0; j < n; j++) printf("%3d", a[i][j]);
        printf("\n");
    }
}

int degree(int a[MAX_VERTICES][MAX_VERTICES], int n, int v) {
    int j, sum = 0;
    for (j = 0; j < n; j++) sum += a[v][j];
    return sum;
}

void analyzeGraph(int a[MAX_VERTICES][MAX_VERTICES], int n) {
    int i, j, edgeCount = 0, d;
    int isolated = 0, terminal = 0, dominant = 0;

    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            edgeCount += a[i][j];

    printf("\nРазмер графа (количество рёбер): %d\n", edgeCount);

    printf("Степени вершин:\n");
    for (i = 0; i < n; i++) {
        d = degree(a, n, i);
        printf("Вершина %d: степень %d\n", i + 1, d);
        if (d == 0) isolated++;
        if (d == 1) terminal++;
        if (d == n - 1) dominant++;
    }

    printf("\nИзолированные вершины: ");
    if (!isolated) printf("нет");
    else {
        for (i = 0; i < n; i++)
            if (degree(a, n, i) == 0) printf("%d ", i + 1);
    }

    printf("\nКонцевые вершины: ");
    if (!terminal) printf("нет");
    else {
        for (i = 0; i < n; i++)
            if (degree(a, n, i) == 1) printf("%d ", i + 1);
    }

    printf("\nДоминирующие вершины: ");
    if (!dominant) printf("нет");
    else {
        for (i = 0; i < n; i++)
            if (degree(a, n, i) == n - 1) printf("%d ", i + 1);
    }
    printf("\n");
