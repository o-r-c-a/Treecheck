#pragma once
#include <iostream>
#include "tnode.h"
#include <vector>
#include <iomanip>

class BinaryTree
{
private:
	tnode* root = nullptr;
	bool isSingleValue();
	bool treeInitialized = false;

	tnode* addNodeRecursive(tnode* tmp, int key);
	bool createTree(std::string path);
	void deleteNodesRecursive(tnode* tmp);

	bool checkSubtreeRecursive(tnode* treeRoot, tnode* subTreeRoot);
	tnode* findNodeRecursive(tnode* searchRoot, int target, std::vector<int>* path);
	tnode* findNodeRecursive(tnode* searchRoot, int target);

	int minRecursive(tnode* tmp);
	int maxRecursive(tnode* tmp);
	double sumRecursive(tnode* tmp, double& nodesTotal);
	int printBalanceRecursive(tnode* tmp, bool& isAVL);
	void print(tnode* tmp);

public:
	BinaryTree(std::string path);
	~BinaryTree();

	void printAVL();
	bool printStatistics();
	bool isSubtree(BinaryTree& subTree);
	bool isTreeInitialized() const;
};

