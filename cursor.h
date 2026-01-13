#pragma once

typedef struct {
	Table* table;
	uint npage;
	uint ncell;
	bool eot;
} Cursor;

Cursor* LeafNodeFind(Table* table, uint npage, uint key)
{
	void* node = GetPage(table->pager, npage);
	uint ncells = *LeafNodeNumCells(node);
	Cursor* cursor = (Cursor*)malloc(sizeof(Cursor));
	if (!cursor)
		return cursor;
	cursor->table = table;
	cursor->npage = npage;
	uint min = 0;
	uint max = ncells;
	while (max != min) {
		uint index = (min + max) / 2;
		uint currentKey = *LeafNodeKey(node, index);
		if (key == currentKey) {
			cursor->ncell = index;
			return cursor;
		}
		if (key < currentKey)
			max = index;
		else
			min = index + 1;
	}
	cursor->ncell = min;
	return cursor;
}

Cursor* InternalNodeFind(Table* table, uint npage, uint key)
{
	void* node = GetPage(table->pager, npage);
	uint childIndex = InternalNodeFindChild(node, key);
	uint childNum = *InternalNodeChild(node, childIndex);
	void* child = GetPage(table->pager, childNum);
	if (GetNodeType(child) == NodeLeaf)
		return LeafNodeFind(table, childNum, key);
	return InternalNodeFind(table, childNum, key);
}

Cursor* TableFind(Table* table, uint key)
{
	uint nroot = table->root;
	void* node = GetPage(table->pager, nroot);
	if (GetNodeType(node) == NodeLeaf)
		return LeafNodeFind(table, nroot, key);
	return InternalNodeFind(table, nroot, key);
}

Cursor* TableStart(Table* table)
{
	Cursor* cursor = TableFind(table, 0);
	void* node = GetPage(table->pager, cursor->npage);
	uint ncells = *LeafNodeNumCells(node);
	cursor->eot = ncells == 0;
	return cursor;
}

void* CursorValue(Cursor* cursor)
{
	uint npage = cursor->npage;
	void* page = GetPage(cursor->table->pager, npage);
	return LeafNodeValue(page, cursor->ncell);
}

void CursorSeek(Cursor* cursor)
{
	uint npage = cursor->npage;
	void* node = GetPage(cursor->table->pager, npage);
	cursor->ncell++;
	if (cursor->ncell >= (*LeafNodeNumCells(node))) {
		uint nextpage = *LeafNodeNextLeaf(node);
		if (nextpage == 0)
			cursor->eot = true;
		else {
			cursor->npage = nextpage;
			cursor->ncell = 0;
		}
	}
}