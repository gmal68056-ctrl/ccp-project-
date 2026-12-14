#ifndef Filerepository_h
#define Filerepository_h
#include "product.h"
#include "catalog.h"
#include<string>
#include<fstream>
#include<vector>
#include<sstream>
#include"Order.h"
#include"OrderItem.h"
#include <iostream>
using namespace std;
class Filerepository{
private:
    string productsfile;
    string ordersfile;
    string orderItemfile;
public:
Filerepository(string pfile,string ofile,string ifile){
productsfile=pfile;
ordersfile=ofile;
orderItemfile=ifile;
}
bool saveproducts(catalog&c){
ofstream file(productsfile.c_str());//  file للشكل الي عايزه  string علشان يحولي  ال
if(!file.is_open()){
    return false;
}
vector<Product>allfile=c.getAllProduct();
for(int i=0;i<allfile.size();i++){
    file<<allfile[i].getID()<<"|"<<allfile[i]. getName()<<"|"<<allfile[i].getBrand()<<"|"<<allfile[i].getPrice()<<"|"
    <<allfile[i].getStock()<<"|"<<allfile[i].getDescription()<<"|"<<allfile[i].getIsactive()<<endl;

}
file.close();
return true;



}
vector<Product>LoadingProduct(){
    vector<Product>result;
ifstream file(productsfile.c_str());
if(!file.is_open()){
    cout<<"Not Found! "<<endl;
    return result;
}
string line;
int linenum=0;
while(getline(file,line)){
      linenum++;
   stringstream ss(line);//لتقسيم السطر
   vector<string>fields;//لتخزين التقسيم
   string field;
   while(getline(ss,field,'|')){// "|"عند القراءه يتوقف لحد
    fields.push_back(field);
   }
if(fields.size()!=7){//لو عددهم ستوي رقم تاني كده يكون حصل في تلف
    cout<<"Line: "<<linenum<<"Is damage,skipped"<<endl;//يرجع السطر التالف ويتخطي ويكمل
    continue;


}
try{
Product p(stoi(fields[0]),fields[1],fields[2],stod(fields[3]),stod(fields[4]),fields[5]);//لتغير النص لرقم  علشان لما بيقراه بعد التقسيم بيتقرء نص  وليس رقم
p.setActive(fields[6]=="1");
result.push_back(p);

}
catch(...){
 cout<<"Line=: "<<linenum<<" "<<"has invalid data"<<endl;}

}
file.close();
return result;

}
bool saveOrder( Order &o){
ofstream file1(ordersfile.c_str(),ios::app);
if(!file1.is_open()){
    return false;
}
file1<<o.getOrderID()<<"|" <<o.getCreated()<<"|" <<o.getstatus()<<"|";
vector<OrderITem>items=o.getitemsorder();
for(int i=0;i<items.size();i++){
    if(i>0){
        file1<<";";
    }
    file1<<items[i].getOrderItemID()<<" ,"<<items[i].getIDProduct()<<","<<items[i].getQuantity()<<"," <<
    items[i].getPrice()<<","<< items[i].getName();
}
file1<<endl;
 file1.close();
  return true;


}

vector<Order>LoadingOrder(){
vector<Order>result;
ifstream file1(ordersfile.c_str());
if(!file1.is_open()){
    cout<<"Not Found! "<<endl;
    return result;
}
string line;
int linenumber=0;
while(getline(file1,line)){
  linenumber++;
  if(line.empty()){
    continue;
  }
stringstream s1(line);
vector<string>fileds;
string filed;
while(getline(s1,filed,'|')){
  fileds.push_back(filed);
}
if(fileds.size()!=4){
    cout<<"Line: "<<linenumber<<"Is damage, skipped"<<endl;
    continue;

}
try{
vector<OrderITem>items;
stringstream itemstream(fileds[3]);
string rec;
while(getline(itemstream,rec,';')){
         if(rec.empty()){
    continue;
  }
    stringstream rs(rec);
    vector<string>p;
    string part;
    while(getline(rs,part,',')){
        p.push_back(part);
    }
   if(p.size()!=5){
    throw invalid_argument("bad item");
}
OrderITem item(stoi(p[0]),stoi(p[1]),stoi(p[2]),stod(p[3]),p[4]);
items.push_back(item);
}
Order r(stoi(fileds[0]),items,fileds[1],fileds[2]);
result.push_back(r);
}
catch(...){
 cout<<"Line=: "<<linenumber<<" "<<"has invalid data"<<endl;
 }
 }
 file1.close();
return result;


}
int getNextID(){
ifstream file2(ordersfile.c_str());
if(!file2.is_open()){
    return 1;//يعني لو متفتحش رجعلي 1 علشان اعرف ان ده اول اوردر يضاف
}
string line;
int maxID=0;
while(getline(file2,line)){
    if(line.empty()){
        continue;
    }
    int pos=line.find('|');
    if(pos==string::npos){
       continue;}
        try{

        int id=stoi(line.substr(0,pos));
        if(id>maxID){
            maxID=id;
        }
        }
        catch(...){
        }}
        file2.close();
        return maxID+1;


}



















};


#endif // Filerepository_h




































