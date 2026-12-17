#include <iostream>   // для std::cin, std::cout
#include <iomanip>    // для std::setw, std::right
#include <cstdlib>    // для std::abs

// Создаёт матрицу размера rows x cols, выделяя память через new.
// Заполняет элементы по правилу a[i][j] = std::abs(i - j) * 3.
// Если rows <= 0 или cols <= 0 — возвращает nullptr без выделения памяти.
// Владение выделенной памятью передаётся вызывающему коду:
// вызывающий должен освободить каждую строку (delete[] matrix[i])
// и сам массив указателей (delete[] matrix).
int** createMatrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        return nullptr;
    }

    int** matrix = new int*[rows];

    for (int i = 0; i < rows; ++i) {
        matrix[i] = new int[cols];
        for (int j = 0; j < cols; ++j) {
            matrix[i][j] = std::abs(i - j) * 3;
        }
    }

    return matrix;
}

// Выводит матрицу a размера rows x cols в табличном виде.
// Каждый элемент выводится в поле шириной 4 с выравниванием по правому краю.
// Если указатель nullptr или размеры неположительные — выводит "(пустая матрица)"
// и не обращается к памяти по указателю a.
void printMatrix(int** a, int rows, int cols) {
    if (a == nullptr || rows <= 0 || cols <= 0) {
        std::cout << "(пустая матрица)" << std::endl;
        return;
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            std::cout << std::right << std::setw(4) << a[i][j];
        }
        std::cout << std::endl;
    }
}

// Возвращает сумму элементов строки row матрицы a (cols элементов в строке).
// Если указатель nullptr, cols <= 0 или row < 0 — возвращает 0,
// не обращаясь к памяти по указателю a.
// Примечание: функция доверяет вызывающему, что row находится в пределах
// allocated rows (rows в сигнатуру не передаётся).
int rowSum(int** a, int cols, int row) {
    if (a == nullptr || cols <= 0 || row < 0) {
        return 0;
    }

    int sum = 0;
    for (int j = 0; j < cols; ++j) {
        sum += a[row][j];
    }

    return sum;
}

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

// Проверяет, является ли элемент a[i][j] седловой точкой:
// он должен быть минимальным в строке i И максимальным в столбце j.
// Возвращает false при некорректных аргументах (nullptr, неположительные
// размеры, индексы вне диапазона).
// Особые случаи:
//   1x1 — единственный элемент одновременно минимум строки и максимум
//         столбца, поэтому возвращается true;
//   1xm — элемент минимален в строке тривиально (строка из одного элемента),
//         нужно проверить только максимальность в столбце;
//   nx1 — элемент максимален в столбце тривиально (столбец из одного элемента),
//         нужно проверить только минимальность в строке.
bool isSaddlePoint(int** a, int rows, int cols, int i, int j) {
    if (a == nullptr || rows <= 0 || cols <= 0 ||
        i < 0 || i >= rows || j < 0 || j >= cols) {
        return false;
    }

    int value = a[i][j];

    for (int c = 0; c < cols; ++c) {
        if (a[i][c] < value) {
            return false;
        }
    }

    for (int r = 0; r < rows; ++r) {
        if (a[r][j] > value) {
            return false;
        }
    }

    return true;
}

// Находит все седловые точки матрицы a размера rows x cols.
// Для каждой найденной точки выводит в std::cout её координаты (i, j)
// и значение. Возвращает количество найденных седловых точек.
// Если указатель nullptr или размеры неположительные — выводит
// "Седловых точек нет" и возвращает 0.
// Если седловых точек не найдено — также выводит "Седловых точек нет" и возвращает 0.
int findSaddlePoints(int** a, int rows, int cols) {
    if (a == nullptr || rows <= 0 || cols <= 0) {
        std::cout << "Седловых точек нет" << std::endl;
        return 0;
    }

    int count = 0;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (isSaddlePoint(a, rows, cols, i, j)) {
                std::cout << "(" << i << ", " << j << ") = " << a[i][j] << std::endl;
                ++count;
            }
        }
    }

    if (count == 0) {
        std::cout << "Седловых точек нет" << std::endl;
    }

    return count;
}

// Заменяет каждый элемент матрицы a размера rows x cols на его модуль.
// Если указатель nullptr или размеры неположительные — ранний выход
// без обращения к памяти по указателю a.
void absMatrix(int** a, int rows, int cols) {
    if (a == nullptr || rows <= 0 || cols <= 0) {
        return;
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            a[i][j] = std::abs(a[i][j]);
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    int rows = 6, cols = 4;

    std::cout << "Введите 0rows и cols:(для базового прогона введите 6 4) ";
    std::cin >> rows >> cols;

    int** matrix = createMatrix(rows, cols);

    if (matrix == nullptr) {
        std::cout << "Некорректные размеры матрицы" << std::endl;
        return 0;
    }

    std::cout << "\nИсходная матрица:" << std::endl;
    printMatrix(matrix, rows, cols);

    sortRowsBySum(matrix, rows, cols);
    std::cout << "\nПосле сортировки строк по сумме:" << std::endl;
    printMatrix(matrix, rows, cols);

    std::cout << "\nСедловые точки:" << std::endl;
    int saddleCount = findSaddlePoints(matrix, rows, cols);
    std::cout << "Найдено седловых точек: " << saddleCount << std::endl;

    absMatrix(matrix, rows, cols);
    std::cout << "\nПосле замены элементов на модули:" << std::endl;
    printMatrix(matrix, rows, cols);

    // Освобождение памяти — владение принадлежит main,
    // освобождаем один раз после всех операций.
    for (int i = 0; i < rows; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;

    return 0;
}
