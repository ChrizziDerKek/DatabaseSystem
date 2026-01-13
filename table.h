#pragma once

typedef struct {
	Pager* pager;
	uint root;
} Table;

Table* TableOpen(const char* filename)
{
	Pager* pager = PagerOpen(filename);
	if (!pager)
		return NULL;
	Table* table = (Table*)malloc(sizeof(Table));
	if (!table)
		return table;
	table->pager = pager;
	table->root = 0;
	if (pager->npages == 0) {
		void* root = GetPage(pager, 0);
		InitLeafNode(root);
		SetNodeRoot(root, true);
	}
	return table;
}

void FreeTable(Table* table)
{
	Pager* pager = table->pager;
	fclose(pager->descriptor);
	pager->descriptor = fopen(pager->filename, "wb");
	for (uint i = 0; i < pager->npages; i++) {
		if (pager->pages[i] == NULL)
			continue;
		PagerFlush(pager, i);
		free(pager->pages[i]);
		pager->pages[i] = NULL;
	}
	fclose(pager->descriptor);
	free(pager);
	free(table);
}