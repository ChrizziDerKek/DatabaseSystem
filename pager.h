#pragma once

typedef struct {
	FILE* descriptor;
	const char* filename;
	uint length;
	uint npages;
	void* pages[TABLE_MAX_PAGES];
} Pager;

Pager* PagerOpen(const char* filename)
{
	FILE* fd = fopen(filename, "ab+");
	if (!fd) {
		printf("Unable to open file\n");
		exit(EXIT_FAILURE);
	}
	fseek(fd, 0, SEEK_END);
	uint length = ftell(fd);
	fseek(fd, 0, SEEK_SET);
	Pager* pager = (Pager*)malloc(sizeof(Pager));
	if (!pager)
		return pager;
	pager->descriptor = fd;
	pager->filename = filename;
	pager->length = length;
	pager->npages = length / PAGE_SIZE;
	if (length % PAGE_SIZE != 0) {
		printf("DB file is corrupted\n");
		exit(EXIT_FAILURE);
	}
	for (uint i = 0; i < TABLE_MAX_PAGES; i++)
		pager->pages[i] = NULL;
	return pager;
}

#pragma warning(push)
#pragma warning(disable: 6385)
#pragma warning(disable: 6386)
void* GetPage(Pager* pager, uint npage)
{
	if (npage > TABLE_MAX_PAGES) {
		printf("Tried to fetch out of bounds page number\n");
		exit(EXIT_FAILURE);
	}
	if (pager->pages[npage] == NULL) {
		void* page = malloc(PAGE_SIZE);
		if (!page)
			return page;
		uint npages = pager->length / PAGE_SIZE;
		if (pager->length % PAGE_SIZE)
			npages++;
		if (npage <= npages) {
			fseek(pager->descriptor, npage * PAGE_SIZE, SEEK_SET);
			size_t bytes = fread(page, PAGE_SIZE, 1, pager->descriptor);
			if (bytes == -1) {
				printf("Error reading file: %d\n", errno);
				exit(EXIT_FAILURE);
			}
		}
		pager->pages[npage] = page;
		if (npage >= pager->npages)
			pager->npages = npage + 1;
	}
	return pager->pages[npage];
}
#pragma warning(pop)

void PagerFlush(Pager* pager, uint npage)
{
	if (pager->pages[npage] == NULL) {
		printf("Tried to flush null page\n");
		exit(EXIT_FAILURE);
	}
	fseek(pager->descriptor, npage * PAGE_SIZE, SEEK_SET);
	uint offset = ftell(pager->descriptor);
	if (offset == -1) {
		printf("Error seeking: %d\n", errno);
		exit(EXIT_FAILURE);
	}
	size_t bytes = fwrite(pager->pages[npage], PAGE_SIZE, 1, pager->descriptor);
	if (bytes == -1) {
		printf("Error writing: %d\n", errno);
		exit(EXIT_FAILURE);
	}
}

uint GetUnusedPage(Pager* pager)
{
	return pager->npages;
}