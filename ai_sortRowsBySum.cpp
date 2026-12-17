// Сортирует строки матрицы по возрастанию суммы элементов строки.
// Строки переставляются целиком (меняются указатели на строки),
// поэтому содержимое самих строк не копируется.
// Сортировка вставками — устойчивая: строки с равными суммами
// сохраняют исходный порядок.
void sortRowsBySum(int** a, int rows, int cols) {
    if (a == nullptr || rows <= 0 || cols <= 0) {
        return;
    }

    for (int i = 1; i < rows; ++i) {
        int* currentRow = a[i];
        int currentSum = rowSum(a, cols, i);

        int j = i - 1;
        while (j >= 0 && rowSum(a, cols, j) > currentSum) {
            a[j + 1] = a[j];
            --j;
        }

        a[j + 1] = currentRow;
    }
}
