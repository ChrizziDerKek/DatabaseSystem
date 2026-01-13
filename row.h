#pragma once

#pragma pack(push, 1)
typedef struct {
	uint id;
	char username[USERNAME_BUFFER_SIZE + 1];
	char email[EMAIL_BUFFER_SIZE + 1];
} Row;
#pragma pack(pop)

#define ID_SIZE SIZEOF_ATTRIBUTE(Row, id)
#define USERNAME_SIZE SIZEOF_ATTRIBUTE(Row, username)
#define EMAIL_SIZE SIZEOF_ATTRIBUTE(Row, email)
#define ID_OFFSET offsetof(Row, id)
#define USERNAME_OFFSET offsetof(Row, username)
#define EMAIL_OFFSET offsetof(Row, email)
#define ROW_SIZE sizeof(Row)

void SerializeRow(Row* source, void* destination)
{
	memcpy(((byte*)destination) + ID_OFFSET, &(source->id), ID_SIZE);
	memcpy(((byte*)destination) + USERNAME_OFFSET, &(source->username), USERNAME_SIZE);
	memcpy(((byte*)destination) + EMAIL_OFFSET, &(source->email), EMAIL_SIZE);
}

void DeserializeRow(void* source, Row* destination)
{
	memcpy(&(destination->id), ((byte*)source) + ID_OFFSET, ID_SIZE);
	memcpy(&(destination->username), ((byte*)source) + USERNAME_OFFSET, USERNAME_SIZE);
	memcpy(&(destination->email), ((byte*)source) + EMAIL_OFFSET, EMAIL_SIZE);
}

void PrintRow(Row* row)
{
	printf("(%d, %s, %s)\n", row->id, row->username, row->email);
}