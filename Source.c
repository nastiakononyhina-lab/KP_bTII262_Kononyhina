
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

/* ===== Объявления функций (прототипы) ===== */

/* Время события в минутах от начала суток */
int toMinutes(const Event *e);
/* Разбор строки сообщения в запись Event (1 - верно, 0 - ошибка формата) */
int readEvent(const char *line, Event *e);
void printEvent(const Event *e);

/* Главная функция */

int main(void)
{
    Event e;
    int i;
    const char *tests[3] = { "10:05 1 70 55", "25:10 1 2 3", "abc" };

    setlocale(LC_ALL, ".UTF8");

    for (i = 0; i < 3; i++)
    {
        if (readEvent(tests[i], &e))
        {
            printf("Верно: ");
            printEvent(&e);
            printf("\n");
        }
        else
        {
            printf("Ошибка формата: %s\n", tests[i]);
        }
    }
    return 0;
}


/* ===== Определения функций ===== */

/* Время события в минутах от начала суток */
int toMinutes(const Event *e)
{
    return e->h * 60 + e->m;
}

/* Разбирает строку и заполняет событие. Возвращает 1, если строка верна, иначе 0 */
int readEvent(const char *line, Event *e)
{
    int h, m, node, hits, misses, n;
    char extra;

    /* шестой элемент %c нужен, чтобы заметить лишние символы в конце строки */
    n = sscanf(line, "%d:%d %d %d %d %c", &h, &m, &node, &hits, &misses, &extra);
    if (n != 5)
        return 0;
    if (h < 0 || h > 23 || m < 0 || m > 59)
        return 0;
    if (node < 1 || hits < 0 || misses < 0)
        return 0;

    e->h = h;
    e->m = m;
    e->node = node;
    e->hits = hits;
    e->misses = misses;
    return 1;
}

void printEvent(const Event *e)
{
    printf("%02d:%02d узел %d, hits %d, misses %d",
           e->h, e->m, e->node, e->hits, e->misses);
}