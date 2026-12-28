#pragma once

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
