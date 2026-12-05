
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

/* Разница между самой поздней и самой ранней записью буфера, мин */
int timeSpan(const Event buf[], int count);

/* Добавление записи в буфер (1 - добавлено, 0 - буфер полон) */
int addEvent(Event buf[], int *count, int maxCount, Event e);

/* Буфер заполнен не менее чем на percent процентов? (1 - да, 0 - нет) */
int isFilled(int count, int maxCount, int percent);

/* Проверка регламента: 0 - рано, 1 - время, 2 - заполнение, 3 - оба условия */
int shouldArchive(const Event buf[], int count);

int main(void)
{
    Event buf[MAX_EVENTS];
    Event e;
    int count = 0, i, reason;
    const char *tests[3] = { "10:05 1 70 55", "10:30 2 80 40", "11:10 3 60 20" };

    setlocale(LC_ALL, ".UTF8");

    for (i = 0; i < 3; i++)
    {
        readEvent(tests[i], &e);
        addEvent(buf, &count, MAX_EVENTS, e);
        reason = shouldArchive(buf, count);
        printf("Записей: %d, Δt = %d мин, регламент: %d\n", count, timeSpan(buf, count), reason);
    }
    return 0;
}

/* Главная функция */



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


/* Разница между самой поздней и самой ранней записью буфера, мин */
int timeSpan(const Event buf[], int count)
{
    int i, t, min, max;

    if (count <= 0)
        return 0;
    min = toMinutes(&buf[0]);
    max = min;
    for (i = 1; i < count; i++)
    {
        t = toMinutes(&buf[i]);
        if (t < min)
            min = t;
        if (t > max)
            max = t;
    }
    return max - min;
}

/* Добавляет событие в буфер. Возвращает 1, если добавлено, и 0, если буфер полон */
int addEvent(Event buf[], int *count, int maxCount, Event e)
{
    if (*count >= maxCount)
        return 0;
    buf[*count] = e;
    (*count)++;
    return 1;
}

/* Буфер заполнен не менее чем на percent процентов? */
int isFilled(int count, int maxCount, int percent)
{
    return count * 100 >= maxCount * percent;
}

/* Проверка регламента.
   Возвращает 0 - архивировать рано, 1 - сработало время,
   2 - сработало заполнение, 3 - сработали оба условия */
int shouldArchive(const Event buf[], int count)
{
    int byTime, byFill;

    if (count <= 0)
        return 0;
    byTime = timeSpan(buf, count) >= ARCHIVE_MINUTES;
    byFill = isFilled(count, MAX_EVENTS, FILL_PERCENT);
    return byTime + 2 * byFill;
}
