#include"expresslist.hpp"
#include<iostream>
using namespace std;
// 添加记录功能封装
void addRecord(ExpressList&list){
    Express e;//创建一个临时的快递对象
    e.input();
    list.add(e);//调用链表的 add() 方法，把这条记录插入链表
}

// 删除记录功能封装
void deleteRecord(ExpressList&list){
    string id;
    cout<<"请输入要删除的快递单号：";
    cin>>id;
    list.removeById(id);
}

// 修改记录功能封装
void updateRecord(ExpressList&list){
    string id;
    cout<<"请输入要修改的快递单号：";
    cin>>id;
    cin.ignore();// 清除换行符，防止e.input()中的getline被跳过
    Express e;
    e.input();
    if(list.update(id,e))
        cout<<"修改成功！"<<endl;
    else
        cout<<"修改失败，单号不存在。"<<endl;
}

// 精确查询菜单
void exactQueryMenu(ExpressList&list){
    int field;
    do{
        cout<<"\n精确查询字段选择：\n"
            <<"1-单号  2-类别  3-寄送人地址  4-寄送人电话\n"
            <<"5-寄送人备注  6-收件人地址  7-收件人电话\n"
            <<"8-收件人备注  9-收件日期  10-派送日期\n"
            <<"请输入字段编号（1-10）：";
        cin>>field;
        if(field<1||field>10)
            cout<<"字段编号必须在1-10之间，请重新输入！"<<endl;
    }while(field<1||field>10);
    string value;
    cout<<"请输入完整的查询值：";
    cin>>value;
    list.exactQuery(field,value);
}

// 模糊查询菜单
void fuzzyQueryMenu(ExpressList&list){
    int field;
    do{
        cout<<"\n模糊查询字段选择：\n"
            <<"1-单号  2-类别  3-寄送人地址  4-寄送人电话\n"
            <<"5-寄送人备注  6-收件人地址  7-收件人电话\n"
            <<"8-收件人备注  9-收件日期  10-派送日期\n"
            <<"请输入字段编号（1-10）：";
        cin>>field;
        if(field<1||field>10)
            cout<<"字段编号必须在1-10之间，请重新输入！"<<endl;
    }while(field<1||field>10);
    string keyword;
    cout<<"请输入关键词：";
    cin>>keyword;
    list.fuzzyQuery(field,keyword);
}

int main(){
    const string FILENAME="express.txt";    // 数据文件名
    ExpressList list(FILENAME);              // 创建快递列表对象
    list.loadFromFile(FILENAME);            // 启动时读文件

    int choice=0;
    do{
        // 显示主菜单
        cout<<"\n========= 快递业务管理系统 ========="<<endl;
        cout<<"1. 浏览全部快递信息"<<endl;
        cout<<"2. 增加快递记录"<<endl;
        cout<<"3. 删除快递记录"<<endl;
        cout<<"4. 修改快递记录"<<endl;
        cout<<"5. 精确查询"<<endl;
        cout<<"6. 模糊查询"<<endl;
        cout<<"7. 按收件日期统计"<<endl;
        cout<<"8. 疑难件追踪"<<endl;
        cout<<"9. 排序显示"<<endl;
        cout<<"10. 保存并退出"<<endl;
        cout<<"请输入您的选择：";
        cin>>choice;
        switch(choice){
        case 1: // 浏览全部
            list.displayAll();break;
        case 2: // 增加
            cin.ignore();               // 清除换行符，防止e.input()中的getline被跳过
            addRecord(list);break;
        case 3: // 删除
            deleteRecord(list);break;
        case 4: // 修改
            updateRecord(list);break;
        case 5: // 精确查询
            exactQueryMenu(list);break;
        case 6: // 模糊查询
            fuzzyQueryMenu(list);break;
        case 7:{ // 日期统计
            string date;
            do{
                cout<<"请输入收件日期（YYYY-MM-DD）：";
                cin>>date;
                if(!Express::isValidDate(date))
                    cout<<"日期格式错误或日期不合法，请重新输入！"<<endl;
            }while(!Express::isValidDate(date));
            list.statisticsByDate(date);
            break;
        }
        case 8: // 疑难件追踪
            list.trackDifficult();break;
        case 9:{ // 排序
            int field;
            do{
                cout<<"\n排序字段选择：\n"
	            <<"1-单号  2-类别  3-寄送人地址  4-寄送人电话\n"
	            <<"5-寄送人备注  6-收件人地址  7-收件人电话\n"
	            <<"8-收件人备注  9-收件日期  10-派送日期\n"
	            <<"请输入字段编号（1-10见上，或11-金额）：";
                cin>>field;
                if(field<1||field>11)
                    cout<<"字段编号必须为1-11！"<<endl;
            }while(field<1||field>11);
            int ascInput;
            do{
                cout<<"升序(1)/降序(0)：";
                cin>>ascInput;
                if(ascInput!=0&&ascInput!=1)
                    cout<<"请输入0或1！"<<endl;
            }while(ascInput!=0&&ascInput!=1);
            list.sortByField(field,ascInput==1);
            break;
        }
        case 10: // 保存并退出
            list.saveToFile(FILENAME);
            cout<<"数据已保存，感谢使用！"<<endl;
            break;
        default:
            cout<<"无效选项，请重新输入。"<<endl;
        }
    }while(choice!=10);
    return 0;
}
