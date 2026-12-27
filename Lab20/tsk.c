#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <windows.h>

// задание 1
void task1()
{
    FILE* in;
    char fname[50] = "numbers.txt";
    int a;
    int sum = 0;
    int n = 0;
    double avg;

    printf("Задание 1: Среднее арифметическое из файла\n\n");

    FILE* out = fopen(fname, "wt");
    if (out != NULL)
    {
        int i;
        printf("Создаём файл %s с числами...\n", fname);
        for (i = 1; i <= 10; i++)
        {
            fprintf(out, "%d\n", i * 5);
        }
        fclose(out);
        printf("Файл создан: 5, 10, 15, 20, 25, 30, 35, 40, 45, 50\n\n");
    }

    in = fopen(fname, "rt");
    if (in == NULL)
    {
        printf("Ошибка открытия файла %s\n", fname);
        return;
    }

    printf("Чтение файла %s:\n", fname);
    while (!feof(in))
    {
        if (fscanf(in, "%d", &a) == 1)
        {
            printf("  Считано: %d\n", a);
            sum += a;
            n++;
        }
    }

    fclose(in);
    if (n > 0)
    {
        avg = (double)sum / n;
        printf("\nСумма: %d\n", sum);
        printf("Количество чисел: %d\n", n);
        printf("Среднее арифметическое: %.2f\n", avg);
    }
    else
    {
        printf("Файл пуст!\n");
    }
}

// задание 2
void task2()
{
    FILE* in, * out;
    char in_fname[50], out_fname[50];
    double x;
    int n = 1;

    printf("\n\nЗадание 2 вариант 7: Добавить порядковый номер\n\n");
    printf("Введите имя входного файла (например, input.dat): ");
    scanf("%s", in_fname);

    char* dot = strchr(in_fname, '.');
    if (dot != NULL)
    {
        int len = dot - in_fname;
        strncpy(out_fname, in_fname, len);
        out_fname[len] = '\0';
        strcat(out_fname, "parity1.dat");
    }
    else
    {
        strcpy(out_fname, in_fname);
        strcat(out_fname, "parity1.dat");
    }

    printf("Имя выходного файла: %s\n\n", out_fname);

    in = fopen(in_fname, "rt");
    if (in == NULL)
    {
        printf("Ошибка открытия файла %s\n", in_fname);
        printf("Создаём тестовый файл...\n");

        in = fopen(in_fname, "wt");
        if (in == NULL)
        {
            printf("Не удалось создать файл!\n");
            return;
        }
        fprintf(in, "10.5\n");
        fprintf(in, "20.3\n");
        fprintf(in, "30.7\n");
        fprintf(in, "40.1\n");
        fprintf(in, "50.9\n");
        fclose(in);
        printf("Файл %s создан с числами: 10.5, 20.3, 30.7, 40.1, 50.9\n\n", in_fname);
        in = fopen(in_fname, "rt");
    }

    out = fopen(out_fname, "wt");
    if (out == NULL)
    {
        printf("Ошибка открытия файла %s для записи\n", out_fname);
        fclose(in);
        return;
    }

    printf("Обработка:\n");
    while (fscanf(in, "%lf", &x) == 1)
    {
        printf("  №%d: %.2f\n", n, x);
        fprintf(out, "%d %.2f\n", n, x);
        n++;
    }
    fclose(in);
    fclose(out);
    printf("\nРезультат записан в файл %s\n", out_fname);
}

// Дз вариант 7: Удалить все пробелы
void task_homework()
{
    FILE* in, * out;
    char in_fname[50], out_fname[50];
    char line[1000];
    int i, j;

    printf("\n\nДз вариант 7: Удалить все пробелы\n\n");
    printf("Введите имя входного файла (например, winter.txt): ");
    scanf("%s", in_fname);
    printf("Введите имя выходного файла: ");
    scanf("%s", out_fname);

    in = fopen(in_fname, "rt");
    if (in == NULL)
    {
        printf("Ошибка открытия файла %s\n", in_fname);
        printf("Создаём тестовый файл winter.txt...\n");

        in = fopen(in_fname, "wt");
        if (in == NULL)
        {
            printf("Не удалось создать файл!\n");
            return;
        }
        fprintf(in, "Зима пришла в наш город.\n");
        fprintf(in, "Снег покрыл все улицы белым покрывалом.\n");
        fprintf(in, "Дети лепят снеговика во дворе.\n");
        fclose(in);
        printf("Файл %s создан.\n\n", in_fname);

        in = fopen(in_fname, "rt");
    }

    out = fopen(out_fname, "wt");
    if (out == NULL)
    {
        printf("Ошибка открытия файла %s для записи\n", out_fname);
        fclose(in);
        return;
    }

    printf("Обработка файла:\n");
    while (fgets(line, sizeof(line), in) != NULL)
    {
        printf("  Было: \"%s\"", line);

        j = 0;
        for (i = 0; line[i] != '\0'; i++)
        {
            if (line[i] != ' ')
            {
                line[j++] = line[i];
            }
        }
        line[j] = '\0';

        printf("  Стало: \"%s\"\n", line);
        fprintf(out, "%s", line);
    }
    fclose(in);
    fclose(out);
    printf("\nРезультат записан в файл %s\n", out_fname);
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "rus");

    int choice;
    printf("Выберите задание:\n");
    printf("1 - Задание 1 (среднее арифметическое из файла)\n");
    printf("2 - Задание 2, вариант 7 (добавить порядковый номер)\n");
    printf("3 - Домашнее задание, вариант 7 (удалить пробелы)\n");
    printf("Ваш выбор: ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        task1();
        break;
    case 2:
        task2();
        break;
    case 3:
        task_homework();
        break;
    default:
        printf("Неверный выбор!\n");
    }

    return 0;
}