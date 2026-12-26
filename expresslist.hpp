#ifndef EXPRESSLIST_H
#define EXPRESSLIST_H
#include"express.hpp"
#include<fstream>       // 用于文件读写
#include<sstream>       // 用于字符串流解析

//链表节点
struct Node{
    Express data;
    Node *next;
    Node(const Express &e):data(e),next(0){}//创建节点的时候调用的构造函数，其中next（0）为空指针 
};

//快递列表管理类
class ExpressList{
private:
    Node*head;//头指针
    int size;//记录数量
    string dataFile; // 新增保存文件名
public:
    ExpressList(const string& fname="express.txt"):head(0),size(0),dataFile(fname){}
    ~ExpressList();
    void add(const Express &e);//增加记录
    bool removeById(const string &id);//按单号删除
    bool update(const string &id,const Express &newE);//修改记录
    void displayAll()const;//浏览全部
    void exactQuery(int field,const string &value)const;//精确查询
    void fuzzyQuery(int field,const string &keyword)const;//模糊查询
    void statisticsByDate(const string &date)const;//按收件日期统计
    void trackDifficult()const;//疑难件追踪
    void sortByField(int field,bool asc=true);//排序显示
    void loadFromFile(const string &filename);//从文件加载
    void saveToFile(const string &filename)const;//保存到文件
    bool isIdExist(const string &id)const;//检查单号是否存在
};
#endif
