#pragma once
#include <iostream>
#include <fstream>
#include <string>

namespace bst
{
    class BSTree
    {
    private:
        struct Node
        {
            int data;
            Node* left;
            Node* right;

            Node(int v);
        };

        Node* root;
        Node* insert_node(Node* node, int val);
        Node* remove_node(Node* node, int val);
        Node* min_node(Node* node);
        Node* copy_tree(Node* node);
        void clear_tree(Node* node);
        bool search_node(Node* node, int val) const;
        void pre_node(Node* node, std::ostream& os) const;
        void in_node(Node* node, std::ostream& os) const;
        void post_node(Node* node, std::ostream& os) const;
        void save_node(Node* node, std::ostream& os);
        Node* load_node(std::istream& is);

    public:
        BSTree();
        BSTree(const BSTree& other);
        BSTree(BSTree&& other) noexcept;
        ~BSTree();
        BSTree& operator=(const BSTree& other);
        BSTree& operator=(BSTree&& other) noexcept;
        void insert(int val);
        void remove(int val);
        void clear();
        bool search(int val) const;
        void preorder(std::ostream& os = std::cout) const;
        void inorder(std::ostream& os = std::cout) const;
        void postorder(std::ostream& os = std::cout) const;
        void save_to_file(const std::string& file);
        void load_from_file(const std::string& file);
        friend std::ostream& operator<<(std::ostream& os, const BSTree& tree);
    };
}