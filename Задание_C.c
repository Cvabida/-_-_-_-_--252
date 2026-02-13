#include <math.h>
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>  
#define N 16

// Константы для графиков
#define SCREENW 60
#define SCREENH 40

// Структура для возврата результата с кодом ошибки
typedef struct {
    double value;
    int error_code;
} FunctionResult;

// Структура для результатов анализа монотонности
typedef struct {
    char result1[50];
    char result2[50];
    char result3[50];
    int error_code;
} MonotonicityResult;

// Структура для экстремумов
typedef struct {
    double min_x;
    double min_val;
    double max_x;
    double max_val;
    int error_code;
} ExtremumResult;

// Структура для поиска X по Y
typedef struct {
    double found_x[1000];
    int found_count;
    int error_code;
} FindXResult;

// Структура для результата построения графиков
typedef struct {
    char message[100];
    int error_code;
} PlotResult;

// ================================
// Объявления функций (прототипы)
// ================================

// Функции для вычисления f(x) - теперь возвращают структуру
FunctionResult f1(double x);
FunctionResult f2(double x);
FunctionResult f3(double x);
FunctionResult f(double x);

// Вспомогательные функции - теперь возвращают структуры
FunctionResult derivative(double x);
ExtremumResult find_extremum(double a, double b);
FindXResult find_x_for_y(double y, double a, double b);
int print_table(double a, double b, int points);  // Эта оставляем как есть, т.к. она возвращает int

// Функции анализа - возвращают структуры
MonotonicityResult analyze_monotonicity(void);
PlotResult plot_graphs_with_result(void);

// Функции меню
void print_menu();
int get_menu_choice();
void clear_input_buffer();
void print_error_message(int error_code);
void print_function_header();
int menu();

// Функции для графиков
double f1_plot(double x);
double f2_plot(double x);
double f3_plot(double x);
void plot(double x0, double x1, double (*f)(double));

// ================================
// Реализация функций
// ================================

int main() {
    setlocale(LC_CTYPE, "RUS");

    print_function_header();
    system("pause");

    return menu();
}

/*
 * Вычисление первой части функции: (cos 2x - 1) / x^2 для x < -1
 * Параметры:
 *   x - точка, в которой вычисляется функция
 * Возвращает:
 *   структуру FunctionResult с результатом и кодом ошибки
 */
FunctionResult f1(double x) {
    FunctionResult result = { 0.0, 0 };

    // Проверка на ноль в знаменателе
    if (fabs(x) < 1e-10) {
        result.error_code = -1; // Ошибка: деление на ноль
        return result;
    }

    double numerator = cos(2 * x) - 1;
    double denominator = x * x;
    result.value = numerator / denominator;

    // Проверка на NaN
    if (result.value != result.value) {
        result.error_code = -2; // Ошибка: результат не определен
    }

    return result;
}

/*
 * Вычисление второй части функции: 1 / корень_4(xtan(1-x)) для -1 <= x < 0
 * Параметры:
 *   x - точка, в которой вычисляется функция
 * Возвращает:
 *   структуру FunctionResult с результатом и кодом ошибки
 */
FunctionResult f2(double x) {
    FunctionResult result = { 0.0, 0 };

    double tan_arg = 1 - x;

    // Проверка на точки разрыва тангенса
    double cos_val = cos(tan_arg);
    if (fabs(cos_val) < 1e-10) {
        result.error_code = -1; // Ошибка: тангенс не определен
        return result;
    }

    double tan_val = tan(tan_arg);
    double inside = x * tan_val;

    // Проверка: выражение под корнем должно быть положительным
    if (inside <= 0) {
        result.error_code = -2; // Ошибка: выражение под корнем <= 0
        return result;
    }

    // Вычисляем корень 4-й степени
    double root = sqrt(sqrt(inside));

    if (fabs(root) < 1e-10) {
        result.error_code = -3; // Ошибка: деление на ноль
        return result;
    }

    result.value = 1.0 / root;

    // Проверка на NaN
    if (result.value != result.value) {
        result.error_code = -4; // Ошибка: результат не определен
    }

    return result;
}

/*
 * Вычисление третьей части функции: сумма от n=0 до 16: x^n / ln(nx + 4) для x >= 0
 * Параметры:
 *   x - точка, в которой вычисляется функция
 * Возвращает:
 *   структуру FunctionResult с результатом и кодом ошибки
 */
FunctionResult f3(double x) {
    FunctionResult result = { 0.0, 0 };

    double sum = 0.0;
    int valid_terms = 0;

    for (int i = 0; i <= N; i++) {
        double denominator_arg = i * x + 4;

        // Проверка аргумента логарифма
        if (denominator_arg <= 0) {
            continue; // Пропускаем этот член
        }

        double log_val = log(denominator_arg);

        // Проверка деления на ноль
        if (fabs(log_val) < 1e-10) {
            continue; // Пропускаем этот член
        }

        // Вычисляем x^i
        double numerator;
        if (i == 0) {
            numerator = 1.0;
        }
        else {
            numerator = pow(x, i);
        }

        sum += numerator / log_val;
        valid_terms++;
    }

    if (valid_terms == 0) {
        result.error_code = -1; // Ошибка: все члены суммы не определены
        return result;
    }

    result.value = sum;
    return result;
}

/*
 * Основная функция f(x)
 * Параметры:
 *   x - точка, в которой вычисляется функция
 * Возвращает:
 *   структуру FunctionResult с результатом и кодом ошибки
 */
FunctionResult f(double x) {
    if (x < -1) {
        return f1(x);
    }
    else if (x < 0) {
        return f2(x);
    }
    else {
        return f3(x);
    }
}

/*
 * Вычисление производной численным методом
 * Параметры:
 *   x - точка, в которой вычисляется производная
 * Возвращает:
 *   структуру FunctionResult с результатом и кодом ошибки
 */
FunctionResult derivative(double x) {
    FunctionResult result = { 0.0, 0 };

    // Адаптивный шаг в зависимости от величины x
    double h;
    if (fabs(x) < 1e-6) {
        h = 1e-6; // Для маленьких x
    }
    else {
        h = fabs(x) * 1e-6; // Относительный шаг
    }
    if (h < 1e-12) h = 1e-12; // Минимальный шаг
    if (h > 0.001) h = 0.001; // Максимальный шаг

    FunctionResult fx_plus = f(x + h);
    FunctionResult fx_minus = f(x - h);
    FunctionResult fx_center = f(x);

    // Пытаемся вычислить производную разными методами

    // 1. Центральная разностная производная (наиболее точная)
    if (fx_plus.error_code == 0 && fx_minus.error_code == 0) {
        result.value = (fx_plus.value - fx_minus.value) / (2 * h);
    }
    // 2. Правая производная
    else if (fx_plus.error_code == 0 && fx_center.error_code == 0) {
        result.value = (fx_plus.value - fx_center.value) / h;
    }
    // 3. Левая производная
    else if (fx_minus.error_code == 0 && fx_center.error_code == 0) {
        result.value = (fx_center.value - fx_minus.value) / h;
    }
    else {
        result.error_code = -1; // Не удалось вычислить производную
        return result;
    }

    // Проверка на корректность результата
    if (result.value != result.value) { // NaN
        result.error_code = -1;
    }

    return result;
}

/*
 * Анализ монотонности на трех диапазонах
 * Возвращает структуру с результатами анализа
 */
MonotonicityResult analyze_monotonicity(void) {
    MonotonicityResult result;
    result.error_code = 0;

    // Определяем три диапазона
    double ranges[3][2] = {
        {-5.0, -1.1},    // Для f1(x)
        {-1.0, -0.1},    // Для f2(x)
        {0.0, 2.0}       // Для f3(x)
    };

    char* results[3] = { result.result1, result.result2, result.result3 };

    for (int i = 0; i < 3; i++) {
        double a = ranges[i][0];
        double b = ranges[i][1];
        double mid = (a + b) / 2.0;  // середина интервала

        // Проверяем производную в середине интервала
        FunctionResult deriv = derivative(mid);

        if (deriv.error_code == 0) {
            if (fabs(deriv.value) < 1e-8) {
                strcpy(results[i], "ПОСТОЯННА");
            }
            else if (deriv.value > 0) {
                strcpy(results[i], "ВОЗРАСТАЕТ");
            }
            else {
                strcpy(results[i], "УБЫВАЕТ");
            }
        }
        else {
            strcpy(results[i], "НЕ ОПРЕДЕЛЕНО");
        }
    }

    return result;
}

/*
 * Поиск экстремумов на отрезке [a, b]
 * Параметры:
 *   a - начало отрезка
 *   b - конец отрезка
 * Возвращает:
 *   структуру ExtremumResult с результатами
 */
ExtremumResult find_extremum(double a, double b) {
    ExtremumResult result = { 0.0, 0.0, 0.0, 0.0, 0 };

    if (b <= a) {
        result.error_code = -1; // Ошибка: неверные параметры
        return result;
    }

    const int points = 1000;
    double step = (b - a) / (points - 1);

    // Инициализация - используем очень большие/маленькие числа
    result.min_val = 1e100;  // Очень большое число
    result.max_val = -1e100; // Очень маленькое число
    int found_points = 0;
    int first_valid = 1;

    for (int i = 0; i < points; i++) {
        double x = a + i * step;
        FunctionResult fres = f(x);

        if (fres.error_code == 0) {
            found_points++;

            if (first_valid) {
                // Для первой найденной точки инициализируем min и max
                result.min_val = fres.value;
                result.max_val = fres.value;
                result.min_x = x;
                result.max_x = x;
                first_valid = 0;
            }
            else {
                if (fres.value < result.min_val) {
                    result.min_val = fres.value;
                    result.min_x = x;
                }
                if (fres.value > result.max_val) {
                    result.max_val = fres.value;
                    result.max_x = x;
                }
            }
        }
    }

    if (found_points == 0) {
        result.error_code = -2; // Функция не определена на всем отрезке
    }

    return result;
}

/*
 * Поиск x для заданного Y на отрезке [a, b]
 * Параметры:
 *   y - искомое значение функции
 *   a - начало интервала поиска
 *   b - конец интервала поиска
 * Возвращает:
 *   структуру FindXResult с найденными x
 */
FindXResult find_x_for_y(double y, double a, double b) {
    FindXResult result;
    result.found_count = 0;
    result.error_code = 0;

    if (b <= a) {
        result.error_code = -1; // Ошибка: неверные параметры
        return result;
    }

    const int max_solutions = 1000; // Максимальное количество решений
    const double tolerance = 0.0001; // Фиксированная точность внутри функции

    // Сначала находим интервалы, где f(x)-y меняет знак
    const int scan_points = 1000;
    double step = (b - a) / (scan_points - 1);
    double prev_x = a;
    double prev_f, current_f;

    // Получаем значение в начальной точке
    FunctionResult fres = f(a);
    if (fres.error_code != 0) {
        // Если начальная точка не определена, ищем первую определенную
        for (int i = 1; i < scan_points; i++) {
            double x = a + i * step;
            fres = f(x);
            if (fres.error_code == 0) {
                prev_x = x;
                prev_f = fres.value;
                break;
            }
        }
        if (fres.error_code != 0) {
            result.error_code = -2; // Функция не определена на интервале
            return result;
        }
    }
    else {
        prev_f = fres.value;
    }

    // Сканируем интервал для поиска смены знака
    for (int i = 1; i < scan_points && result.found_count < max_solutions; i++) {
        double x = a + i * step;
        fres = f(x);

        if (fres.error_code == 0) {
            current_f = fres.value;

            // Проверяем, пересекает ли функция значение y на этом интервале
            if ((prev_f - y) * (current_f - y) <= 0) {
                // Нашли интервал с корнем, применяем метод половинного деления
                double left = prev_x;
                double right = x;
                double f_left = prev_f - y;
                double f_right = current_f - y;

                // Метод половинного деления
                int iterations = 0;
                int max_iter = 100;

                while ((right - left) > tolerance && iterations < max_iter) {
                    double mid = (left + right) / 2;
                    FunctionResult f_mid_res = f(mid);

                    if (f_mid_res.error_code != 0) {
                        // Если функция не определена в середине, сдвигаем границу
                        break;
                    }

                    double f_mid = f_mid_res.value - y;

                    if (f_mid == 0) {
                        left = mid;
                        right = mid;
                        break;
                    }

                    if (f_left * f_mid <= 0) {
                        right = mid;
                        f_right = f_mid;
                    }
                    else {
                        left = mid;
                        f_left = f_mid;
                    }

                    iterations++;
                }

                // Записываем найденное решение
                double solution = (left + right) / 2;

                // Проверяем, не дубликат ли это решение
                int is_duplicate = 0;
                for (int j = 0; j < result.found_count; j++) {
                    if (fabs(solution - result.found_x[j]) < tolerance) {
                        is_duplicate = 1;
                        break;
                    }
                }

                if (!is_duplicate) {
                    result.found_x[result.found_count] = solution;
                    result.found_count++;
                }
            }

            // Обновляем значения для следующего интервала
            prev_x = x;
            prev_f = current_f;
        }
    }

    if (result.found_count == 0) {
        result.error_code = -2; // Решения не найдены
    }

    return result;
}

/*
 * Вывод таблицы значений функции на отрезке [a, b]
 * с автоматической записью в файл table.txt
 * Параметры:
 *   a - начало интервала
 *   b - конец интервала
 *   points - количество точек в таблице
 * Возвращает:
 *   0 - успех
 *   -1 - ошибка: неверный интервал
 *   -2 - ошибка: не удалось открыть файл
 */
int print_table(double a, double b, int points) {
    if (b <= a || points <= 1) {
        return -1; // Ошибка: неверные параметры
    }

    const char* filename = "table.txt"; // Фиксированное имя файла

    // Открываем файл для записи (перезаписываем существующий)
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Ошибка: не удалось создать файл '%s'\n", filename);
        return -2;
    }

    double step = (b - a) / (points - 1);

    // Вывод на экран
    printf("\nТаблица значений f(x) на [%.3lf, %.3lf]\n", a, b);
    printf("Количество точек: %d\n", points);
    printf("Шаг: %.6lf\n", step);
    printf("----------------------------------------\n");
    printf("      x           f(x)\n");
    printf("----------------------------------------\n");

    // Заголовок в файл (простой, как в оригинале)
    fprintf(file, "Таблица значений f(x) на [%.3lf, %.3lf]\n", a, b);
    fprintf(file, "Количество точек: %d\n", points);
    fprintf(file, "Шаг: %.6lf\n", step);
    fprintf(file, "----------------------------------------\n");
    fprintf(file, "      x           f(x)\n");
    fprintf(file, "----------------------------------------\n");

    // Расчет и запись значений
    for (int i = 0; i < points; i++) {
        double x = a + i * step;
        FunctionResult fres = f(x);

        if (fres.error_code != 0) {
            // Ошибка вычисления
            printf("%10.6lf   не определено (ошибка: %d)\n", x, fres.error_code);
            fprintf(file, "%10.6lf   не определено (ошибка: %d)\n", x, fres.error_code);
        }
        else {
            // Успешное вычисление
            printf("%10.6lf   %12.6lf\n", x, fres.value);
            fprintf(file, "%10.6lf   %12.6lf\n", x, fres.value);
        }
    }

    // Закрываем файл
    fclose(file);

    printf("----------------------------------------\n");
    printf("Таблица успешно записана в файл: %s\n", filename);

    return 0; // Успех
}

/*
 * Печать сообщения об ошибке по коду
 */
void print_error_message(int error_code) {
    switch (error_code) {
    case -1:
        printf("Ошибка: деление на ноль\n");
        break;
    case -2:
        printf("Ошибка: результат не определен (NaN)\n");
        break;
    case -3:
        printf("Ошибка: выражение под корнем должно быть > 0\n");
        break;
    default:
        printf("Неизвестная ошибка: %d\n", error_code);
    }
}

// ================================
// Функции для графиков (как в предоставленном коде)
// ================================

/*
 * Функция f1(x) = (cos 2x - 1) / x^2 для x < -1
 */
double f1_plot(double x) {
    return (cos(2.0 * x) - 1.0) / (x * x);
}

/*
 * Функция f2(x) = 1 / (sqrt(-x) * tan(1 - x)) для -1 ≤ x < 0
 */
double f2_plot(double x) {
    return 1.0 / (sqrt(-x) * tan(1.0 - x));
}

/*
 * Функция f3(x) = Σ (x^n) / ln(nx + 4) для x ≥ 0 (частичная сумма)
 */
double f3_plot(double x) {
    double sum = 0.0;
    for (int n = 0; n < 20; n++) {
        double denominator = log(n * x + 4.0);
        if (denominator > 0 && !isnan(denominator)) {
            double term = pow(x, n) / denominator;
            sum += term;
        }
    }
    return sum;
}

/*
 * Построение графика функции в консоли
 * Параметры:
 *   x0 - начало интервала
 *   x1 - конец интервала
 *   f - указатель на функцию
 */
void plot(double x0, double x1, double (*f)(double)) {
    char screen[SCREENH][SCREENW];
    double x, y[SCREENW];
    double ymin = 0, ymax = 0;
    double hx, hy;
    int i, j;
    int xz, yz;

    hx = (x1 - x0) / (SCREENW - 1);

    // Вычисляем значения функции и находим min/max
    for (i = 0, x = x0; i < SCREENW; ++i, x += hx) {
        y[i] = f(x);
        if (i == 0 || y[i] < ymin) ymin = y[i];
        if (i == 0 || y[i] > ymax) ymax = y[i];
    }

    // Если все значения одинаковые, расширяем диапазон
    if (fabs(ymax - ymin) < 1e-10) {
        ymax += 1.0;
        ymin -= 1.0;
    }

    hy = (ymax - ymin) / (SCREENH - 1);

    // Положение осей координат
    yz = (int)floor((ymax - 0) / hy + 0.5);
    if (yz < 0) yz = 0;
    if (yz >= SCREENH) yz = SCREENH - 1;

    xz = (int)floor((0.0 - x0) / hx + 0.5);
    if (xz < 0) xz = 0;
    if (xz >= SCREENW) xz = SCREENW - 1;

    // Построение осей и заполнение пробелами
    for (j = 0; j < SCREENH; ++j) {
        for (i = 0; i < SCREENW; ++i) {
            if (j == yz && i == xz) {
                screen[j][i] = '+';
            }
            else if (j == yz) {
                screen[j][i] = '-';
            }
            else if (i == xz) {
                screen[j][i] = '|';
            }
            else {
                screen[j][i] = ' ';
            }
        }
    }

    // Наносим точки графика
    for (i = 0; i < SCREENW; ++i) {
        j = (int)floor((ymax - y[i]) / hy + 0.5);
        if (j >= 0 && j < SCREENH) {
            screen[j][i] = '*';
        }
    }

    // Выводим результат
    for (j = 0; j < SCREENH; ++j) {
        for (i = 0; i < SCREENW; ++i) {
            putchar(screen[j][i]);
        }
        putchar('\n');
    }
}

/*
 * Построение графиков с возвратом результата
 * Возвращает структуру PlotResult
 */
PlotResult plot_graphs_with_result(void) {
    PlotResult result;
    result.error_code = 0;

    // Рисуем графики
    printf("\n--- Построение графиков функции f(x) ---\n\n");

    printf("f1(x) = (cos2x - 1)/x^2 для x < -1\n");
    printf("Интервал [-5, -1.1]:\n");
    plot(-5.0, -1.1, f1_plot);

    printf("\nf2(x) = 1/(sqrt(-x)*tan(1-x)) для -1 ≤ x < 0\n");
    printf("Интервал [-1, -0.1]:\n");
    plot(-1.0, -0.1, f2_plot);

    printf("\nf3(x) = Σ x^n/ln(nx+4) для x ≥ 0\n");
    printf("Интервал [0, 2]:\n");
    plot(0.0, 2.0, f3_plot);

    // Возвращаем результат
    strcpy(result.message, "Графики успешно построены");
    return result;
}

// ================================
// Функции меню и интерфейса
// ================================

void print_menu() {
    printf("\n\n\n\n =====================================================\n");
    printf("|                         Меню                        |\n");
    printf("|                   Выберите действие                 |\n");
    printf("|                                                     |\n");
    printf("|    1. Значение функции в точке                      |\n");
    printf("|    2. Таблица значений                              |\n");
    printf("|    3. Анализ монотонности                           |\n");
    printf("|    4. Поиск X по Y                                  |\n");
    printf("|    5. Производная в точке                           |\n");
    printf("|    6. Графики функции                               |\n");
    printf("|    0. Выход                                         |\n");
    printf("|                                                     |\n");
    printf(" =====================================================\n");
}

int get_menu_choice() {
    int choice;
    printf("Выберите операцию: ");
    if (scanf("%d", &choice) != 1) {
        clear_input_buffer();
        return -1;
    }
    return choice;
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void print_function_header() {
    printf(" =====================================================\n");
    printf("|                        Функция                      |\n");
    printf("|                                                     |\n");
    printf("|          /                                          |\n");
    printf("|         |   cos 2x - 1          x < - 1             |\n");
    printf("|         |      x^2                                  |\n");
    printf("|         |                                           |\n");
    printf("|         |  ________1_______     -1 <= x < 0         |\n");
    printf("| f(x) = <   4sqrt(x)tan(1-x)                         |\n");
    printf("|         |                                           |\n");
    printf("|         |  __16                                     |\n");
    printf("|         |  \\       ___x^n___   x >= 0               |\n");
    printf("|         |  /_n=0     ln(nx+4)                       |\n");
    printf("|         |                                           |\n");
    printf("|          \\                                          |\n");
    printf("|                                                     |\n");
    printf(" =====================================================\n");
}

int menu() {
    int choice;

    do {
        print_menu();
        choice = get_menu_choice();

        switch (choice) {
        case 1: {
            // Значение функции в точке
            double x;
            printf("\n--- Значение f(x) в точке ---\n");
            printf("Введите x: ");
            if (scanf("%lf", &x) != 1) {
                printf("Ошибка ввода!\n");
                clear_input_buffer();
                break;
            }

            FunctionResult fres = f(x);
            if (fres.error_code == 0) {
                printf("f(%.6lf) = %.10lf\n", x, fres.value);
            }
            else {
                printf("Ошибка вычисления f(x) в точке x = %.6lf\n", x);
                print_error_message(fres.error_code);
            }
            break;
        }

        case 2: {
            // Таблица значений
            double a, b;
            int points;
            printf("\n--- Таблица значений f(x) ---\n");
            printf("Введите начало интервала a: ");
            if (scanf("%lf", &a) != 1) {
                printf("Ошибка ввода!\n");
                clear_input_buffer();
                break;
            }
            printf("Введите конец интервала b: ");
            if (scanf("%lf", &b) != 1) {
                printf("Ошибка ввода!\n");
                clear_input_buffer();
                break;
            }
            printf("Введите количество точек: ");
            if (scanf("%d", &points) != 1 || points <= 1) {
                printf("Ошибка: количество точек должно быть > 1\n");
                clear_input_buffer();
                break;
            }

            int error = print_table(a, b, points);
            if (error != 0) {
                printf("Ошибка создания таблицы!\n");
            }
            break;
        }

        case 3: {
            // Анализ монотонности
            printf("\n--- Анализ монотонности функции ---\n\n");

            // Вызываем функцию анализа
            MonotonicityResult result = analyze_monotonicity();

            if (result.error_code == 0) {
                // Выводим результаты
                printf("1. f1(x) = (cos 2x - 1) / x^2\n");
                printf("   На интервале [-5.0, -1.1]: %s\n\n", result.result1);

                printf("2. f2(x) = 1 / корень_4(x * tan(1-x))\n");
                printf("   На интервале [-1.0, -0.1]: %s\n\n", result.result2);

                printf("3. f3(x) = Σ x^n / ln(nx+4)\n");
                printf("   На интервале [0.0, 2.0]: %s\n\n", result.result3);
            }
            else {
                printf("Ошибка анализа монотонности!\n");
            }
            break;
        }

        case 4: {
            // Поиск X по Y 
            double y, a, b;

            printf("\n--- Поиск x для заданного Y ---\n");
            printf("Введите значение Y: ");
            if (scanf("%lf", &y) != 1) {
                printf("Ошибка ввода!\n");
                clear_input_buffer();
                break;
            }
            printf("Введите начало интервала поиска a: ");
            if (scanf("%lf", &a) != 1) {
                printf("Ошибка ввода!\n");
                clear_input_buffer();
                break;
            }
            printf("Введите конец интервала поиска b: ");
            if (scanf("%lf", &b) != 1) {
                printf("Ошибка ввода!\n");
                clear_input_buffer();
                break;
            }

            FindXResult result = find_x_for_y(y, a, b);
            if (result.error_code == 0) {
                printf("\nНайдено %d значений x таких, что f(x) = %.6lf на [%.3lf, %.3lf]:\n",
                    result.found_count, y, a, b);
                for (int i = 0; i < result.found_count; i++) {
                    printf("  x = %.6lf\n", result.found_x[i]);
                }
            }
            else if (result.error_code == -2) {
                printf("Значения x с f(x) = %.6lf не найдены на отрезке [%.3lf, %.3lf]\n", y, a, b);
            }
            else {
                printf("Ошибка поиска значений!\n");
            }
            break;
        }

        case 5: {
            // Производная в точке
            double x;
            printf("\n--- Производная в точке ---\n");
            printf("Введите x: ");
            if (scanf("%lf", &x) != 1) {
                printf("Ошибка ввода!\n");
                clear_input_buffer();
                break;
            }

            FunctionResult deriv = derivative(x);
            if (deriv.error_code == 0) {
                printf("f'(%.6lf) = %.10lf\n", x, deriv.value);
            }
            else {
                printf("Ошибка вычисления производной в точке x = %.6lf\n", x);
            }
            break;
        }

        case 6: {
            // Графики функции
            printf("\n--- Построение графиков ---\n");

            // Вызываем функцию построения графиков
            PlotResult result = plot_graphs_with_result();

            if (result.error_code == 0) {
                // Выводим результат
                printf("\n%s\n", result.message);
            }
            else {
                printf("Ошибка построения графиков!\n");
            }
            break;
        }

        case 0:
            printf("Остановка программы.\n");
            break;

        case -1:
            printf("Неверный ввод! Пожалуйста, введите число.\n");
            break;

        default:
            printf("Неизвестная операция. Введите '1, 2, 3, 4, 5, 6, 0'\n");
        }

        if (choice != 0) {
            printf("\nНажмите Enter для продолжения...");
            clear_input_buffer();
            getchar();
        }

    } while (choice != 0);

    return 0;
}