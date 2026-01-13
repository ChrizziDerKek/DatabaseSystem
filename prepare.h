#pragma once

typedef struct {
	StatementType type;
	Row row;
} Statement;

PrepareResult PrepareInsert(InputBuffer* buffer, Statement* statement)
{
	statement->type = StatementInsert;
	char* keyword = strtok(buffer->buffer, " ");
	char* idString = strtok(NULL, " ");
	char* username = strtok(NULL, " ");
	char* email = strtok(NULL, " ");
	if (idString == NULL || username == NULL || email == NULL)
		return PrepareSyntaxError;
	int id = atoi(idString);
	if (id < 0)
		return PrepareNegativeId;
	if (strlen(username) > USERNAME_BUFFER_SIZE)
		return PrepareStringTooLong;
	if (strlen(email) > EMAIL_BUFFER_SIZE)
		return PrepareStringTooLong;
	statement->row.id = id;
	strcpy(statement->row.username, username);
	strcpy(statement->row.email, email);
	return PrepareSuccess;
}

PrepareResult PrepareStatement(InputBuffer* buffer, Statement* statement)
{
	if (!strncmp(buffer->buffer, "insert", 6))
		return PrepareInsert(buffer, statement);
	if (!strcmp(buffer->buffer, "select")) {
		statement->type = StatementSelect;
		return PrepareSuccess;
	}
	return PrepareUnrecognized;
}