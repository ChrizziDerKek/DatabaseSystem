#pragma once

#pragma pack(push, 1)
typedef struct {
	uint key;
	Row value;
} Cell;

typedef struct {
	byte type;
	bool root;
	uint parent;
	uint ncells;
	uint next;
	Cell cells[1];
} LeafNode;

typedef struct {
	byte type;
	bool root;
	uint parent;
	uint nkeys;
	uint rightchild;
	struct {
		uint child;
		uint key;
	} cells[1];
} InternalNode;
#pragma pack(pop)

#define LEAF_NODE_HEADER_SIZE (sizeof(LeafNode) - sizeof(Cell))
#define INTERNAL_NODE_HEADER_SIZE (sizeof(InternalNode) - (sizeof(uint) * 2))
#define COMMON_NODE_HEADER_SIZE (LEAF_NODE_HEADER_SIZE - (sizeof(uint) * 2))
#define LEAF_NODE_CELL_SIZE sizeof(Cell)
#define LEAF_NODE_SPACE_FOR_CELLS (PAGE_SIZE - LEAF_NODE_HEADER_SIZE)
#define LEAF_NODE_MAX_CELLS (LEAF_NODE_SPACE_FOR_CELLS / LEAF_NODE_CELL_SIZE)
#define LEAF_NODE_RIGHT_SPLIT_COUNT ((LEAF_NODE_MAX_CELLS + 1) / 2)
#define LEAF_NODE_LEFT_SPLIT_COUNT ((LEAF_NODE_MAX_CELLS + 1) - LEAF_NODE_RIGHT_SPLIT_COUNT)
#define INTERNAL_NODE_CELL_SIZE (sizeof(uint) * 2)
#define INTERNAL_NODE_MAX_CELLS 3
#define INVALID_PAGE_NUM 0xFFFFFFFFU

Cell* LeafNodeCell(void* node, uint ncell)
{
	return &(((LeafNode*)node)->cells[ncell]);
}

uint* LeafNodeNumCells(void* node)
{
	return &(((LeafNode*)node)->ncells);
}

uint* LeafNodeNextLeaf(void* node)
{
	return &(((LeafNode*)node)->next);
}

uint* LeafNodeKey(void* node, uint ncell)
{
	return &(LeafNodeCell(node, ncell)->key);
}

void* LeafNodeValue(void* node, uint ncell)
{
	return &(LeafNodeCell(node, ncell)->value);
}

uint* InternalNodeNumKeys(void* node)
{
	return &(((InternalNode*)node)->nkeys);
}

uint* InternalNodeCell(void* node, uint ncell)
{
	return &(((InternalNode*)node)->cells[ncell].child);
}

uint* InternalNodeRightChild(void* node)
{
	return &(((InternalNode*)node)->rightchild);
}

uint* InternalNodeChild(void* node, uint nchild)
{
	uint nkeys = *InternalNodeNumKeys(node);
	if (nchild > nkeys) {
		printf("Tried to access nchild %d > nkeys %d\n", nchild, nkeys);
		exit(EXIT_FAILURE);
	}
	if (nchild == nkeys) {
		uint* right = InternalNodeRightChild(node);
		if (*right == INVALID_PAGE_NUM) {
			printf("Tried to access rightchild, but page is invalid\n");
			exit(EXIT_FAILURE);
		}
		return right;
	}
	uint* child = InternalNodeCell(node, nchild);
	if (*child == INVALID_PAGE_NUM) {
		printf("Tried to access child %d, but page is invalid\n", nchild);
		exit(EXIT_FAILURE);
	}
	return child;
}

uint* InternalNodeKey(void* node, uint nkey)
{
	return &(((InternalNode*)node)->cells[nkey].key);
}

NodeType GetNodeType(void* node)
{
	return (NodeType)(((LeafNode*)node)->type);
}

void SetNodeType(void* node, NodeType type)
{
	((LeafNode*)node)->type = (byte)type;
}

bool IsNodeRoot(void* node)
{
	return (bool)(((LeafNode*)node)->root);
}

void SetNodeRoot(void* node, bool root)
{
	((LeafNode*)node)->root = (bool)root;
}

uint* NodeParent(void* node)
{
	return &(((LeafNode*)node)->parent);
}

uint GetNodeMaxKey(Pager* pager, void* node)
{
	if (GetNodeType(node) == NodeLeaf)
		return *LeafNodeKey(node, *LeafNodeNumCells(node) - 1);
	void* child = GetPage(pager, *InternalNodeRightChild(node));
	return GetNodeMaxKey(pager, child);
}

void InitLeafNode(void* node)
{
	SetNodeType(node, NodeLeaf);
	SetNodeRoot(node, false);
	*LeafNodeNumCells(node) = 0;
	*LeafNodeNextLeaf(node) = 0;
}

void InitInternalNode(void* node)
{
	SetNodeType(node, NodeInternal);
	SetNodeRoot(node, false);
	*InternalNodeNumKeys(node) = 0;
	*InternalNodeRightChild(node) = INVALID_PAGE_NUM;
}

uint InternalNodeFindChild(void* node, uint key)
{
	uint nkeys = *InternalNodeNumKeys(node);
	uint min = 0;
	uint max = nkeys;
	while (min != max) {
		uint index = (min + max) / 2;
		uint currentKey = *InternalNodeKey(node, index);
		if (currentKey >= key)
			max = index;
		else
			min = index + 1;
	}
	return min;
}

void UpdateInternalNodeKey(void* node, uint oldkey, uint newkey)
{
	uint child = InternalNodeFindChild(node, oldkey);
	*InternalNodeKey(node, child) = newkey;
}

void CreateRoot(Table* table, uint rightchild)
{
	void* root = GetPage(table->pager, table->root);
	void* right = GetPage(table->pager, rightchild);
	uint unused = GetUnusedPage(table->pager);
	void* left = GetPage(table->pager, unused);
	if (GetNodeType(root) == NodeInternal) {
		InitInternalNode(right);
		InitInternalNode(left);
	}
	memcpy(left, root, PAGE_SIZE);
	SetNodeRoot(left, false);
	if (GetNodeType(left) == NodeInternal) {
		void* child;
		for (int i = 0; i < (int)(*InternalNodeNumKeys(left)); i++) {
			child = GetPage(table->pager, *InternalNodeChild(left, i));
			*NodeParent(child) = unused;
		}
		child = GetPage(table->pager, *InternalNodeRightChild(left));
		*NodeParent(child) = unused;
	}
	InitInternalNode(root);
	SetNodeRoot(root, true);
	*InternalNodeNumKeys(root) = 1;
	*InternalNodeChild(root, 0) = unused;
	uint max = GetNodeMaxKey(table->pager, left);
	*InternalNodeKey(root, 0) = max;
	*InternalNodeRightChild(root) = rightchild;
	*NodeParent(left) = table->root;
	*NodeParent(right) = table->root;
}

void InternalNodeInsert(Table* table, uint nparent, uint nchild);

void InternalNodeSplitAndInsert(Table* table, uint nparent, uint nchild)
{
	uint oldPage = nparent;
	void* oldNode = GetPage(table->pager, oldPage);
	uint oldMax = GetNodeMaxKey(table->pager, oldNode);
	void* child = GetPage(table->pager, nchild);
	uint childMax = GetNodeMaxKey(table->pager, child);
	uint newPage = GetUnusedPage(table->pager);
	bool splittingRoot = IsNodeRoot(oldNode);
	void* parent = NULL;
	void* newNode = NULL;
	if (splittingRoot) {
		CreateRoot(table, newPage);
		parent = GetPage(table->pager, table->root);
		oldPage = *InternalNodeChild(parent, 0);
		oldNode = GetPage(table->pager, oldPage);
	}
	else {
		parent = GetPage(table->pager, *NodeParent(oldNode));
		newNode = GetPage(table->pager, newPage);
		InitInternalNode(newNode);
	}
	uint* oldNum = InternalNodeNumKeys(oldNode);
	uint currentPage = *InternalNodeRightChild(oldNode);
	void* current = GetPage(table->pager, currentPage);
	InternalNodeInsert(table, newPage, currentPage);
	*NodeParent(current) = newPage;
	*InternalNodeRightChild(oldNode) = INVALID_PAGE_NUM;
	for (int i = INTERNAL_NODE_MAX_CELLS - 1; i > INTERNAL_NODE_MAX_CELLS / 2; i--) {
		currentPage = *InternalNodeChild(oldNode, i);
		current = GetPage(table->pager, currentPage);
		InternalNodeInsert(table, newPage, currentPage);
		*NodeParent(current) = newPage;
		(*oldNum)--;
	}
	*InternalNodeRightChild(oldNode) = *InternalNodeChild(oldNode, *oldNum - 1);
	(*oldNum)--;
	uint maxAfter = GetNodeMaxKey(table->pager, oldNode);
	uint destinationPage = newPage;
	if (childMax < maxAfter)
		destinationPage = oldPage;
	InternalNodeInsert(table, destinationPage, nchild);
	*NodeParent(child) = destinationPage;
	UpdateInternalNodeKey(parent, oldMax, GetNodeMaxKey(table->pager, oldNode));
	if (!splittingRoot) {
		InternalNodeInsert(table, *NodeParent(oldNode), newPage);
		*NodeParent(newNode) = *NodeParent(oldNode);
	}
}

void InternalNodeInsert(Table* table, uint nparent, uint nchild)
{
	void* parent = GetPage(table->pager, nparent);
	void* child = GetPage(table->pager, nchild);
	uint childMax = GetNodeMaxKey(table->pager, child);
	uint index = InternalNodeFindChild(parent, childMax);
	uint originalNum = *InternalNodeNumKeys(parent);
	if (originalNum >= INTERNAL_NODE_MAX_CELLS) {
		InternalNodeSplitAndInsert(table, nparent, nchild);
		return;
	}
	uint nright = *InternalNodeRightChild(parent);
	if (nright == INVALID_PAGE_NUM) {
		*InternalNodeRightChild(parent) = nchild;
		return;
	}
	void* right = GetPage(table->pager, nright);
	*InternalNodeNumKeys(parent) = originalNum + 1;
	if (childMax > GetNodeMaxKey(table->pager, right)) {
		*InternalNodeChild(parent, originalNum) = nright;
		*InternalNodeKey(parent, originalNum) = GetNodeMaxKey(table->pager, right);
		*InternalNodeRightChild(parent) = nchild;
	}
	else {
		for (uint i = originalNum; i > index; i--) {
			void* destination = InternalNodeCell(parent, i);
			void* source = InternalNodeCell(parent, i - 1);
			memcpy(destination, source, INTERNAL_NODE_CELL_SIZE);
		}
		*InternalNodeChild(parent, index) = nchild;
		*InternalNodeKey(parent, index) = childMax;
	}
}

void LeafNodeSplitAndInsert(Cursor* cursor, uint key, Row* value)
{
	void* oldNode = GetPage(cursor->table->pager, cursor->npage);
	uint oldMax = GetNodeMaxKey(cursor->table->pager, oldNode);
	uint newNum = GetUnusedPage(cursor->table->pager);
	void* newNode = GetPage(cursor->table->pager, newNum);
	InitLeafNode(newNode);
	*NodeParent(newNode) = *NodeParent(oldNode);
	*LeafNodeNextLeaf(newNode) = *LeafNodeNextLeaf(oldNode);
	*LeafNodeNextLeaf(oldNode) = newNum;
	for (int i = LEAF_NODE_MAX_CELLS; i >= 0; i--) {
		void* destinationNode = oldNode;
		if (i >= LEAF_NODE_LEFT_SPLIT_COUNT)
			destinationNode = newNode;
		uint nodeIndex = i % LEAF_NODE_LEFT_SPLIT_COUNT;
		void* destination = LeafNodeCell(destinationNode, nodeIndex);
		if (i == cursor->ncell) {
			SerializeRow(value, LeafNodeValue(destinationNode, nodeIndex));
			*LeafNodeKey(destinationNode, nodeIndex) = key;
		}
		else if (i > (int)cursor->ncell)
			memcpy(destination, LeafNodeCell(oldNode, i - 1), LEAF_NODE_CELL_SIZE);
		else
			memcpy(destination, LeafNodeCell(oldNode, i), LEAF_NODE_CELL_SIZE);
	}
	*LeafNodeNumCells(oldNode) = LEAF_NODE_LEFT_SPLIT_COUNT;
	*LeafNodeNumCells(newNode) = LEAF_NODE_RIGHT_SPLIT_COUNT;
	if (IsNodeRoot(oldNode))
		CreateRoot(cursor->table, newNum);
	else {
		uint parentPage = *NodeParent(oldNode);
		uint newMax = GetNodeMaxKey(cursor->table->pager, oldNode);
		void* parent = GetPage(cursor->table->pager, parentPage);
		UpdateInternalNodeKey(parent, oldMax, newMax);
		InternalNodeInsert(cursor->table, parentPage, newNum);
	}
}

void LeafNodeInsert(Cursor* cursor, uint key, Row* value)
{
	void* node = GetPage(cursor->table->pager, cursor->npage);
	uint ncells = *LeafNodeNumCells(node);
	if (ncells >= LEAF_NODE_MAX_CELLS) {
		LeafNodeSplitAndInsert(cursor, key, value);
		return;
	}
	if (cursor->ncell < ncells)
		for (uint i = ncells; i > cursor->ncell; i--)
			memcpy(LeafNodeCell(node, i), LeafNodeCell(node, i - 1), sizeof(Cell));
	(*LeafNodeNumCells(node))++;
	*LeafNodeKey(node, cursor->ncell) = key;
	SerializeRow(value, LeafNodeValue(node, cursor->ncell));
}

void Indent(uint level)
{
	for (uint i = 0; i < level; i++)
		printf("  ");
}

void PrintTree(Pager* pager, uint npage, uint indent)
{
	void* node = GetPage(pager, npage);
	uint nkeys, child;
	switch (GetNodeType(node)) {
	case NodeLeaf:
		nkeys = *LeafNodeNumCells(node);
		Indent(indent);
		printf("- leaf (size %d)\n", nkeys);
		for (uint i = 0; i < nkeys; i++) {
			Indent(indent + 1);
			printf("- %d\n", *LeafNodeKey(node, i));
		}
		break;
	case NodeInternal:
		nkeys = *InternalNodeNumKeys(node);
		Indent(indent);
		printf("- internal (size %d)\n", nkeys);
		if (nkeys > 0) {
			for (uint i = 0; i < nkeys; i++) {
				child = *InternalNodeChild(node, i);
				PrintTree(pager, child, indent + 1);
				Indent(indent + 1);
				printf("- key %d\n", *InternalNodeKey(node, i));
			}
			child = *InternalNodeRightChild(node);
			PrintTree(pager, child, indent + 1);
		}
		break;
	}
}