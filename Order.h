#ifndef Order_h
#define Order_h
#include "OrderItem.h"
#include <vector>
#include<string>
#include<stdexcept>
using namespace std;
class Order{
private:
vector<OrderITem>items;
int IDorder;
string created;
string statues;
double amount;
public:
  Order(int orderID,const vector<OrderITem>&orderitem,const string&creat,const string&st){
      //علشان كل مره وهو بيبنشاءه ميغيرش في القيم المعطاه وياخدها بالاصل  وميعملش نسخه كل مره
    IDorder=orderID;
    items=orderitem;
    created=creat;
   statues=st;
   amount=0;
  if( orderID<=0){
        throw invalid_argument("ID must be positive");

  }
  if(items.empty()){
    throw invalid_argument("Order must contain at least one item");
  }
 for(int i=0;i<items.size();i++){
    amount+=items[i].getTOtalLines();
 }

  }
  int getOrderID()const{
  return IDorder;}
  vector<OrderITem>getitemsorder(){
      return items;
  }
  string getCreated()const{
  return created;}

string getstatus()
{return statues;
}
double getTotalamount()const
{return amount;}


};




















#endif // Order_h
