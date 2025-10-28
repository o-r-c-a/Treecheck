# On Windows (with Visual Studio):
``cl /EHsc Treecheck.cpp binaryTree.cpp``

# On Windows (with MinGW/g++):
``g++ -o Treecheck.exe Treecheck.cpp binaryTree.cpp``

# On Linux/Mac:
``g++ -o Treecheck Treecheck.cpp binaryTree.cpp``

--
# Run the Program

## To check AVL balance and print statistics:
``./Treecheck <yourFile.txt>``

## To check if yourFile2.txt is a subtree of yourFile.txt:
``./Treecheck <yourFile.txt> <yourFile2.txt>``