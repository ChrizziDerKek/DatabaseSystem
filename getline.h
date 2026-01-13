#pragma once

//credits https://github.com/CostantinoGrana/msvc_getline/blob/master/getline.c

typedef long long ssize_t;

static void fseterr(FILE* fp)
{
	struct file {
		unsigned char* ptr;
		unsigned char* base;
		int cnt;
		int flag;
		int file;
		int charbuf;
		int bufsiz;
	};
	((struct file*)fp)->flag |= 0x10;
}

ssize_t getdelim(char** lineptr, size_t* n, int delim, FILE* stream)
{
	if (lineptr == NULL || n == NULL || stream == NULL || (*lineptr == NULL && *n != 0)) {
		errno = EINVAL;
		return -1;
	}
	if (feof(stream) || ferror(stream))
		return -1;
	if (*lineptr == NULL) {
		*n = 0x100;
		*lineptr = malloc(*n);
		if (*lineptr == NULL) {
			fseterr(stream);
			errno = ENOMEM;
			return -1;
		}
	}
	ssize_t nread = 0;
	int c = EOF;
	while (c != delim) {
		c = fgetc(stream);
		if (c == EOF)
			break;
		if (nread >= (ssize_t)(*n - 1)) {
			size_t newn = *n * 2;
			char* newptr = realloc(*lineptr, newn);
			if (newptr == NULL) {
				fseterr(stream);
				errno = ENOMEM;
				return -1;
			}
			*lineptr = newptr;
			*n = newn;
		}
		(*lineptr)[nread++] = c;
	}
	if (c == EOF && nread == 0)
		return -1;
	(*lineptr)[nread] = 0;
	return nread;
}

ssize_t getline(char** lineptr, size_t* n, FILE* stream)
{
	return getdelim(lineptr, n, '\n', stream);
}