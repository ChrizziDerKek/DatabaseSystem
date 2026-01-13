#pragma once

typedef unsigned char byte;
typedef unsigned char bool;
typedef unsigned uint;

#define true 1
#define false 0

#define SIZEOF_ATTRIBUTE(structure, attribute) sizeof(((structure*)0)->attribute)

#define USERNAME_BUFFER_SIZE 32
#define EMAIL_BUFFER_SIZE 255
#define PAGE_SIZE 0x1000
#define TABLE_MAX_PAGES 100

typedef enum {
	MetaCommandSuccess,
	MetaCommandUnrecognized,
} MetaCommandResult;

typedef enum {
	PrepareSuccess,
	PrepareUnrecognized,
	PrepareSyntaxError,
	PrepareStringTooLong,
	PrepareNegativeId,
} PrepareResult;

typedef enum {
	ExecuteSuccess,
	ExecuteDuplicateKey,
	ExecuteTableFull,
	ExecuteUnknown,
} ExecuteResult;

typedef enum {
	StatementInsert,
	StatementSelect,
} StatementType;

typedef enum {
	NodeInternal,
	NodeLeaf,
} NodeType;

uint* LeafNodeNumCells(void* node);
uint* LeafNodeNextLeaf(void* node);
uint* LeafNodeKey(void* node, uint ncell);
void* LeafNodeValue(void* node, uint ncell);
uint* InternalNodeChild(void* node, uint nchild);
NodeType GetNodeType(void* node);
void SetNodeRoot(void* node, bool root);
void InitLeafNode(void* node);
uint InternalNodeFindChild(void* node, uint key);