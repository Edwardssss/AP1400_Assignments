# 高级编程 - 作业2
<p  align="center"> <b>作业2 - 2022年春季学期 <br> 截止日期：伊斯法罕月24日星期二 - 晚上11:59</b> </p>

## 概述

本次作业我们将实现一个简单的程序来模拟**加密货币**中的相关操作。
我们将实现两个类，一个叫做`Server`，另一个叫做`Client`。与著名的加密货币不同，我们将使用一个中心化的服务器来跟踪客户端和交易，客户端则可以通过服务器相互转账，并且最重要的是可以挖矿以获得奖励。
请注意，本次作业你需要理解*哈希*和*数字签名*的概念，你可以使用`crypto.cpp/h`文件中提供的函数。
**注意：** 你只被允许修改`server.cpp/h`、`client.cpp/h`，以及`main.cpp`中的debug部分。

# Server 类
请使用下面的代码片段实现该类。**注意：** 如有必要，你可以为这些函数添加一些关键字。除此之外，不允许更改函数或在该类中添加其他函数。
```cpp
class Server
{
public:
	Server();
	std::shared_ptr<Client> add_client(std::string id);
	std::shared_ptr<Client> get_client(std::string id);
	double get_wallet(std::string id);
	bool parse_trx(std::string trx, std::string sender, std::string receiver, double value);
	bool add_pending_trx(std::string trx, std::string signature);
	size_t mine();
private:
	std::map<std::shared_ptr<Client>, double> clients;
};
```

---

- **clients**
该成员变量将每个客户端映射到其钱包。钱包即该客户端拥有的金额。

 - **add_client**
该函数将创建一个指定`id`的新*Client*。如果该`id`已存在，服务器应自动在其末尾添加一个随机4位数字。<br />
**::更新::** 每个客户端初始分配5个币。<br />
**注意：** 不要用*srand*生成随机数。


 - **get_client**
通过该函数可以使用`id`获取指向Client的指针。


 - **get_wallet**
通过该函数返回用户名为`id`的客户端的钱包余额。


 - **parse_trx**
每笔交易有3个属性：**i)** 发送者id **ii)** 接收者id **iii)** 转账金额。
我们用一个字符串表示每笔交易，将这些属性用`-`连接。例如*ali*向*hamed*转账*1.5*币，交易字符串为`"ali-hamed-1.5"`。
该函数将解析此字符串格式并分别输出每个属性，如果字符串格式不标准应抛出运行时错误。

- **add_pending_trx**
	每个Client可以使用上述格式添加一笔待处理交易。
	只有在验证发送者签名且其钱包余额充足时才接受待处理交易。
	**注意：** 请在`Server`类外部定义如下变量，并将待处理交易保存在其中。
	```cpp
	std::vector<std::string> pending_trxs;
	```
	
- **mine**
如助教课上所述，每笔交易在被挖矿前都处于待处理状态。挖矿时需将所有待处理交易拼接：
例如有3笔交易`"ali-hamed-1.5"`、`"mhmd-maryam-2.25"`、`"mahi-navid-0.5"`，最终字符串为：`"ali-hamed-1.5mhmd-maryam-2.25mahi-navid-0.5"`。我们称之为*mempool*。
你还需在该字符串末尾添加一个*nonce*。挖矿时，服务器生成mempool并向每个Client请求nonce，计算最终字符串的*sha256*。若某个nonce生成的*sha256*在前10位中有连续4个零，则挖矿成功，提交正确nonce的客户端将获得6.25币奖励。
挖矿成功后，所有待处理交易将被移除，并将其影响应用到客户端余额上。<br />
**::更新::** 将4个零改为连续3个零，以加快运行速度。<br />
**注意：** 挖矿成功后，打印矿工id并返回对应nonce。



# Client 类
请使用下面的代码片段实现该类。**注意：** 如有必要，你可以为这些函数添加一些关键字。不允许更改函数或在该类中添加其他函数。
```cpp
class Client
{
public:
	Client(std::string id, const Server& server);
	std::string get_id();
	std::string get_publickey();
	double get_wallet();
	std::string sign(std::string txt);
	bool transfer_money(std::string receiver, double value);
	size_t generate_nonce();
private:
	Server const* const server;
	const std::string id;
	std::string public_key;
	std::string private_key;
};
```

---

- **构造函数**
创建Client对象并用输入参数初始化变量。同时为客户端生成RSA密钥对（公钥和私钥）。


- **get_id**
返回Client的id。


- **get_publickey**
返回Client的公钥。


- **get_wallet**
返回Client的钱包余额。


- **:更新:: sign**
用私钥对输入内容签名并返回签名值。

- **transfer_money**
根据输入在服务器创建一笔交易。请使用上述指定的字符串格式，并用私钥对最终交易字符串签名。用你的签名和交易签名通过*add_pending_trx*函数在Server中创建待处理交易。


 - **generate_nonce**
返回一个随机数作为nonce，供服务器挖矿时使用。


# 问题
- 如上所述，你需要在Server类外部定义`std::vector<std::string> pending_trxs;`以跟踪待处理交易。请在main.cpp中添加如下函数，并使其能正确打印待处理交易。

	```cpp
	void  show_pending_transactions()
	{
		std::cout  <<  std::string(20, '*') <<  std::endl;
		for(const  auto& trx : pending_trxs)
			std::cout << trx <<  std::endl;
		std::cout  <<  std::string(20, '*') <<  std::endl;
	}
	```

- 变量`std::map<std::shared_ptr<Client>, double> clients;`是Server类的私有成员。请在Server类外部定义如下函数，并使其能正确工作。
	```cpp
	void  show_wallets(const  Server& server)
	{
		std::cout << std::string(20, '*') << std::endl;
		for(const auto& client: server.clients)
			std::cout << client.first->get_id() <<  " : "  << client.second << std::endl;
		std::cout << std::string(20, '*') << std::endl;
	}
	```
	
# 提示
`crypto.cpp/h`文件中函数的用法说明：
- 计算字符串的*sha256*可用如下函数：
	```cpp
	std::string hash{crypto::sha256("hi")}
	```
- 生成RSA密钥对：
	```cpp
	std::string public_key{}, private_key{};
	crypto::generate_key(public_key, private_key);
	```
- 用RSA密钥对字符串签名和验证：
	```cpp
	std::string signature = crypto::signMessage(private_key, "my data");
	bool authentic = crypto::verifySignature(public_key, "my data", signature);
	```

# 最后
如前所述，除非特别说明，请勿更改已填充的其他文件。如需测试代码，可在`main.cpp`的debug部分进行。

```cpp
if (true) // 设为false以运行单元测试  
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
<p  align="center"> <b>祝你好运</b> </p>
