#pragma once

#include <stdio.h>
#include "event.h"

#define MAX_EVENTS 100     /* размер буфера событий */

/* Число записанных событий или -1 при ошибке записи. */
int archive_period(FILE* pfile, struct Event buffer[], int count,
	int* pduplicates);
