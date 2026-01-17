# 高级编程 - 作业5
<p align="center"><b>作业5 - 2022春季学期 <br> 截止时间：奥尔迪贝赫什特月31日（周六）晚上11:59</b></p>

## 概述

本次作业将学习 C++ 的继承和多态。我们要用各种原料制作不同类型的意式咖啡（如卡布奇诺、摩卡、拿铁等），所有意式咖啡都包含浓缩咖啡，区别在于其它原料（牛奶、奶泡、水、巧克力等）。

你需要实现一个基类 `Ingredient`，并从它派生所有需要的原料类。
还要实现一个类 `EspressoBased`，并从它派生各种意式咖啡类。

<br>
<p align="center">
<img src="resources/coffee.jpeg" alt="minor"
title="coffee" width="300" align="middle" />
</p>
<br>
上图展示了最常见的意式咖啡配方。请仔细查看，后续需要实现其中几种咖啡。

</br>

# Ingredient 类
定义一个**抽象类** `Ingredient`，并实现如下函数：

```cpp
class Ingredient
{
public:
    double get_price_unit();
    size_t get_units();
    std::string get_name();

    double price();
    

protected:
    Ingredient(double price_unit, size_t units);

    double price_unit;
    size_t units;
    std::string name;
};
```


各成员变量说明：`price_unit` 表示每单位原料的价格，`units` 表示所需单位数，`price()` 计算原料总价，`name` 为原料名称（如 Espresso、Milk、Chocolate 等）。

由于原料名称尚未确定，请将 `get_name()` 设为纯虚函数，使该类为抽象类。

***注意：*** 所有函数都可直接在 `ingredient.h` 文件实现，无需 .cpp 文件。

***问题：*** 为什么构造函数和变量用 `protected` 而不是 `private`？请在报告中回答。

</br>

# 子原料类
基于上述类，实现实际需要的8种原料：
- **Cinnamon** - *单价：5*
- **Chocolate** - *单价：5*
- **Sugar** - *单价：1*
- **Cookie** - *单价：10*
- **Espresso** - *单价：15*
- **Milk** - *单价：10*
- **MilkFoam** - *单价：5*
- **Water** - *单价：1*

为每种原料派生一个类，并赋值使测试通过。例如：

```cpp
class Cinnamon
{
public:
    Cinnamon(size_t units) : Ingredient{5, units}
    {
        this->name = "Cinnamon";
    }

    virtual std::string get_name() {return this->name;}
};
```

***!!!!*** 觉得把同样的事做8遍很浪费时间？确实如此！查看 Challenge 部分，避免重复代码。

***注意：*** 在 `sub_ingredient.h` 文件中实现所有类。（无需分拆文件）

</br> 

# EspressoBased 类
定义一个名为 `EspressoBased` 的**抽象类**，代码如下：

```cpp
class EspressoBased
{
public:
    virtual std::string get_name() = 0;
    virtual double price() = 0;

    void brew();
    std::vector<Ingredient*>& get_ingredients();

    ~EspressoBased();

protected:
    EspressoBased();
    EspressoBased(const EspressoBased& esp);
    void operator=(const EspressoBased& esp);

    std::vector<Ingredient*> ingredients;
    std::string name;

};
```
我们将以此抽象类为基础制作咖啡。如大纲图所示，每种意式咖啡由不同原料组成，这些原料存储在 `ingredients` 变量中。
`get_ingredients()` 返回该变量。`price()` 计算咖啡最终价格，`name` 为咖啡名称。

实现该类的默认构造函数和拷贝构造函数。由于包含动态指针，需定义析构函数删除 `ingredients` 向量中的所有指针。参考代码如下：

```cpp
EspressoBased::~EspressoBased()
{
    for(const auto& i : ingredients)
        delete i;
    ingredients.clear();
}
```

**Brew() 函数**：此函数应展示制作咖啡的步骤。实现得越好，得分越高。可以用 UI 库。优秀输出示例见下方 gif。（使用 Terminal UI 库实现）

<br>
<p align="center">
<img src="resources/brew.gif" alt="minor"
title="brew" width="500" align="middle" />
</p>
<br>

允许修改 `Dockerfile`、`CmakeLists.txt` 或添加新文件以引入外部库。



***注意：*** 在 `espresso_based.h/.cpp` 文件中实现该类。

***问题：*** 如果将析构函数 `~EspressoBased()` 定义在 protected 区域会发生什么？请在报告中解释。
 

</br>


# Cappuccino 类
从上面的抽象类派生 `Cappuccino` 类，卡布奇诺需要：2单位 Espresso，2单位 Milk，1单位 MilkFoam。

```cpp
class Cappuccino
{
public:
    Cappuccino();
    Cappuccino(const Cappuccino& cap);
	~Cappuccino();
    void operator=(const Cappuccino& cap);

    virtual std::string get_name();
    virtual double price();

    void add_side_item(Ingredient* side);
    std::vector<Ingredient*>& get_side_items();

private:
    std::vector<Ingredient*> side_items;

};
```
除基础原料外，顾客可能要求添加辅料（side items，如糖、额外牛奶等）。`add_side_item()` 负责添加辅料。（计算最终价格时请包含辅料）

实现默认构造函数、拷贝构造函数和赋值运算符。同样需要实现析构函数删除动态指针：

```cpp
Cappuccino::~Cappuccino()
{
    for(const auto& i : side_items)
        delete i;
    side_items.clear();
}
```

***注意：*** 在 `cappuccino.h/.cpp` 文件中实现。


</br>

# Mocha 类
从 `EspressoBased` 派生 `Mocha` 类，类似于卡布奇诺。摩卡需要：2单位 Espresso，2单位 Milk，1单位 MilkFoam，1单位 Chocolate。

</br>


# 挑战 (Challenge)
- 在 `Sub Ingredients` 部分，你可能注意到为了实现原料类重复了很多代码。利用 `Macros`（宏）可以避免重复。你应该已经知道简单的宏定义：

	```cpp
	#define PI 3.1413
	```

	宏还有更多用法，请自行搜索。在 `sub_ingredients.h` 中定义一个名为 `DEFCLASS` 的宏，使其仅用以下代码即可定义所有类：

	```cpp
	DEFCLASS(Cinnamon, 5);
	DEFCLASS(Chocolate, 5);
	DEFCLASS(Sugar, 1);
	DEFCLASS(Cookie, 10);
	DEFCLASS(Espresso, 15);
	DEFCLASS(Milk, 10);
	DEFCLASS(MilkFoam, 5);
	DEFCLASS(Water, 1);
	```
	上述代码应使用你的宏实现所有原料类。DEFCLASS 的参数为：1. 类名，2. 单价。

	***注意：*** 尽管现代 C++ 不鼓励使用宏，但掌握宏对职业程序员很重要，请学习但非必要不使用。

</br>

# 最后
如前所述，除非另有说明，请勿修改其它文件。可使用 `main.cpp` 的 `debug` 部分测试代码。


```cpp
if (true) // 改为 false 以运行单元测试  
{ 
	// debug section 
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
<p  align="center"> <b>祝好运</b> </p>
