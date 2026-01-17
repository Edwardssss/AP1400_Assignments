# 高级编程 - 作业6
<p align="center"><b>作业6 - 2022春季学期 <br> 截止时间：霍尔达德月12日（周四）晚上11:59</b></p>

## 概述
本次作业将用 C++ STL 库函数解决 4 个问题。请仔细阅读每题要求并编写代码。

</br>

# 问题1
本题要求用 STL 风格实现梯度下降算法。梯度下降用于寻找函数最小值，方法是不断沿函数下降方向移动，如下图：

<br>
<p align="center">
<img src="resources/gradient_descent.jpeg" alt="minor"
title="minor" width="300" align="middle" />
</p>
<br>

请实现 `gradient_descent` 函数，计算任意数学函数（如正弦、余弦等）的最小值。数学函数可以是函数指针、lambda 或仿函数（见测试1-4）。第一个参数为初始值，第二个参数为步长。

**注意：** 所有代码请写在 `q1` 命名空间和 `q1.h` 文件。

</br>

# 问题2
本题要求读取 `resources/lung_cancer.csv` 文件，并按患肺癌概率升序排序患者。
首先实现如下结构体 `Patient`：

```cpp
struct Patient
{
	std::string name;
	size_t age;
	size_t smokes;
	size_t area_q;
	size_t alkhol;
};
```

**注意：** 姓名请用 `name` 字段存储（如 "John Wick"）。

实现 `read_file` 函数，读取 csv 文件并生成患者 vector：

```cpp
std::vector<Patient> read_file(std::string filename)
```

最后实现 `sort` 函数，按患病概率排序患者。排序权重如下：

```cpp
3*age + 5*smokes + 2*area_q + 4*alkhol
```
**注意：** `sort` 函数不能用任何 `for`。

**注意：** 所有代码请写在 `q2` 命名空间和 `q2.h` 文件。

</br> 

# 问题3
本题要求将 `resources/flights.txt` 文件中的航班信息存入 `std::priority_queue`。
同样先实现如下结构体 `Flight`：

```cpp
struct Flight
{
	std::string flight_number;
	size_t duration;
	size_t connections;
	size_t connection_times;
	size_t price;
};
```

**注意：** 每个航班可能有多个中转和中转时间，`connection_times` 为总中转时间。

实现 `gather_flights` 函数，返回包含所有航班的优先队列。输入为文件名（如 flights.txt）。航班比较权重如下：

```cpp
duration + connection_times + 3*price
```

</br>

# 问题4
本题要求实现一个名为 `kalman_filter` 的算法（至少是其简化版）。
卡尔曼滤波用于通过融合多个传感器的测量值，获得状态的最佳估计。即：为了更精确地测量某个变量，可以用多个传感器测量并取均值。但由于各传感器精度不同，应按精度加权平均。

本题中，传感器为二维平面位置传感器。请实现如下结构体（可自行添加构造函数等）：

```cpp
struct Vector2D
{
    double x{};
    double y{};
};

struct Sensor
{
    Vector2D pos;
    double accuracy;
};
```

并实现如下卡尔曼滤波函数：

```cpp
Vector2D kalman_filter(std::vector<Sensor> sensors)
```

该函数根据所有传感器的加权平均，计算最终位置。

**注意：** 依然不能在 `kalman_filter` 函数中使用任何 `for`。

**注意：** 所有代码请写在 `q4` 命名空间和 `q4.h` 文件。

</br>

# 最后
如前所述，除非特别说明，不要修改已给出的其他文件。如需测试代码，可在 `main.cpp` 的 debug 区域进行。

```cpp
if (true) // 改为 false 可运行单元测试  
{ 
    // debug 区域 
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
<p align="center"><b>祝你好运！</b></p>
