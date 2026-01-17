# 高级编程 - 作业3
<p align="center"> <b>作业3 - 2022年春季学期 <br> 截止日期：法尔瓦丁月14日星期日 - 晚上11:59</b> </p>

## 概述

本次作业将实现一个*二叉搜索树（BST）*。*二叉树*是一种每个节点最多有两个子节点的树结构。*二叉搜索树*是一种二叉树，其中每个节点的右子节点值大于左子节点值。

你需要实现两个类：`Node`（节点类）用于表示树中的每个节点，`BST`（二叉搜索树类）用于连接节点以构建二叉搜索树。由于`Node`类是`BST`类的直接属性，应在`BST`类内部定义。

**注意：** 你只允许修改`bst.cpp/h`以及`main.cpp`中的debug部分。

# Node类
请使用以下代码片段实现该类。**注意：** 你可能需要为这些函数添加一些关键字，除此之外不允许更改函数或添加新的成员函数，**除非下文另有说明**。

```cpp
class Node
{
public:
	Node(int value, Node* left, Node* right);
	Node();
	Node(const Node& node);

	int value;
	Node* left;
	Node* right;
};
```

---

每个节点有一个整数值，并通过left和right指针指向其子节点。如果某个子节点不存在，则赋值为`nullptr`。

- **std::cout输出**
实现`<<`操作符，使你可以用`std::cout`一行优雅地打印一个节点，输出应包含节点地址、节点值、左子节点地址和右子节点地址。

- **与int的比较运算**
	实现合适的函数，使节点与int之间可以进行所有比较运算，例如：

	```cpp
	node > 4	node >= 5	node < 6	node <= 5	node == 3
	5 < node	6 <= node	2 > node	2 >= node	3 == node
	```

# BST类
请使用以下代码片段实现该类。**注意：** 你可能需要为这些函数添加一些关键字，除此之外不允许更改函数或添加新的成员函数，**除非下文另有说明**。

```cpp
class BST
{
public:
    Node*& get_root();
    void bfs(std::function<void(Node*& node)> func);
    size_t length();
    bool add_node(int value);
    Node** find_node(int value);
    Node** find_parrent(int value);
    Node** find_successor(int value);
    bool delete_node(int value);

private:
    Node* root;
};
```

---
该类负责通过正确连接节点来构建BST树。`root`是该类唯一的成员变量，指向二叉搜索树的根节点。

- **get_root**
返回私有成员变量`root`。

- **bfs**
*广度优先搜索（BFS）*是一种遍历树的算法，实现该算法！</br>该函数参数为`std::function`类型，可以包装C++中的任何可调用对象（如普通函数或lambda表达式）。你将在本作业中使用lambda表达式，可以自行查阅相关知识。</br>用户应能通过该参数对树中每个节点应用任意函数，即对BFS遍历到的每个节点调用`func`。

- **length**
返回BST中节点的数量。

- **add_node**
在合适的位置向BST添加新节点。**注意：** 不允许添加已存在的值。

- **find_node**
查找树中指定值的节点，并返回指向该节点指针的指针。</br>**注意：** 不要用BFS算法查找节点，应利用二叉搜索树的特性。

- **find_parrent**
查找指定值节点的父节点，并返回指向该父节点指针的指针。</br>**注意：** 不要用BFS算法查找节点。

- **find_successor**
查找指定值节点的后继节点。

- **delete_node**
删除指定值的节点。如果没有该值的节点则返回false。

- **std::cout输出**
实现`<<`操作符，使你可以优雅地打印整个BST。输出应打印BST的每个节点。如果能完全实现如下格式（星号也是输出内容），可获得额外加分：

	```cpp
	********************************************************************************
	0x188dee70       => value:25        left:0x188dedd0      right:0x188dedf0      
	0x188dedd0       => value:10        left:0x188dee30      right:0x188ded90      
	0x188dedf0       => value:50        left:0               right:0x188dee50      
	0x188dee30       => value:7         left:0               right:0                
	0x188ded90       => value:15        left:0               right:0                
	0x188dee50       => value:53        left:0               right:0                
	binary search tree size: 6
	******************************************************************************** 
	```

- **operator++**
实现两种`++`操作符，使其能为树中每个节点的值加1。<br/>注意区分`bst++`和`++bst`的区别。

- **析构函数**
在类中处理动态对象时，必须实现析构函数。幸运的是，析构函数已为你实现，请直接使用如下代码：

	```cpp
	BST::~BST()
	{
		std::vector<Node*> nodes;
		bfs([&nodes](BST::Node*& node){nodes.push_back(node);});
		for(auto& node: nodes)
			delete node;
	}
	```

- **构造函数**
为该类实现3种构造函数：**I)** 默认构造函数；**II)** 拷贝构造函数；**III)** 移动构造函数。

- **operator=**
实现两种`operator=`（拷贝和移动版本）。

# 挑战
- 如果你看到这里，恭喜你只剩最后一个简单部分了。请实现支持在构造函数中批量添加任意数量节点的功能，使如下代码可正常工作：

	```cpp
	BST bst1{5, 1, 10, 2, 8, 50, 4, 60};
    BST bst2{3, 2, 100, 20, 8, 50, 4, 60, 44, 23};
	```
</br>

# 最后
如前所述，除非特别说明，不要修改已存在的其他文件。如需测试代码，可在`main.cpp`的debug部分进行。

```cpp
if (true) // 改为false以运行单元测试  
{ 
	// debug部分 
}  
else  
{  
	::testing::InitGoogleTest(&argc, argv);  
	std::cout << "RUNNING TESTS ..." << std::endl;  
	int ret{RUN_ALL_TESTS()};  
	if (!ret)  
		std::cout << "<<<SUCCESS>>>" << std::endl;  
	else  
	  std::cout << "FAILED" << std::endl;  
}  
return 0;
```
<br/>
<p align="center"> <b>祝你好运！</b> </p>
