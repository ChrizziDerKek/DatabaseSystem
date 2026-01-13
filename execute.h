#pragma once

void PrintConstants()
{
	printf("ROW_SIZE: %d\n", (uint)ROW_SIZE);
	printf("COMMON_NODE_HEADER_SIZE: %d\n", (uint)COMMON_NODE_HEADER_SIZE);
	printf("LEAF_NODE_HEADER_SIZE: %d\n", (uint)LEAF_NODE_HEADER_SIZE);
	printf("LEAF_NODE_CELL_SIZE: %d\n", (uint)LEAF_NODE_CELL_SIZE);
	printf("LEAF_NODE_SPACE_FOR_CELLS: %d\n", (uint)LEAF_NODE_SPACE_FOR_CELLS);
	printf("LEAF_NODE_MAX_CELLS: %d\n", (uint)LEAF_NODE_MAX_CELLS);
}

MetaCommandResult RunMetaCommand(InputBuffer* buffer, Table* table)
{
	if (!strcmp(buffer->buffer, ".exit")) {
		FreeTable(table);
		FreeInput(buffer);
		exit(EXIT_SUCCESS);
		return MetaCommandSuccess;
	}
	if (!strcmp(buffer->buffer, ".constants")) {
		printf("Constants:\n");
		PrintConstants();
		return MetaCommandSuccess;
	}
	if (!strcmp(buffer->buffer, ".btree")) {
		printf("Tree:\n");
		PrintTree(table->pager, 0, 0);
		return MetaCommandSuccess;
	}
	return MetaCommandUnrecognized;
}

ExecuteResult ExecuteInsert(Statement* statement, Table* table)
{
	void* node = GetPage(table->pager, table->root);
	uint ncells = *LeafNodeNumCells(node);
	Row* row = &(statement->row);
	uint key = row->id;
	Cursor* cursor = TableFind(table, key);
	if (cursor->ncell < ncells) {
		uint currentKey = *LeafNodeKey(node, cursor->ncell);
		if (currentKey == key)
			return ExecuteDuplicateKey;
	}
	LeafNodeInsert(cursor, key, row);
	free(cursor);
	return ExecuteSuccess;
}

ExecuteResult ExecuteSelect(Statement* statement, Table* table)
{
	Cursor* cursor = TableStart(table);
	Row row;
	while (!cursor->eot) {
		DeserializeRow(CursorValue(cursor), &row);
		PrintRow(&row);
		CursorSeek(cursor);
	}
	free(cursor);
	return ExecuteSuccess;
}

ExecuteResult ExecuteStatement(Statement* statement, Table* table)
{
	switch (statement->type) {
	case StatementInsert:
		return ExecuteInsert(statement, table);
	case StatementSelect:
		return ExecuteSelect(statement, table);
	}
	return ExecuteSuccess;
}