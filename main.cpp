#include <iostream>
#include "BSTree.h"

using namespace bst;

int main()
{
    BSTree t;

    t.insert(5);
    t.insert(2);
    t.insert(8);
    t.insert(1);
    t.insert(3);

    std::cout << "Tree (inorder): " << t << std::endl;

    std::cout << "Search 3: " << t.search(3) << std::endl;

    t.remove(2);

    std::cout << "After remove: " << t << std::endl;

    t.save_to_file("tree.txt");

    BSTree t2;
    t2.load_from_file("tree.txt");

    std::cout << "Loaded tree: " << t2 << std::endl;

    return 0;
}