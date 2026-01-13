#pragma once

typedef struct {
	char* buffer;
	size_t maxlength;
	ssize_t length;
} InputBuffer;

InputBuffer* NewInputBuffer()
{
	InputBuffer* buffer = (InputBuffer*)malloc(sizeof(InputBuffer));
	if (!buffer)
		return buffer;
	buffer->buffer = NULL;
	buffer->maxlength = 0;
	buffer->length = 0;
	return buffer;
}

void PrintPrompt()
{
	printf("db > ");
}

void ReadInput(InputBuffer* buffer)
{
	ssize_t bytes = getline(&(buffer->buffer), &(buffer->maxlength), stdin);
	if (bytes <= 0) {
		printf("Error reading input\n");
		exit(EXIT_FAILURE);
	}
	buffer->length = bytes - 1;
	buffer->buffer[bytes - 1] = 0;
}

void FreeInput(InputBuffer* buffer)
{
	free(buffer->buffer);
	free(buffer);
}