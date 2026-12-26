#include"express.hpp"

static bool my_isdigit(char c){
    return c>='0'&&c<='9';
}//判断字符是否为数字 

static bool isValidPhone(const string&s){
    if(s.length()!=11)return 0;
    for(size_t i=0;i<s.size();++i)
        if(!my_isdigit(s[i]))return 0;
    return 1;
}

static bool isBlank(const string&s){
    for(size_t i=0;i<s.size();++i)
        if(s[i]!=' ')return 0;
    return 1;
}//判断字符串是否全为空格或空

bool Express::isValidDate(const string&date){
    if(date.length()!=10)return 0;
    if(date[4]!='-'||date[7]!='-')return 0;
    for(int i=0;i<10;++i){
        if(i==4||i==7)continue;
        if(!my_isdigit(date[i]))return false;
    }
    int month=(date[5]-'0')*10+(date[6]-'0');
    int day=(date[8]-'0')*10+(date[9]-'0');
    if(month<1||month>12)return 0;
    int maxDay=31;
    if(month==4||month==6||month==9||month==11)maxDay=30;
    else if(month==2)maxDay=28;
    if(day<1||day>maxDay)return 0;
    return 1;
}// 检查日期格式

//录入快递信息
void Express::input(){
    do{
        cout<<"请输入快递单号：";
        getline(cin,id);
        if(isBlank(id))cout<<"单号不能为空，请重新输入！"<<endl;
    }while(isBlank(id));
    cout<<"类别（1-派送单，2-收件单）：";
    int t;
    cin>>t;
    while(t!=1&&t!=2){
  		cout<<"输入错误，请重新输入类别（1-派送单，2-收件单）：";
		cin>>t; 
	}//对代码进行防护，否则输入其他数字也能进行后续; 
    type=(t==1)?"派送单":"收件单";
    cin.ignore(); 
    
    cout<<"寄送人地址：";
    getline(cin,senderAddr);
    do{
    	cout<<"寄送人电话：";
    	getline(cin,senderTel);
    	if(!isValidPhone(senderTel))
        cout<<"电话号码必须为11位数字，请重新输入！"<<endl;
	}while(!isValidPhone(senderTel));
    cout<<"寄送人备注：";
    getline(cin,senderNote);
    cout<<"收件人地址：";
    getline(cin,receiverAddr);
    do{
	    cout<<"收件人电话：";
	    getline(cin,receiverTel);
	    if(!isValidPhone(receiverTel))
        cout<<"电话号码必须为11位数字，请重新输入！"<<endl;
	}while(!isValidPhone(receiverTel));
    cout<<"收件人备注：";
    getline(cin,receiverNote);
    
    do{
        cout<<"收件日期(YYYY-MM-DD)：";
        cin>>receiveDate;
        if(!isValidDate(receiveDate))
            cout<<"日期格式错误或日期不合法，请重新输入！"<<endl;
    }while(!isValidDate(receiveDate));
    do{
        cout<<"派送日期(YYYY-MM-DD)：";
        cin>>deliveryDate;
        if(!isValidDate(deliveryDate))
            cout<<"日期格式错误或日期不合法，请重新输入！"<<endl;
    }while(!isValidDate(deliveryDate));
    
    cout<<"签收信息（1-是/0-否）：";
    int s;
    cin>>s;
    while(s!=1&&s!=0){
    	cout<<"输入错误，请重新输入签收信息（1-是/0-否）：";
		cin>>s; 
	}//同上进行防护 
    signedFlag=(s==1);
    
    do{
        cout<<"金额：";
        cin>>amount;
        if(amount<0)cout<<"金额不能为负数，请重新输入！"<<endl;
    }while(amount<0);
    cout<<"是否疑难件（1-是/0-否）：";
    int d;
    cin>>d;
    while(d!=1&&d!=0){
    	cout<<"输入错误，请重新输入是否疑难件（1-是/0-否）：";
		cin>>d; 
	}//同上进行防护
    difficult=(d==1);
    if(difficult){
        cin.ignore();
        cout<<"疑难件备注：";
        getline(cin,difficultNote);
    }
}
//显示一条快递记录
void Express::display()const{
    cout<<left<<setw(12)<<id<<setw(8)<<type<<setw(12)<<receiveDate<<setw(12)<<deliveryDate<<setw(6)<<(signedFlag?"是":"否")<<setw(8)<<amount<<setw(8)<<(difficult?"是":"否")<<endl;
}
//获取查询
string Express::getField(int field)const{
    switch(field){
        case 1:return id;
        case 2:return type;
        case 3:return senderAddr;
        case 4:return senderTel;
        case 5:return senderNote;
        case 6:return receiverAddr;
        case 7:return receiverTel;
        case 8:return receiverNote;
        case 9:return receiveDate;
        case 10:return deliveryDate;
        default:return "";
    }
}


