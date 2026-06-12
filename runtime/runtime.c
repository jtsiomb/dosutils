#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <process.h>

const char *timestr(unsigned long sec);

int main(int argc, char **argv)
{
	time_t tm0, tm;

	if(!argv[1]) return 0;

	tm0 = time(0);

	spawnvp(P_WAIT, argv[1], (const char**)argv + 1);

	tm = time(0) - tm0;
	printf("\nruntime %s\n", timestr(tm));
	return 0;
}

const char *timestr(unsigned long sec)
{
	unsigned long min, hr, days;
	static char buf[64];
	char *dest = buf;

	min = sec / 60;
	sec %= 60;

	hr = min / 60;
	min %= 60;

	days = hr / 24;
	hr %= 24;

	if(days) {
		dest += sprintf(dest, "%lu days, ", days);
	}
	if(days | hr) {
		dest += sprintf(dest, "%lu:%lum ", hr, min);
	} else {
		dest += sprintf(dest, "%lum ", min);
	}
	sprintf(dest, "%lus\n", sec);
	return buf;
}
