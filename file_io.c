#include "file_io.h"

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
