// Treecheck.cpp : This file contains the 'main' function. Program execution begins and ends there.

#include <iostream>
#include <filesystem>
#include "binaryTree.h"

int main(int argc, char* argv[])
{
    //Usage of arguments passed on the command line

    if (argc < 2 || argc>3)
    {
        std::cerr << "Usage: " << argv[0] << " <filename searchtree> [<filename search-for>]" << std::endl;
        return 1;
    }

    BinaryTree binTree(argv[1]);
    if (binTree.isTreeInitialized()) {
        
        if (argc == 2)
        {
            binTree.printAVL();
            binTree.printStatistics();
        }
        else if (argc == 3)
        {
            BinaryTree subTree(argv[2]);
            if (subTree.isTreeInitialized())
            {
                binTree.isSubtree(subTree);
            }
        }
    }

    //Use predefined path

    //BinaryTree bt("test.txt");
    //BinaryTree subTree("test1.txt");
    //bt.isSubtree(subTree);
}