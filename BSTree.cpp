#include "BSTree.h"

namespace bst
{
    BSTree::Node::Node(int v)
        : data(v), left(nullptr), right(nullptr) {}

    BSTree::BSTree()
        : root(nullptr) {}

    BSTree::~BSTree()
    {
        clear_tree(root);
    }

    void BSTree::clear_tree(Node* node)
    {
        if (!node) return;
        clear_tree(node->left);
        clear_tree(node->right);
        delete node;
    }

    void BSTree::clear()
    {
        clear_tree(root);
        root = nullptr;
    }

    BSTree::Node* BSTree::insert_node(Node* node, int val)
    {
        if (!node) return new Node(val);
        if (val < node->data)
            node->left = insert_node(node->left, val);
        else if (val > node->data)
            node->right = insert_node(node->right, val);
        return node;
    }

    void BSTree::insert(int val)
    {
        root = insert_node(root, val);
    }
    BSTree::Node* BSTree::min_node(Node* node)
    {
        while (node && node->left)
            node = node->left;
        return node;
    }
    BSTree::Node* BSTree::remove_node(Node* node, int val)
    {
        if (!node) return nullptr;
        if (val < node->data)
            node->left = remove_node(node->left, val);
        else if (val > node->data)
            node->right = remove_node(node->right, val);
        else
        {
            if (!node->left)
            {
                Node* r = node->right;
                delete node;
                return r;
            }
            else if (!node->right)
            {
                Node* l = node->left;
                delete node;
                return l;
            }
            Node* m = min_node(node->right);
            node->data = m->data;
            node->right = remove_node(node->right, m->data);
        }
        return node;
    }

    void BSTree::remove(int val)
    {
        root = remove_node(root, val);
    }

    bool BSTree::search_node(Node* node, int val) const
    {
        if (!node) return false;
        if (node->data == val) return true;
        return val < node->data
            ? search_node(node->left, val)
            : search_node(node->right, val);
    }
    bool BSTree::search(int val) const
    {
        return search_node(root, val);
    }

    BSTree::Node* BSTree::copy_tree(Node* node)
    {
        if (!node) return nullptr;
        Node* n = new Node(node->data);
        n->left = copy_tree(node->left);
        n->right = copy_tree(node->right);
        return n;
    }

    BSTree::BSTree(const BSTree& other)
    {
        root = copy_tree(other.root);
    }

    BSTree::BSTree(BSTree&& other) noexcept
    {
        root = other.root;
        other.root = nullptr;
    }

    BSTree& BSTree::operator=(const BSTree& other)
    {
        if (this != &other)
        {
            clear();
            root = copy_tree(other.root);
        }
        return *this;
    }

    BSTree& BSTree::operator=(BSTree&& other) noexcept
    {
        if (this != &other)
        {
            clear();
            root = other.root;
            other.root = nullptr;
        }
        return *this;
    }

    void BSTree::pre_node(Node* node, std::ostream& os) const
    {
        if (!node) return;
        os << node->data << " ";
        pre_node(node->left, os);
        pre_node(node->right, os);
    }

    void BSTree::in_node(Node* node, std::ostream& os) const
    {
        if (!node) return;
        in_node(node->left, os);
        os << node->data << " ";
        in_node(node->right, os);
    }

    void BSTree::post_node(Node* node, std::ostream& os) const
    {
        if (!node) return;
        post_node(node->left, os);
        post_node(node->right, os);
        os << node->data << " ";
    }

    void BSTree::preorder(std::ostream& os) const { pre_node(root, os); }
    void BSTree::inorder(std::ostream& os) const { in_node(root, os); }
    void BSTree::postorder(std::ostream& os) const { post_node(root, os); }
    void BSTree::save_node(Node* node, std::ostream& os)
    {
        if (!node)
        {
            os << "# ";
            return;
        }
        os << node->data << " ";
        save_node(node->left, os);
        save_node(node->right, os);
    }

    void BSTree::save_to_file(const std::string& file)
    {
        std::ofstream f(file);
        if (!f.is_open()) return;
        save_node(root, f);
    }

    BSTree::Node* BSTree::load_node(std::istream& is)
    {
        std::string v;
        if (!(is >> v)) return nullptr;
        if (v == "#") return nullptr;
        Node* node = new Node(std::stoi(v));
        node->left = load_node(is);
        node->right = load_node(is);
        return node;
    }

    void BSTree::load_from_file(const std::string& file)
    {
        clear();
        std::ifstream f(file);
        if (!f.is_open()) return;
        root = load_node(f);
    }

    std::ostream& operator<<(std::ostream& os, const BSTree& tree)
    {
        tree.in_node(tree.root, os);
        return os;
    }
}