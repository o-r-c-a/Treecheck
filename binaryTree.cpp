#include "binaryTree.h"
#include <sstream>
#include <fstream>
#include <vector>

BinaryTree::BinaryTree(std::string path) {
    if (createTree(path))
    {
        treeInitialized = true;
        //print(root);
    }
    else
        std::cerr << "Couldn't create tree from path" << path << std::endl;
}

BinaryTree::~BinaryTree() {
    deleteNodesRecursive(root);
}

void BinaryTree::deleteNodesRecursive(tnode* tmp) {

    if (tmp == nullptr)
        return;

    deleteNodesRecursive(tmp->left);
    deleteNodesRecursive(tmp->right);
    delete tmp;
}

tnode* BinaryTree::addNodeRecursive(tnode* temp, int key)
{
    // insert new node
    if (temp == nullptr) {
        temp = new tnode;
        temp->key = key;
        temp->left = nullptr;
        temp->right = nullptr;
        return temp;
    }

    // If key is less than temp->key, traverse to the left subtree
    if (key < temp->key) {
        temp->left = addNodeRecursive(temp->left, key);
    }
    // If key is greater than temp->key, traverse to the right subtree
    else if (key > temp->key) {
        temp->right = addNodeRecursive(temp->right, key);
    }
    // If key is equal to temp->key, do not insert anything because the key already exists in the tree
    return temp;

}

// returns true if the tree is only one value
bool BinaryTree::isSingleValue()
{
    if (root != nullptr && root->left == nullptr && root->right == nullptr)
        return true;
    else
        return false;
}

bool BinaryTree::createTree(std::string path)
{
	std::ifstream fin(path);

	if (!fin.is_open()) {
        std::cerr << "Error: Unable to open file " << path << std::endl;
		return false;
	}

    std::string line;
    while (std::getline(fin, line))
    {
        root=addNodeRecursive(root, stoi(line));
    }

    fin.close();
    return true;
}

bool BinaryTree::isTreeInitialized() const
{
    return treeInitialized;
}

bool BinaryTree::isSubtree(BinaryTree &subTree)
{
    if (subTree.isSingleValue())
    {
        std::vector<int> path;
        tnode* targetNode=findNodeRecursive(root, subTree.root->key, &path);

        if (targetNode != nullptr)
        {
            std::cout << targetNode->key << " found ";
            for (int i = path.size() - 1;i >= 0;i--)
            {
                std::cout << path[i];
                if (i != 0)
                    std::cout << ", ";
            }
            std::cout << std::endl;
            return true;
        }
        else
        {
            std::cout << subTree.root->key << " not found!" << std::endl;
            return false;
        }
    }

    if (checkSubtreeRecursive(root, subTree.root))
    {
        std::cout << "Subtree found" << std::endl;
        return true;
    }
    else {
        std::cout << "Subtree not found!" << std::endl;
        return false;
    }
}

// checks if a tree node (treeRoot) has all successors of subTreeRoot
bool BinaryTree::checkSubtreeRecursive(tnode* treeRoot, tnode* subTreeRoot)
{
    if (subTreeRoot == nullptr)
        return true;

    tnode* newRoot=findNodeRecursive(treeRoot, subTreeRoot->key);
    if (newRoot == nullptr)
    {
        //newRoot is false, when target was not found
        return false;
    }
    else
    {
        return checkSubtreeRecursive(newRoot, subTreeRoot->left) &&
            checkSubtreeRecursive(newRoot, subTreeRoot->right);
    }
}

// check if a target value is in a tree starting from 'searchRoot'
tnode* BinaryTree::findNodeRecursive(tnode* searchRoot, int target)
{
    // If root is nullptr or targetKey not found
    if (searchRoot == nullptr) {
        return nullptr;
    }

    tnode* foundNode = nullptr;
    // Check if the current node (root) has the target key
    if (searchRoot->key == target) {
        return searchRoot;
    }
    else if (searchRoot->key > target) {
        foundNode = findNodeRecursive(searchRoot->left, target);
    }
    else {
        foundNode = findNodeRecursive(searchRoot->right, target);
    }
    return foundNode;
}

tnode* BinaryTree::findNodeRecursive(tnode* searchRoot, int target, std::vector<int>* path)
{
    // If root is nullptr or targetKey not found
    if (searchRoot == nullptr) {
        return nullptr;
    }

    tnode* foundNode = nullptr;
    // Check if the current node (root) has the target key
    if (searchRoot->key == target) {
        path->push_back(searchRoot->key);
        return searchRoot;
    }
    else if (searchRoot->key > target) {
        foundNode = findNodeRecursive(searchRoot->left, target, path);
    }
    else {
        foundNode = findNodeRecursive(searchRoot->right, target, path);
    }

    if (foundNode != nullptr)
    {
        path->push_back(searchRoot->key);
    }

    return foundNode;
}

int BinaryTree::minRecursive(tnode* tmp) {
    if (tmp->left != nullptr) {
        return minRecursive(tmp->left);
    }
    else {
        return tmp->key;
    }
}

int BinaryTree::maxRecursive(tnode* tmp) {
    if (tmp->right != nullptr) {
        return maxRecursive(tmp->right);
    }
    else {
        return tmp->key;
    }
}

 double BinaryTree::sumRecursive(tnode* tmp, double& nodesTotal) {

    double childSum = 0;
    if (tmp->left != nullptr) {
        childSum += sumRecursive(tmp->left, ++nodesTotal);  //  nodeTotal will be raised here since we just checked if there is another node
    }

    if (tmp->right != nullptr) {
        childSum += sumRecursive(tmp->right, ++nodesTotal);
    }

    // another option: 
    // instead of a reference to TOTAL in printStatistics()
    //  we could've made TOTAL a STATIC variable in THIS function
    //  and implemented the following if-statement check at this spot:
    // 
    //  if (tmp == root)
    //      return ((childSum + tmp-key) / total);
    //  
    //  thus making this "fully" recursive at the cost of more comparisons

    return childSum + tmp->key;
}

 bool BinaryTree::printStatistics() {
    
    if (root == nullptr) {
        std::cout << "Tree is empty." << std::endl;
        return false;
    }
    //  since we've just checked that tree is NOT empty -> total >= 1
    double total = 1;
    double avg = sumRecursive(root, total) / total;

    std::cout << "min: " << minRecursive(root) << ", max: " << maxRecursive(root) << ", avg: " << std::fixed << std::setprecision(1) << avg << std::endl;
    return true;
}

 void BinaryTree::printAVL()
 {
    bool isAVL = true;
    printBalanceRecursive(root, isAVL);
    //  empty tree too is AVL:
    //  print YES if printBalanceRecursive() doesn't execute past first statement

    if (isAVL) {
        std::cout << "AVL: yes" << std::endl;
    }
    else {
        std::cout << "AVL: no" << std::endl;
    }
 }

int BinaryTree::printBalanceRecursive(tnode* tmp, bool& isAVL) {
    //  no descendant -> returns height of 0
    if (tmp == nullptr)
        return 0;

    int heightRight = printBalanceRecursive(tmp->right, isAVL);
    int heightLeft = printBalanceRecursive(tmp->left, isAVL);
    int balance = heightRight - heightLeft;

    std::cout << "bal(" << tmp->key << ") = " << balance;
    
    if (balance < -1 || balance > 1) {
        std::cout << " (AVL violation!)";
        isAVL = false;
    }

    std::cout << std::endl;

    //  only the larger height of the two descendants interests us

    return heightLeft > heightRight ? ++heightLeft : ++heightRight;
}

void BinaryTree::print(tnode* tmp) {
    
    if (tmp == nullptr)
        return;

    print(tmp->left);
    std::cout << "debug: " << tmp->key << std::endl;
    print(tmp->right);
}