#include"expresslist.hpp"
#include<iostream>
using namespace std;

//自定义字符转小写
char my_tolower(char c){
    if(c>='A'&&c<='Z')
        return c+('a'-'A');
    return c;
}
//字符串转小写
string toLowerString(const string &s){
    string result=s;
    for(size_t i=0;i<result.size();++i){
        result[i]=my_tolower(result[i]);
    }
    return result;
}

//链表释放
ExpressList::~ExpressList(){
	saveToFile(dataFile); // 新增自动保存
    Node *p=head;
    while(p){
        Node *temp=p;
        p=p->next;
        delete temp;
    }//先移动指针，后删除 
}
//添加记录（从尾进行记录 
void ExpressList::add(const Express &e){
    if(isIdExist(e.getId())){
        cout<<"错误：单号已存在，添加失败！"<<endl;
        return;
    }
    Node *n=new Node(e);
    n->next=NULL;                // 新节点将成为尾节点
    if(head==NULL)               // 链表为空
        head=n;
    else{                        // 找到链表末尾再插入
        Node *p=head;
        while(p->next!=NULL)
            p=p->next;
        p->next=n;
    }
    size++;
    cout<<"添加成功！"<<endl;
}
//删除记录
bool ExpressList::removeById(const string &id){
    Node *p=head;
    Node *prev=0;
    while(p){
        if(p->data.getId()==id){
            if(prev)prev->next=p->next;//prev直接指向p的下一个 
            else head=p->next;
            delete p;
            size--;
            cout<<"删除成功！"<<endl;
            return 1;
        }
        prev=p;
        p=p->next;
    }
    cout<<"未找到该单号。"<<endl;
    return 0; 
}
//修改记录
bool ExpressList::update(const string&id,const Express&newE){
    Node *p=head;
    while(p){
        if(p->data.getId()==id){
            p->data=newE;
            return 1;
        }
        p=p->next;
    }
    return 0;
}
//浏览全部记录
void ExpressList::displayAll()const{
    if(head==0){
        cout<<"暂无快递记录。"<<endl;
        return;
    }
    cout<<left<<setw(12)<<"单号"<<setw(8)<<"类别"<<setw(12)<<"收件日期"<<setw(12)<<"派送日期"<<setw(6)<<"签收"<<setw(8)<<"金额"<<setw(8)<<"疑难件"<<endl;
    Node *p=head;
    while(p){
        p->data.display();
        p=p->next;
    }
}
//精确查询
void ExpressList::exactQuery(int field,const string &value)const{
    bool found=0;
    Node *p=head;
    cout<<left<<setw(12)<<"单号"<<setw(8)<<"类别"<<setw(12)<<"收件日期"<<setw(12)<<"派送日期"<<setw(6)<<"签收"<<setw(8)<<"金额"<<setw(8)<<"疑难件"<<endl;
    while(p){
        if(p->data.getField(field)==value){
            p->data.display();
            found=1;
        }
        p=p->next;
    }
    if(!found)cout<<"无匹配记录。"<<endl;
}
//模糊查询
void ExpressList::fuzzyQuery(int field,const string&keyword)const{
    string lowerKw=toLowerString(keyword);//另外开一个使所有的字符变成小写 
    bool found=0;
    Node *p=head;
    cout<<left<<setw(12)<<"单号"<<setw(8)<<"类别"<<setw(12)<<"收件日期"<<setw(12)<<"派送日期"<<setw(6)<<"签收"<<setw(8)<<"金额"<<setw(8)<<"疑难件"<<endl;
    while(p){
        string fieldValue=toLowerString(p->data.getField(field));
        if(fieldValue.find(lowerKw)!=string::npos){//特殊常量，可以理解为无效位置 
            p->data.display();
            found=1;
        }
        p=p->next;
    }
    if(!found)cout<<"无匹配记录。"<<endl;
}
//按收件日期统计数量与金额
void ExpressList::statisticsByDate(const string&date)const{
    int count=0;
    double totalAmount=0.0;
    Node *p=head;
    while(p){
        if(p->data.getReceiveDate()==date){
            count++;
            totalAmount+=p->data.getAmount();
        }
        p=p->next;
    }
    cout<<"收件日期 "<<date<<" 共有 "<<count<<" 个快递，总金额为 "<<totalAmount<<" 元。"<<endl;
}
//疑难件追踪
void ExpressList::trackDifficult()const{
    cout<<"---------- 未签收快递 ----------"<<endl;
    Node *p=head;
    bool found=0;
    while(p){
        if(!p->data.getSigned()){
            p->data.display();
            found=1;
        }
        p=p->next;
    }
    if(!found)cout<<"无不签收记录。"<<endl;
    cout<<"---------- 疑难件列表 ----------"<<endl;
    p=head;
    found=false;
    while(p){
        if(p->data.getDifficult()){// 疑难件标志为真
            p->data.display();
            cout<<"   原因："<<p->data.getDifficultNote()<<endl;
            found=1;
        }
        p=p->next;
    }
    if(!found)cout<<"无疑难件记录。"<<endl;
}
//排序
void ExpressList::sortByField(int field,bool asc){
    if(head==0)return;
    for(Node *i=head;i->next!=0;i=i->next){//外层循环：i从头节点开始，直到倒数第二个节点
        for(Node *j=i->next;j!=0;j=j->next){//内层循环：j从i的下一个节点开始，到链表末尾
            string a=i->data.getField(field);// 节点i的字段值
            string b=j->data.getField(field);// 节点j的字段值
            bool needSwap=0;
            if(field==11){
                double amt1=i->data.getAmount();
                double amt2=j->data.getAmount();
                needSwap=asc?(amt1>amt2):(amt1<amt2);
            }
			else{
                needSwap=asc?(a>b):(a<b);
            }
            if(needSwap){// 交换两个节点的数据
                Express temp=i->data;
                i->data=j->data;
                j->data=temp;
            }
        }
    }
    cout<<"排序完成："<<endl;
    displayAll();
}

//检查单号是否存在
bool ExpressList::isIdExist(const string &id)const{
    Node *p=head;
    while(p){
        if(p->data.getId()==id)
            return 1;
        p=p->next;
    }
    return 0;
}

//从文件加载数据
void ExpressList::loadFromFile(const string&filename){
    ifstream in(filename.c_str());// 打开文件，c_str()是用来改成string以得到一个指向 string 内部 C 字符串的指针
    if(!in){
        cout<<"文件不存在，初始化为空。"<<endl;
        return;
    }
    string line;
    while(getline(in,line)){//每次读取一行
    	if(line.empty()) continue;
        stringstream ss(line);//读出一整行字符串 
        string parts[14];//临时存放14个字段
        int count=0;
        string part;//用于储存切出来的字符串 
        while(getline(ss,part,'|')){//使用getline 按 '|' 分割，从ss中都字符，将独到的内容存到part里 
            if(count<14)parts[count++]=part;
        }
        while(count<14)          // 不足14个字段，用空字符串补足
    		parts[count++]="";
        Express e;
        e.setId(parts[0]);//以下是赋值 
        e.setType(parts[1]);
        e.setSenderAddr(parts[2]);
        e.setSenderTel(parts[3]);
        e.setSenderNote(parts[4]);
        e.setReceiverAddr(parts[5]);
        e.setReceiverTel(parts[6]);
        e.setReceiverNote(parts[7]);
        e.setReceiveDate(parts[8]);
        e.setDeliveryDate(parts[9]);
        e.setSigned(parts[10]=="1");// 字符串转bool
        double amt;
		stringstream(parts[11])>>amt;// 金额转数字，从字符串转到数字 
		e.setAmount(amt);
        e.setDifficult(parts[12]=="1");
        e.setDifficultNote(parts[13]);
        // 头插法加入链表
        Node* newNode=new Node(e);
        newNode->next=NULL;
        if(head==NULL)
            head=newNode;
        else{
            Node *p=head;
            while(p->next!=NULL)
                p=p->next;
            p->next=newNode;
        }
        size++;
    }
    in.close();// 关闭文件
    cout<<"已加载 "<<size<<" 条记录。"<<endl;
}
// 保存数据到文件，字段用 | 分隔
void ExpressList::saveToFile(const string&filename)const{
    ofstream out(filename.c_str());// 打开文件（会覆盖原有内容）
    if(!out){
        cout<<"无法打开文件写入！"<<endl;
        return;
    }
    for(Node* p=head;p;p=p->next){// 遍历链表
        const Express&e=p->data;
        out<<e.getId()<<"|"
           <<e.getType()<<"|"
           <<e.getSenderAddr()<<"|"
           <<e.getSenderTel()<<"|"
           <<e.getSenderNote()<<"|"
           <<e.getReceiverAddr()<<"|"
           <<e.getReceiverTel()<<"|"
           <<e.getReceiverNote()<<"|"
           <<e.getReceiveDate()<<"|"
           <<e.getDeliveryDate()<<"|"
           <<(e.getSigned()?1:0)<<"|"
           <<e.getAmount()<<"|"
           <<(e.getDifficult()?1:0)<<"|"
           <<e.getDifficultNote()<<endl;
    }
    out.close();// 关闭文件 
}
