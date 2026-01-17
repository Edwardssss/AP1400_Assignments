# 高级编程 - 作业4
<p align="center"><b>作业4 - 2022春季学期 <br> 截止时间：奥尔迪贝赫什特月13日（周二）晚上11:59</b></p>

## 概述

本次作业我们将实现自己的智能指针。具体来说，我们要实现自定义的 `SharedPtr` 和 `UniquePtr` 类，功能基本覆盖 std::shared_ptr 和 std::unique_ptr。

你需要实现两个类模板：`UniquePtr` 和 `SharedPtr`，并完成下述各项功能。

**注意：** 你只能修改 `unique_ptr.hpp/h`、`shared_ptr.hpp/h`，以及 `main.cpp` 的 debug 区域。

</br>

# UniquePtr 类
定义一个模板类 `UniquePtr`，并实现如下功能：

该类应有一个成员变量 `T* _p`（T 为模板参数），用于存储传入的指针。

- **构造函数**
实现构造函数，使如下代码可以正常工作。你的构造函数应能正确地将动态指针存入 `_p`。

	```cpp
	UniquePtr<int> ptr{new int{10}};
	```

- **make_unique**（类外实现）
推荐的 std::unique_ptr 构造方式是 `std::make_unique`，请实现类似函数，使如下代码可用：

	```cpp
	UniquePtr<int> ptr{make_unique<int>(10)};
	```

- **默认构造函数**
实现默认构造函数，使如下代码可用，并将 `_p` 赋值为 `nullptr`。

	```cpp
	UniquePtr<int> ptr;
	```
- **析构函数**
处理类中动态指针时，必须实现析构函数。请正确实现析构函数并删除指针（*提示：删除后赋值为 nullptr*）。

	```cpp
	~UniquePtr()
	```
- **拷贝构造函数**
UniquePtr 不允许拷贝，请确保如下代码编译报错。

	```cpp
	UniquePtr<int> ptr1{new int{10}};
	UniquePtr<int> ptr2{ptr1};
	```

- **赋值运算符=**
同样不允许如下赋值，编译应报错。

	```cpp
	UniquePtr<int> ptr1{new int{10}};
	UniquePtr<int> ptr2{new int{11}};
	ptr2 = ptr1;
	```
- **get**
get() 返回类中存储的原始指针。

	```cpp
	UniquePtr<int> ptr{new int{10}};
	std::cout << ptr.get() << std::endl; // 输出：类中存储的原始指针
	```
- **解引用运算符***
智能指针应能像原始指针一样解引用。

	```cpp
	UniquePtr<int> ptr{new int{10}};
	std::cout << *ptr << std::endl; // 输出：10
	```
- **箭头运算符->**
智能指针应能像原始指针一样使用箭头运算符。

	```cpp
	UniquePtr<std::string> ptr{new std::string{"hello"}};
	std::cout << ptr->length() << std::endl; // 输出：5
	```

- **reset**
reset() 删除指针并赋值为 nullptr：

	```cpp
	void reset();
	```

- **reset（带参数）**
reset() 可接收新指针，删除旧指针后存储新指针：

	```cpp
	UniquePtr<std::string> ptr{new std::string{"hello"}};
    ptr.reset(new std::string{"nice"});
	std::cout << *ptr << std::endl; // 输出：nice
	```
- **release**
release() 返回类中存储的指针（类似 get），但有两点不同：UniquePtr 不再持有该指针，且 release 后指针不再由 UniquePtr 管理（需手动 delete）。

	```cpp
	UniquePtr<double> ptr{new double{1.567}};
    double *tmp{ptr.release()};
	std::cout << *tmp << std::endl; // 输出：1.567
    delete tmp; // 手动删除
	```

</br>

# SharedPtr 类
定义一个模板类 `SharedPtr`，并实现如下功能：

该类应有一个成员变量 `T* _p`（T 为模板参数），用于存储传入的指针。

- **构造函数**
实现构造函数，使如下代码可以正常工作。

	```cpp
	SharedPtr<int> ptr{new int{10}};
	```

- **make_shared**（类外实现）
推荐的 std::shared_ptr 构造方式是 `std::make_shared`，请实现类似函数，使如下代码可用：

	```cpp
	SharedPtr<int> ptr{make_shared<int>(10)};
	```

- **默认构造函数**
实现默认构造函数，使如下代码可用，并将 `_p` 赋值为 nullptr。

	```cpp
	SharedPtr<int> ptr;
	```
- **析构函数**
处理类中动态指针时，必须实现析构函数。请正确实现析构函数并删除指针（删除后赋值为 nullptr）。

	```cpp
	~SharedPtr()
	```

- **拷贝构造函数**
SharedPtr 支持拷贝，以下代码应能正常运行。

	```cpp
	SharedPtr<int> ptr1{new int{10}};
	SharedPtr<int> ptr2{ptr1};
	```

- **赋值运算符=**
SharedPtr 支持赋值，以下代码应能正常运行。

	```cpp
	SharedPtr<int> ptr1{new int{10}};
	SharedPtr<int> ptr2{new int{11}};
	ptr2 = ptr1;
	```

- **use_count**
SharedPtr 应能统计有多少实例指向同一地址。你需要为 SharedPtr 增加一个成员变量用于计数。

	**注意：** 你可能需要在构造、析构等函数中调整计数逻辑。

	```cpp
	SharedPtr<int> ptr1{make_shared<int>(10)};
	std::cout << ptr1.use_count() << std::endl; // 输出：1
    SharedPtr<int> ptr2{ptr1};
	std::cout << ptr1.use_count() << std::endl; // 输出：2
	std::cout << ptr2.use_count() << std::endl; // 输出：2
	```

- **get**
get() 返回类中存储的原始指针。

	```cpp
	SharedPtr<int> ptr{new int{10}};
	std::cout << ptr.get() << std::endl; // 输出：类中存储的原始指针
	```
- **解引用运算符***
智能指针应能像原始指针一样解引用。

	```cpp
	SharedPtr<int> ptr{new int{10}};
	std::cout << *ptr << std::endl; // 输出：10
	```
- **箭头运算符->**
智能指针应能像原始指针一样使用箭头运算符。

	```cpp
	SharedPtr<std::string> ptr{new std::string{"hello"}};
	std::cout << ptr->length() << std::endl; // 输出：5
	```

- **reset**
reset() 删除指针并赋值为 nullptr：

	```cpp
	void reset();
	```

- **reset（带参数）**
reset() 可接收新指针，删除旧指针后存储新指针：

	```cpp
	SharedPtr<std::string> ptr{new std::string{"hello"}};
    ptr.reset(new std::string{"nice"});
	std::cout << *ptr << std::endl; // 输出：nice
	```

</br> 
 
# 挑战
- 如果你看到这里，恭喜你，只剩最后一部分了。请实现如下功能：让你的智能指针可以用于 if 条件判断，如果内部存储的是 nullptr，则条件为 false，否则为 true。

	```cpp
	UniquePtr<double> ptr{new double{1.567}};
    if(ptr) // => true
        // something
	ptr.reset();
	if(ptr) // => false
        // some other thing
	```
	请为 UniquePtr 和 SharedPtr 都实现此功能。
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
