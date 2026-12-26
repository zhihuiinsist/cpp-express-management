#ifndef EXPRESS_H
#define EXPRESS_H
#include<string>
#include<iostream>
#include<iomanip>
using namespace std;
//快递信息类
class Express{
public:
    Express():signedFlag(false),amount(0.0),difficult(false){}//构造函数 
    string getId()const{
		return id;
	}
    string getType()const{
		return type;
	}
    string getSenderAddr()const{
		return senderAddr;
	}
    string getSenderTel()const{
		return senderTel;
	}
    string getSenderNote()const{
		return senderNote;
	}
    string getReceiverAddr()const{
		return receiverAddr;
	}
    string getReceiverTel()const{
		return receiverTel;
	}
    string getReceiverNote()const{
		return receiverNote;
	}
    string getReceiveDate()const{
		return receiveDate;
	}
    string getDeliveryDate()const{
		return deliveryDate;
	}
    bool getSigned()const{
		return signedFlag;
	}
    double getAmount()const{
		return amount;
	}
    bool getDifficult()const{
		return difficult;
	}
    string getDifficultNote()const{
		return difficultNote;
	}
	//以上是类似的构造函数 
    void setId(const string&s){
		id=s;
	}
    void setType(const string&s){
		type=s;
	}
    void setSenderAddr(const string&s){
		senderAddr=s;
	}
    void setSenderTel(const string&s){
		senderTel=s;
	}
    void setSenderNote(const string&s){
		senderNote=s;
	}
    void setReceiverAddr(const string&s){
		receiverAddr=s;
	}
    void setReceiverTel(const string&s){
		receiverTel=s;
	}
    void setReceiverNote(const string&s){
		receiverNote=s;
	}
    void setReceiveDate(const string&s){
		receiveDate=s;
	}
    void setDeliveryDate(const string&s){
		deliveryDate=s;
	}
    void setSigned(bool b){
		signedFlag=b;
	}
    void setAmount(double a){
		amount=a;
	}
    void setDifficult(bool b){
		difficult=b;
	}
    void setDifficultNote(const string&s){
		difficultNote=s;
	}
	
    void input();//录入一条记录
    
    void display()const;//输出一条记录
    
    string getField(int field)const;//根据编号返回字段字符串
    
    static bool isValidDate(const string& date);//对日期的合法性检测
	 
private:
    string id;//单号
    string type;//派送单
    string senderAddr;//寄送人地址
    string senderTel;//寄送人电话
    string senderNote;//寄送人备注
    string receiverAddr;//收件人地址
    string receiverTel;//收件人电话
    string receiverNote;//收件人备注
    string receiveDate;//收件日期
    string deliveryDate;//派送日期
    bool signedFlag;//签收信息
    double amount;//金额
    bool difficult;//是否疑难件
    string difficultNote;//疑难件备注
};
#endif
