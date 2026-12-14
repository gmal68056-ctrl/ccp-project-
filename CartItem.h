#ifndef Cartitem_h
#define Cartitem_h
#include "product.h"
#include<stdexcept>
using namespace std;
class CartItem{
private:
int productID;
int quantity;
public:
CartItem(int pid,int q){
    if(q<1){
        throw invalid_argument("quantity must be at least 1");
    }
productID=pid;
quantity=q;

}
int getProductID(){
return productID;}
bool setquantity(int u){
    if(u<1){
            return false;}
    quantity=u;
    return true;
}
int getquantity(){
return quantity;}
bool increasquantity(int q){//علشان لو المنتج تكرر مرتين يدمجهم في سطر
if(q<1){
return false;}
quantity+=q;
 return true;


}














};



































#endif // Cartitem
