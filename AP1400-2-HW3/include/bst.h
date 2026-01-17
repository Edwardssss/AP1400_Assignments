#ifndef BST_H
#define BST_H

#include <functional>
#include <iostream>

class BST
{
    public:
        class Node
        {
            public:
                Node(int value, Node* left, Node* right);
                Node();
                Node(const Node& node);
                ~Node() noexcept;

                int value;
                Node* left;
                Node* right;

                bool operator>(const int& num) const;
                bool operator>=(const int& num) const;
                bool operator<(const int& num) const;
                bool operator<=(const int& num) const;
                bool operator==(const int& num) const;

                friend bool operator>(int const& num,const BST::Node& node);
                friend bool operator>=(int const& num,const BST::Node& node);
                friend bool operator<(int const& num,const BST::Node& node);
                friend bool operator<=(int const& num,const BST::Node& node);
                friend bool operator==(int const& num,const BST::Node& node);

                friend std::ostream& operator<<(std::ostream& os, const BST::Node& node);
        };

        ~BST() noexcept;
        BST();
        BST(int value, Node* left, Node* right);
        BST(const Node& node);
        BST(const BST& raw_bst);
        BST(std::initializer_list<int> list);
        BST(BST&& other) noexcept;

        BST& operator=(const BST& bst);
        BST& operator++();
        BST operator++(int);
        BST& operator=(BST&& other) noexcept;

        Node*& get_root();
        void bfs(std::function<void(Node*& node)> func) const;
        size_t length() const;
        bool add_node(int value);
        Node** find_node(int value);
        Node** find_parrent(int value);
        Node** find_successor(int value);
        bool delete_node(int value);

        friend std::ostream& operator<<(std::ostream& os,const BST& bst);
    private:
        Node* root;
};

#endif //BST_H
