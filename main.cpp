#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define MAX_K 20

// МАТРИЦА

int board[MAX_K][MAX_K];
int count_matrix = 0;

// Проверка клетки (row, col)
int is_space_taken(int row, int col, int K) {
    // Проверяем: строку слева
    for (int j = 0; j < col; j++) {
        // Занято - вернем ложь (ферзя не ставить)
        if (board[row][j] == 1) return 0;
    }
    // верхнюю левую диагональ
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j] == 1) return 0;
    }
    // нижнюю левую диагональ
    for (int i = row, j = col; i < K && j >= 0; i++, j--) {
        if (board[i][j] == 1) return 0;
    }
    // Прошли все проверки - истина (ферзя можно поставить)
    return 1;
}

void print_matrix(int K) {
    printf("Решение #%d (матрица):\n", count_matrix);
    // Идем по строкам
    for (int i = 0; i < K; i++) {
        // Идем по столбцу
        for (int j = 0; j < K; j++) {
            // Через пробел выведем королеву и остальные клетки
            if (board[i][j] == 1) {
                printf("Q ");
            } else {
                printf(". ");
            }
        }
        // Переход к следующей строке
        printf("\n");
    }
    printf("\n");
}

void queen_matrix_solve(int col, int K) {
    //Перешли границу шахматной доски
    if (col == K) {
        count_matrix++;
        print_matrix(K);
        return;
    }
    for (int row = 0; row < K; row++) {
        if (is_space_taken(row, col, K)) {
            // Ставим ферзя, если возможно
            board[row][col] = 1;
            // Выберем место для следующего ферзя
            queen_matrix_solve(col + 1, K);
            // Убираем поставленного ферзя
            // После чего вернемся на шаг назад
            // (В предыдущий вызов функции, если такой был)
            // Или вернемся в цикл for и сделаем другой выбор на данном шаге
            board[row][col] = 0;
        }
    }
}

void queen_build_matrix(int K) {
    count_matrix = 0;// Счетчик решений
    for (int i = 0; i < K; i++)
        for (int j = 0; j < K; j++)
            board[i][j] = 0;// Заполняем матрицу нулями (база)
    printf("Способ 1: Матрица\n");
    queen_matrix_solve(0, K);
    // После вывода кол-ва решений отделим от другого способа и его выводов
    printf("Всего расстановок (матрица): %d\n\n", count_matrix);
}

// ОДНОМЕРНЫЕ МАССИВЫ

int S[MAX_K];          // занятые строки
int Q[MAX_K];          // номера строк с королевами в списке где индексы - номера столбцов
int R[2 * MAX_K];      // правые диагонали: (col - row) + (K - 1)
int L[2 * MAX_K];      // левые диагонали: col + row
int count2 = 0;

void queen_solve2(int col, int K) {
    for (int row = 0; row < K; row++) {
        int r_idx = (col - row) + (K - 1);
        int l_idx = col + row;
        // Диагонали и строка свободны (столбец свободен из принципа самого алгоритма)
        if (S[row] == 0 && R[r_idx] == 0 && L[l_idx] == 0) {
            // Ставим ферзя и занимаем диагонали и строку
            S[row] = 1;
            R[r_idx] = 1;
            L[l_idx] = 1;
            Q[col] = row;

            // Если ферзь поставлен на последний столбец - выведем расстановку
            if (col == K - 1) {
                count2++;
                printf("Решение %d: (", count2);
                for (int i = 0; i < K; i++) {
                    printf("%d", Q[i] + 1);
                    if (i < K - 1) {
                        printf(", ");
                    }
                }
                printf(")\n");
            }
            else {
                queen_solve2(col + 1, K);
            }
            // Откат
            S[row] = 0;
            R[r_idx] = 0;
            L[l_idx] = 0;
        }
    }
}

void queen_build_mas(int K) {
    // Заполним массивы начальными значениями (ферзей нет)
    count2 = 0;
    for (int i = 0; i < K; i++) {
        S[i] = 0;
        Q[i] = 0;
    }
    for (int i = 0; i < 2 * K; i++) {
        R[i] = 0;
        L[i] = 0;
    }

    printf("Способ 2: одномерные массивы\n");
    // Запускаем алгоритм поиска расстановок ферзей
    queen_solve2(0, K);
    printf("Всего расстановок: %d\n\n", count2);
}

// Основная функция

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int K; // Пользователь введет допустимое по времени исполнения программы значение
    printf("Введите K (1..%d): ", MAX_K);
    if (scanf("%d", &K) != 1 || K < 1 || K > MAX_K) {
        printf("Ошибка: K должно быть от 1 до %d.\n", MAX_K);
        return 1;
    }

    // Запуск алгоритмов
    queen_build_matrix(K);
    queen_build_mas(K);

    return 0;
}
