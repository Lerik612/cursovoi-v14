/*
 * Автор: Баженова Валерия Андреевна, группа бТИИ-261
 * Курсовой проект: формирование архива событий инфраструктуры
 * Вариант 14. API-шлюз (уровень 1, базовый)
 *
 * Программа читает сообщения из файла input.txt, накапливает их
 * в буфере и через 60 минут записывает период в файл archive.txt.
 * Дубликаты удаляются до записи в архив.
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <locale.h>

#define LINE_SIZE 256      /* размер строки входного файла */
#define MAX_EVENTS 100     /* размер буфера событий */
#define ARCHIVE_TIME 60    /* регламент архивации, минут */
#define DAY_MINUTES 1440   /* число минут в сутках */

 /* запись о событии API-шлюза */
struct Event {
	int h;          /* час */
	int m;          /* минута */
	int node;       /* идентификатор узла */
	int requests;   /* количество запросов */
	int response;   /* количество ответов */
};

int event_time(struct Event event);
int is_duplicate(struct Event event, struct Event events[], int count);
/* Число записанных событий или -1 при ошибке записи. */
int archive_period(FILE* pfile, struct Event buffer[], int count,
	int* pduplicates);

int main(void)
{
	setlocale(LC_ALL, ".UTF-8");
	struct Event buffer[MAX_EVENTS];
	struct Event event;
	FILE* pinput;
	FILE* parchive;
	char line[LINE_SIZE];
	int count = 0;
	int received = 0;
	int periods = 0;
	int duplicates = 0;
	int duplicates_total = 0;
	int unique = 0;
	int written_total = 0;
	int diff;
	int error = 0;

	pinput = fopen("input.txt", "r");
	if (pinput == NULL) {
		printf("Не удалось открыть файл input.txt\n");
		return 1;
	}

	parchive = fopen("archive.txt", "w");
	if (parchive == NULL) {
		printf("Не удалось создать файл archive.txt\n");
		fclose(pinput);
		return 1;
	}

	while (fgets(line, LINE_SIZE, pinput) != NULL) {
		if (sscanf(line, "%d:%d %d %d %d", &event.h, &event.m,
			&event.node, &event.requests, &event.response) != 5) {
			continue;
		}
		if (event.h < 0 || event.h > 23 || event.m < 0 || event.m > 59) {
			continue;
		}
		received++;

		if (count > 0) {
			diff = event_time(event) - event_time(buffer[0]);
			if (diff < 0) {
				diff = diff + DAY_MINUTES;
			}
			if (diff >= ARCHIVE_TIME || count >= MAX_EVENTS) {
				unique = archive_period(parchive, buffer, count, &duplicates);
				if (unique < 0) {
					error = 1;
					break;
				}
				periods++;
				printf("Период %d: событий %d, дубликатов %d, в архив %d\n",
					periods, count, duplicates, unique);
				duplicates_total = duplicates_total + duplicates;
				written_total = written_total + unique;
				count = 0;
			}
		}

		buffer[count] = event;
		count++;
	}

	if (!error && count > 0) {
		unique = archive_period(parchive, buffer, count, &duplicates);
		if (unique < 0) {
			error = 1;
		}
		else {
			periods++;
			printf("Период %d (остаток): событий %d, дубликатов %d, "
				"в архив %d\n", periods, count, duplicates, unique);
			duplicates_total += duplicates;
			written_total += unique;
		}
	}

	if (error) {
		printf("Ошибка записи в archive.txt\n");
	}
	fclose(pinput);
	if (fclose(parchive) != 0) {
		printf("Ошибка закрытия archive.txt\n");
		error = 1;
	}
	if (error) {
		return 1;
	}
	printf("\nПолучено событий: %d\n", received);
	printf("Удалено дубликатов: %d\n", duplicates_total);
	printf("Записано в архив: %d\n", written_total);
	return 0;
}

/* Время в минутах от начала суток. */
int event_time(struct Event event)
{
	return event.h * 60 + event.m;
}

int is_duplicate(struct Event event, struct Event events[], int count)
{
	int i;

	for (i = 0; i < count; i++) {
		if (events[i].node == event.node &&
			events[i].requests == event.requests &&
			events[i].response == event.response) {
			return 1;
		}
	}
	return 0;
}

int archive_period(FILE* pfile, struct Event buffer[], int count,
	int* pduplicates)
{
	struct Event unique[MAX_EVENTS];
	int unique_count = 0;
	int duplicates = 0;
	int i;

	for (i = 0; i < count; i++) {
		if (is_duplicate(buffer[i], unique, unique_count)) {
			duplicates++;
			continue;
		}
		unique[unique_count] = buffer[i];
		unique_count++;
	}

	for (i = 0; i < unique_count; i++) {
		if (fprintf(pfile, "%02d:%02d %02d %d %d\n",
			unique[i].h, unique[i].m, unique[i].node,
			unique[i].requests, unique[i].response) < 0) {
			return -1;
		}
	}
	*pduplicates = duplicates;
	return unique_count;
}
