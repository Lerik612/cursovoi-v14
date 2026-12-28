#include "event.h"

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
