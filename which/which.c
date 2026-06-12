#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int which(const char *bin);

char **path;
int numpath, pathlen;

int main(int argc, char **argv)
{
	int i;
	char *env, *buf, *s, *d;
	int num;

	if((env = getenv("PATH")) && *env) {
		num = 1;
		s = env;
		while(*s) {
			if(*s++ == ';') num++;
		}
		if(!(path = malloc(num * sizeof *path))) {
			fprintf(stderr, "failed to allocate path table (%d elem)\n", num);
			return 1;
		}
		pathlen = s - env;
		if(!(buf = malloc(pathlen + 1))) {
			fprintf(stderr, "failed to allocate path buffer\n");
			return 1;
		}

		s = env;
		d = buf;
		path[0] = d;
		numpath = 1;
		while((*d = *s++)) {
			if(*d == ';') {
				*d = 0;
				path[numpath++] = d + 1;
			}
			d++;
		}
	}

	for(i=1; i<argc; i++) {
		if(which(argv[i]) == -1) {
			fprintf(stderr, "%s not found\n", argv[i]);
		}
	}
	return 0;
}

int fexists(const char *path)
{
	FILE *fp;
	if((fp = fopen(path, "rb"))) {
		fclose(fp);
		return 1;
	}
	return 0;
}

static int strcmp_case(const char *astr, const char *bstr)
{
	char a, b = 0;
	while((a = tolower(*astr++)) && (b = tolower(*bstr++)) && a == b);
	if(a != b) return a - b;
	return 0;
}

int which(const char *bin)
{
	int i, j;
	char *buf, *suffix;
	/* this is the order DOS checks for executables */
	static const char *bintypes[] = {".com", ".exe", ".bat", 0};

	if((suffix = strrchr(bin, '.'))) {
		for(i=0; bintypes[i]; i++) {
			if(strcmp_case(suffix, bintypes[i]) == 0) {
				break;
			}
		}
		if(bintypes[i] == 0) {
			fprintf(stderr, "invalid suffix for executable: %s\n", bin);
			return -1;
		}
	}

	if(!(buf = malloc(pathlen + strlen(bin) + 5))) {
		fprintf(stderr, "failed to allocate path buffer\n");
		abort();
	}

	if(suffix) {
		strcpy(buf, bin);
		if(fexists(buf)) {
			goto found;
		}
	} else {
		for(i=0; bintypes[i]; i++) {
			sprintf(buf, "%s%s", bin, bintypes[i]);
			if(fexists(buf)) {
				goto found;
			}
		}
	}

	if(!path) return -1;

	for(i=0; i<numpath; i++) {
		if(suffix) {
			sprintf(buf, "%s\\%s", path[i], bin);
			if(fexists(buf)) {
				goto found;
			}
		} else {
			for(j=0; bintypes[j]; j++) {
				sprintf(buf, "%s\\%s%s", path[i], bin, bintypes[j]);
				if(fexists(buf)) {
					goto found;
				}
			}
		}
	}

	free(buf);
	return -1;

found:
	puts(buf);
	free(buf);
	return 0;
}
