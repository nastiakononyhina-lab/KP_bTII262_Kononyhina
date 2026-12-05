
/*
 * Курсовой проект: «Формирование и анализ архива событий инфраструктуры»
 * Вариант 29. Кэш-сервер.
 * Студентка: Кононыхина А. В., группа бТИИ-262, ВГТУ
 *
 * Формат сообщения:  час:минута node hits misses
 * Регламент:         архивировать через 60 минут ИЛИ при заполнении буфера на 90 %
 * Дубликат:          совпадают node, hits и misses (время не учитывается)
 * Поиск:             запись с максимальным значением hits
 * Сортировка:        по времени по возрастанию
 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_EVENTS      10
#define ARCHIVE_MINUTES 60
#define FILL_PERCENT    90
#define LINE_LEN        100
#define INPUT_FILE      "events.txt"
#define ARCHIVE_FILE    "archive.txt"

/* Одно событие кэш-сервера */
typedef struct {
    int h;       /* час, 0..23 */
    int m;       /* минута, 0..59 */
    int node;    /* номер узла */
    int hits;    /* число попаданий в кэш */
    int misses;  /* число промахов кэша */
} Event;

/* Счётчики для итогового отчёта */
typedef struct {
    int received;   /* получено сообщений */
    int invalid;    /* некорректных */
    int before;     /* записей до фильтрации */
    int duplicates; /* отброшено дубликатов */
    int written;    /* записано в архив */
    int periods;    /* архивных периодов */
} Stats;

/* Главная функция */
int main(void)
{
    setlocale(LC_ALL, ".UTF8");
    printf("Архив событий кэш-сервера, вариант 29\n");
    return 0;
}
