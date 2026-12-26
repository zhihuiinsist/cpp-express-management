# 快递业务管理系统

大一 C++ 课程设计。程序通过命令行菜单管理快递记录，使用链表存储，并在退出时保存到本地文件。

## 功能

- 浏览、新增、修改和删除快递记录
- 按字段精确查询和模糊查询
- 按收件日期统计、追踪疑难件及按字段排序

## 编译运行

在 Windows PowerShell 中使用 MinGW-w64 的 g++。在项目目录执行：

```powershell
chcp 65001
g++ -std=c++11 main.cpp express.cpp expresslist.cpp -o express-manager.exe
.\express-manager.exe
```

首次运行时可以通过菜单新增记录。选择 10 保存并退出，数据写入当前目录的 `express.txt`。再次启动会读取该文件。
