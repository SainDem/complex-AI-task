#include <iostream>   // для std::cin, std::cout
#include <cstdlib>    // для abs

// Объявления ранее сгенерированных функций.
int** createMatrix(int rows, int cols);
void printMatrix(int** a, int rows, int cols);
int rowSum(int** a, int cols, int row);
bool isSaddlePoint(int** a, int rows, int cols, int i, int j);
int findSaddlePoints(int** a, int rows, int cols);
void absMatrix(int** a, int rows, int cols);

// Сортирует строки матрицы по возрастанию суммы элементов строки.
// Строки переставляются целиком (меняются указатели на строки),
// поэтому содержимое самих строк не копируется.
void sortRowsBySum(int** a, int rows, int cols) {
    // Проверка корректности входных данных.
    if (a == nullptr || rows <= 0 || cols <= 0) {
        return;
    }

    // Простая сортировка вставками по массиву указателей на строки.
    for (int i = 1; i < rows; ++i) {
        // Запоминаем указатель на текущую строку и её сумму.
        int* currentRow = a[i];
        int currentSum = rowSum(a, cols, i);

        // Сдвигаем строки с большей суммой вправо.
        int j = i - 1;
        while (j >= 0 && rowSum(a, cols, j) > currentSum) {
            a[j + 1] = a[j];
            --j;
        }

        // Вставляем текущую строку на её место.
        a[j + 1] = currentRow;
    }
}

// Освобождает память, выделенную под матрицу.
void freeMatrix(int** a, int rows) {
    if (a == nullptr) {
        return;
    }
    for (int i = 0; i < rows; ++i) {
        delete[] a[i];
    }
    delete[] a;
}

int main() {
    int rows = 0, cols = 0;

    // Чтение размеров матрицы с клавиатуры.
    std::cout << "Введите rows и cols: ";
    std::cin >> rows >> cols;

    // Создание матрицы через createMatrix.
    int** matrix = createMatrix(rows, cols);

    // Если матрица не создана (некорректные размеры) — сообщаем и выходим.
    if (matrix == nullptr) {
        std::cout << "Некорректные размеры матрицы" << std::endl;
        return 0;
    }

    // Шаг 1: вывод исходной матрицы.
    std::cout << "\nИсходная матрица:" << std::endl;
    printMatrix(matrix, rows, cols);

    // Шаг 2: сортировка строк по сумме элементов.
    sortRowsBySum(matrix, rows, cols);
    std::cout << "\nПосле сортировки строк по сумме:" << std::endl;
    printMatrix(matrix, rows, cols);

    // Шаг 3: поиск седловых точек.
    std::cout << "\nСедловые точки:" << std::endl;
    int saddleCount = findSaddlePoints(matrix, rows, cols);
    std::cout << "Найдено седловых точек: " << saddleCount << std::endl;

    // Шаг 4: замена элементов на модули.
    absMatrix(matrix, rows, cols);
    std::cout << "\nПосле замены элементов на модули:" << std::endl;
    printMatrix(matrix, rows, cols);

    // Освобождение памяти, выделенной под матрицу.
    freeMatrix(matrix, rows);

    return 0;
}
