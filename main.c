/*
 * Автор: Баженова Валерия Андреевна, группа бТИИ-261
 * Курсовой проект: формирование архива событий инфраструктуры
 * Вариант 14. API-шлюз (уровень 1, базовый)
 *
 * Этап 1: чтение сообщений из файла input.txt и разбор формата
 * "час:минута node requests response".
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

#define LINE_SIZE 256      /* размер строки входного файла */

 /* запись о событии API-шлюза */
struct Event {
	int h;          /* час */
	int m;          /* минута */
	int node;       /* идентификатор узла */
	int requests;   /* количество запросов */
	int response;   /* количество ответов */
};

int main(void)
{
	struct Event event;
	FILE* pinput;
	char line[LINE_SIZE];
	int received = 0;

	pinput = fopen("input.txt", "r");
	if (pinput == NULL) {
		printf("Не удалось открыть файл input.txt\n");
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
		printf("%02d:%02d %02d %d %d\n", event.h, event.m,
			event.node, event.requests, event.response);
	}

	fclose(pinput);
	printf("Получено событий: %d\n", received);
	return 0;
}