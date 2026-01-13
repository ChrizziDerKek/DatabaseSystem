#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "getline.h"
#include "main.h"
#include "input.h"
#include "pager.h"
#include "row.h"
#include "table.h"
#include "cursor.h"
#include "tree.h"
#include "prepare.h"
#include "execute.h"

//credits https://cstack.github.io/db_tutorial/

static ExecuteResult SimulateCommand(Table* table, const char* command)
{
	InputBuffer* buffer = NewInputBuffer();
	size_t length = strlen(command);
	buffer->buffer = (char*)malloc(length + 1);
	if (!buffer->buffer)
		return ExecuteUnknown;
	buffer->maxlength = length;
	buffer->length = length;
	memcpy(buffer->buffer, command, length);
	buffer->buffer[length] = 0;
	Statement statement;
	memset(&statement, 0, sizeof(statement));
	if (PrepareStatement(buffer, &statement) != PrepareSuccess)
		return ExecuteUnknown;
	ExecuteResult result = ExecuteStatement(&statement, table);
	FreeInput(buffer);
	return result;
}

int main(int argc, char* argv[])
{
	Table* table = TableOpen("test.db");
	InputBuffer* buffer = NewInputBuffer();
	if (table->pager->length == 0) {
		SimulateCommand(table, "insert 58 user58 person58@example.com");
		SimulateCommand(table, "insert 56 user56 person56@example.com");
		SimulateCommand(table, "insert 8 user8 person8@example.com");
		SimulateCommand(table, "insert 54 user54 person54@example.com");
		SimulateCommand(table, "insert 77 user77 person77@example.com");
		SimulateCommand(table, "insert 7 user7 person7@example.com");
		SimulateCommand(table, "insert 25 user25 person25@example.com");
		SimulateCommand(table, "insert 71 user71 person71@example.com");
		SimulateCommand(table, "insert 13 user13 person13@example.com");
		SimulateCommand(table, "insert 22 user22 person22@example.com");
		SimulateCommand(table, "insert 53 user53 person53@example.com");
		SimulateCommand(table, "insert 51 user51 person51@example.com");
		SimulateCommand(table, "insert 59 user59 person59@example.com");
		SimulateCommand(table, "insert 32 user32 person32@example.com");
		SimulateCommand(table, "insert 36 user36 person36@example.com");
		SimulateCommand(table, "insert 79 user79 person79@example.com");
		SimulateCommand(table, "insert 10 user10 person10@example.com");
		SimulateCommand(table, "insert 33 user33 person33@example.com");
		SimulateCommand(table, "insert 20 user20 person20@example.com");
		SimulateCommand(table, "insert 4 user4 person4@example.com");
		SimulateCommand(table, "insert 35 user35 person35@example.com");
		SimulateCommand(table, "insert 76 user76 person76@example.com");
		SimulateCommand(table, "insert 49 user49 person49@example.com");
		SimulateCommand(table, "insert 24 user24 person24@example.com");
		SimulateCommand(table, "insert 70 user70 person70@example.com");
		SimulateCommand(table, "insert 48 user48 person48@example.com");
		SimulateCommand(table, "insert 39 user39 person39@example.com");
		SimulateCommand(table, "insert 15 user15 person15@example.com");
		SimulateCommand(table, "insert 47 user47 person47@example.com");
		SimulateCommand(table, "insert 30 user30 person30@example.com");
		SimulateCommand(table, "insert 86 user86 person86@example.com");
		SimulateCommand(table, "insert 31 user31 person31@example.com");
		SimulateCommand(table, "insert 68 user68 person68@example.com");
		SimulateCommand(table, "insert 37 user37 person37@example.com");
		SimulateCommand(table, "insert 66 user66 person66@example.com");
		SimulateCommand(table, "insert 63 user63 person63@example.com");
		SimulateCommand(table, "insert 40 user40 person40@example.com");
		SimulateCommand(table, "insert 78 user78 person78@example.com");
		SimulateCommand(table, "insert 19 user19 person19@example.com");
		SimulateCommand(table, "insert 46 user46 person46@example.com");
		SimulateCommand(table, "insert 14 user14 person14@example.com");
		SimulateCommand(table, "insert 81 user81 person81@example.com");
		SimulateCommand(table, "insert 72 user72 person72@example.com");
		SimulateCommand(table, "insert 6 user6 person6@example.com");
		SimulateCommand(table, "insert 50 user50 person50@example.com");
		SimulateCommand(table, "insert 85 user85 person85@example.com");
		SimulateCommand(table, "insert 67 user67 person67@example.com");
		SimulateCommand(table, "insert 2 user2 person2@example.com");
		SimulateCommand(table, "insert 55 user55 person55@example.com");
		SimulateCommand(table, "insert 69 user69 person69@example.com");
		SimulateCommand(table, "insert 5 user5 person5@example.com");
		SimulateCommand(table, "insert 65 user65 person65@example.com");
		SimulateCommand(table, "insert 52 user52 person52@example.com");
		SimulateCommand(table, "insert 1 user1 person1@example.com");
		SimulateCommand(table, "insert 29 user29 person29@example.com");
		SimulateCommand(table, "insert 9 user9 person9@example.com");
		SimulateCommand(table, "insert 43 user43 person43@example.com");
		SimulateCommand(table, "insert 75 user75 person75@example.com");
		SimulateCommand(table, "insert 21 user21 person21@example.com");
		SimulateCommand(table, "insert 82 user82 person82@example.com");
		SimulateCommand(table, "insert 12 user12 person12@example.com");
		SimulateCommand(table, "insert 18 user18 person18@example.com");
		SimulateCommand(table, "insert 60 user60 person60@example.com");
		SimulateCommand(table, "insert 44 user44 person44@example.com");
	}
	for (;;) {
		PrintPrompt();
		ReadInput(buffer);
		if (buffer->buffer[0] == '.') {
			switch (RunMetaCommand(buffer, table)) {
			case MetaCommandSuccess:
				continue;
			case MetaCommandUnrecognized:
				printf("Unknown command '%s'\n", buffer->buffer);
				continue;
			}
		}
		Statement statement;
		memset(&statement, 0, sizeof(statement));
		switch (PrepareStatement(buffer, &statement)) {
		case PrepareSuccess:
			break;
		case PrepareSyntaxError:
			printf("Syntax error\n");
			continue;
		case PrepareNegativeId:
			printf("Id must be positive\n");
			continue;
		case PrepareStringTooLong:
			printf("String is too long\n");
			continue;
		case PrepareUnrecognized:
			printf("Unknown keyword at start of '%s'\n", buffer->buffer);
			continue;
		}
		switch (ExecuteStatement(&statement, table)) {
		case ExecuteSuccess:
			printf("Executed\n");
			break;
		case ExecuteTableFull:
			printf("Error: table is full\n");
			break;
		case ExecuteDuplicateKey:
			printf("Error: duplicate key\n");
			break;
		}
	}
}