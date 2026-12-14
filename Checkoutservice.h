#ifndef CheckOutService_h
#define CheckOutService_h
#include <string>
#include<vector>
#include "catalog.h"
#include "Cart.h"
#include "Order.h"
#include "OrderItem.h"
#include<stdexcept>
using namespace std;
class Checkoutservice{
private:
    int nextorderID;
    int nextOrderItemID;
public:
 Checkoutservice(int nextorderID=1,int nextOrderItemID=1){
 this-> nextorderID=nextorderID;
this-> nextOrderItemID= nextOrderItemID;

 }
  Order checkout( Cart&c, catalog&a,string date ){

  if(c.ISEmpty()){
    throw invalid_argument("Cart is Empty");
  }
  vector<CartItem>cartitems=c.getItems();
  for(int i=0;i<cartitems.size();i++){//ونت بتلف عليهم روح شوف مخزون كل منتج
   Product*p=a.findID(cartitems[i].getProductID());
   if(p==nullptr){
    throw invalid_argument("Product not found");
   }
   if(p->getIsactive()==false){
        throw invalid_argument("Product is not activite");

   }
   if(cartitems[i].getquantity()>p->getStock()){
    throw invalid_argument("not enough stock!");
   }
  }
  for(int i=0;i<cartitems.size();i++){
   Product*p=a.findID(cartitems[i].getProductID());
  p->setStock(p->getStock()-cartitems[i].getquantity());}

 vector<OrderITem>orderitems;
 for(int i=0;i<cartitems.size();i++){
   Product*p=a.findID(cartitems[i].getProductID());
   OrderITem item (nextOrderItemID+i,p->getID(),cartitems[i].getquantity(),p->getPrice(),p->getName());
orderitems.push_back(item);

 }

 Order o(nextorderID,orderitems,date,"placed");
 for(int i=0;i<cartitems.size();i++){
Product*p=a.findID(cartitems[i].getProductID());
p->setStock(p->getStock()-cartitems[i].getquantity());

 }
 c.Clear();
 nextOrderItemID=nextOrderItemID+cartitems.size();//علشان لما اجي اشتري تاني الاوردياخذ من رقم جديد مش هيدي من رقم 1 كل مره ولكن في الذاكره فقط
 nextorderID=nextorderID+1;
 return o;



  }


};


#endif // CheckOutService_h



