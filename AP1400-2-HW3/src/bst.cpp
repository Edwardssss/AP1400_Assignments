#include "bst.h"
#include <queue>
#include <map>

BST::Node::Node(int value, Node* left, Node* right){
    this->left = left;
    this->right = right;
    this->value = value;
}

BST::Node::Node(){
    this->left = nullptr;
    this->right = nullptr;
    this->value = 0;
}

BST::Node::Node(const Node& node) {
    value = node.value;
    left = node.left;
    right = node.right;
}

BST::Node::~Node() noexcept{
    left = nullptr;
    right = nullptr;
    value = 0;
}

bool BST::Node::operator>(const int& num) const {
    return value > num;
}

bool BST::Node::operator>=(const int& num) const {
    return value >= num;
}

bool BST::Node::operator<(const int& num) const {
    return value < num;
}

bool BST::Node::operator<=(const int& num) const {
    return value <= num;
}

bool BST::Node::operator==(const int& num) const {
    return value == num;
}

bool operator>(int const& num,const BST::Node& node){
    return num > node.value;
}

bool operator>=(int const& num,const BST::Node& node){
    return num >= node.value;
}

bool operator==(int const& num,const BST::Node& node){
    return num == node.value;
}

bool operator<(int const& num,const BST::Node& node){
    return num < node.value;
}

bool operator<=(int const& num,const BST::Node& node){
    return num <= node.value;
}

std::ostream& operator<<(std::ostream& os, const BST::Node& node)
{
    os << &node << " => value:" << node.value << " left:" << node.left << " right:" << node.right;
    return os;
}


BST::~BST() noexcept
{
    std::vector<Node*> nodes;
    bfs([&nodes](BST::Node*& node){nodes.push_back(node);});
    for(auto& node: nodes)
        delete node;
}

BST::BST(){
    this->root = nullptr;
}

BST::BST(int value, Node* left, Node* right){
    this->root = new BST::Node(value,left,right);
}

BST::BST(const Node& node){
    this->root = new BST::Node(node.value,node.left,node.right);
}

BST::BST(const BST& raw_bst) {
    std::function<Node*(const Node*)> clone = [&](const Node* n) -> Node* {
        if (!n) return nullptr;
        return new Node(n->value, clone(n->left), clone(n->right));
    };
    this->root = clone(raw_bst.root);
}

BST::BST(std::initializer_list<int> list):root(nullptr){
    for(int i:list){
        this->add_node(i);
    }
}

BST& BST::operator=(const BST& bst) {
    if (this == &bst) return *this;
    std::function<void(Node*)> postorder_delete = [&](Node* n) {
        if (!n) return;
        postorder_delete(n->left);
        postorder_delete(n->right);
        delete n;
    };
    postorder_delete(this->root);
    this->root = nullptr;
    std::function<Node*(const Node*)> clone = [&](const Node* n) -> Node* {
        if (!n) return nullptr;
        return new Node(n->value, clone(n->left), clone(n->right));
    };
    this->root = clone(bst.root);
    return *this;
}

BST::BST(BST&& other) noexcept {
    this->root = other.root;
    other.root = nullptr;
}

BST& BST::operator=(BST&& other) noexcept {
    if (this != &other) {
        std::function<void(Node*)> postorder_delete = [&](Node* n) {
            if (!n) return;
            postorder_delete(n->left);
            postorder_delete(n->right);
            delete n;
        };
        postorder_delete(this->root);
        this->root = other.root;
        other.root = nullptr;
    }
    return *this;
}

BST& BST::operator++(){
    if(this->root == nullptr){
        return *this;
    }
    else{
        this->bfs([&](BST::Node* node){node->value++;});
        return *this;
    }
}

BST BST::operator++(int) {
    BST tmp(*this);
    ++(*this);
    return tmp;
}

BST::Node*& BST::get_root(){
    return this->root;
}

void BST::bfs(std::function<void(BST::Node*& node)> func) const{
    if(this->root == nullptr){
        return;
    }
    std::queue<BST::Node*> node_queue;
    BST::Node* cur_node_ptr = this->root;
    node_queue.push(cur_node_ptr);
    while(!node_queue.empty()){
        cur_node_ptr = node_queue.front();
        node_queue.pop();
        if(cur_node_ptr->left != nullptr){
            node_queue.push(cur_node_ptr->left);
        }
        if(cur_node_ptr->right != nullptr){
            node_queue.push(cur_node_ptr->right);
        }
        func(cur_node_ptr);
    }
}

size_t BST::length() const{
    size_t bst_length = 0;
    this->bfs([&bst_length](BST::Node*& node){++bst_length;});
    return bst_length;
}

bool BST::add_node(int value){
    if(this->root == nullptr){
        this->root = new BST::Node(value,nullptr,nullptr);
        return true;
    }
    else{
        BST::Node* cur_node_ptr = this->root;
        if(this->root->value != value){
            while(((cur_node_ptr->left != nullptr) && (cur_node_ptr->value > value)) || \
                 ((cur_node_ptr->right != nullptr) && (cur_node_ptr->value < value))){
                if(cur_node_ptr->value > value){
                    cur_node_ptr = cur_node_ptr->left;
                }
                else if(cur_node_ptr->value < value){
                    cur_node_ptr = cur_node_ptr->right;
                }
                else{
                    return false;
                }
            }
            if(cur_node_ptr->value > value){
                cur_node_ptr->left = new BST::Node(value,nullptr,nullptr);
            }
            else if(cur_node_ptr->value < value){
                cur_node_ptr->right = new BST::Node(value,nullptr,nullptr);
            }
            else{
                return false;
            }
            return true;
        }
        else{
            return false;
        }
    }
}

BST::Node** BST::find_node(int value){
    BST::Node** cur_node_ptr = &this->root;
    while((((*cur_node_ptr)->left != nullptr) && ((*cur_node_ptr)->value > value)) || \
         (((*cur_node_ptr)->right != nullptr) && ((*cur_node_ptr)->value < value)) || \
         ((*cur_node_ptr)->value == value)){
        if((*cur_node_ptr)->value > value){
            cur_node_ptr = &(*cur_node_ptr)->left;
        }
        else if((*cur_node_ptr)->value < value){
            cur_node_ptr = &(*cur_node_ptr)->right;
        }
        else if((*cur_node_ptr)->value == value){
            return cur_node_ptr;
        }
    }
    return nullptr;
}

BST::Node** BST::find_parrent(int value){
    BST::Node** cur_node_ptr = &this->root;
    if(this->root->value == value){
        return cur_node_ptr;
    }
    BST::Node** next_node_ptr = &((root->value > value)?(root->left):(root->right));
    while((*next_node_ptr) != nullptr){
        if((*next_node_ptr)->value != value){
            cur_node_ptr = next_node_ptr;
            next_node_ptr = &(((*next_node_ptr)->value > value)?((*next_node_ptr)->left):(*next_node_ptr)->right);
        }
        else{
            break;
        }
    }
    if(next_node_ptr != nullptr){
        return cur_node_ptr;
    }
    else{
        return nullptr;
    }
}

BST::Node** BST::find_successor(int value){
    BST::Node* cur_node_ptr = this->root;
    bool exist_flag = false;
    this->bfs([&exist_flag, &cur_node_ptr, value](BST::Node*& node) {
        if (!exist_flag && node->value == value) {
            exist_flag = true;
            cur_node_ptr = node;
        }
    });
    if (!exist_flag) {
        throw std::logic_error("Raw node does not exist!");
    }
    if (cur_node_ptr->left != nullptr) {
        cur_node_ptr = cur_node_ptr->left;
        while (cur_node_ptr->right != nullptr) {
            cur_node_ptr = cur_node_ptr->right;
        }
        return this->find_node(cur_node_ptr->value);
    }
    BST::Node* ancestor = this->root;
    BST::Node* predecessor = nullptr;
    while (ancestor != nullptr && ancestor != cur_node_ptr) {
        if (cur_node_ptr->value > ancestor->value) {
            predecessor = ancestor;
            ancestor = ancestor->right;
        } else {
            ancestor = ancestor->left;
        }
    }
    if (predecessor) {
        return this->find_node(predecessor->value);
    } else {
        return nullptr;
    }
}

bool BST::delete_node(int value){
    BST::Node** node_ptr_ptr = this->find_node(value);
    if (!node_ptr_ptr || !(*node_ptr_ptr)) return false;
    BST::Node* node = *node_ptr_ptr;
    if (!node->left && !node->right) {
        if (node == this->root) {
            delete node;
            this->root = nullptr;
            return true;
        }
        BST::Node** parent_ptr_ptr = this->find_parrent(value);
        if (!parent_ptr_ptr || !(*parent_ptr_ptr)) return false;
        BST::Node* parent = *parent_ptr_ptr;
        if (parent->left == node) parent->left = nullptr;
        else if (parent->right == node) parent->right = nullptr;
        delete node;
        return true;
    }
    if (node->left && node->right) {
        BST::Node* pred_parent = node;
        BST::Node* pred = node->left;
        while (pred->right) {
            pred_parent = pred;
            pred = pred->right;
        }
        node->value = pred->value;
        if (pred_parent == node) {
            node->left = pred->left;
        } else {
            pred_parent->right = pred->left;
        }
        delete pred;
        return true;
    }
    BST::Node* child = node->left ? node->left : node->right;
    if (node == this->root) {
        this->root = child;
        delete node;
        return true;
    }
    BST::Node** parent_ptr_ptr = this->find_parrent(value);
    if (!parent_ptr_ptr || !(*parent_ptr_ptr)) return false;
    BST::Node* parent = *parent_ptr_ptr;
    if (parent->left == node) parent->left = child;
    else if (parent->right == node) parent->right = child;
    delete node;
    return true;
}

std::ostream& operator<<(std::ostream& os,const BST& bst)
{
    os << "********************************************************************************" << std::endl;
    bst.bfs([&os](BST::Node*& node){os << *node << std::endl;});
    os << "binary search tree size: " << bst.length() << std::endl;
    os << "********************************************************************************" << std::endl;
    return os;
}
