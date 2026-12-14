#ifndef OrderItem_h
#define OrderItem_h
#include "product.h"
#include<vector>
#include<string>
#include<stdexcept>
using namespace std;
class OrderITem{
private:
int IDorderitem;
int ProductID;
int quantity;
double price;
string namesnap;
double TotalLines;
public:
OrderITem(int idorderitem,int Idproduct,int quty,double p,string name){
if(idorderitem<=0||Idproduct<=0){
    throw invalid_argument("ID must be positive");

}
if(quty<1){
    throw invalid_argument("quantity must be at least 1 or greater");
}
if(p<=0){
    throw invalid_argument("Price must be greater than zero");
}
IDorderitem=idorderitem;
ProductID=Idproduct;
quantity=quty;
price=p;

namesnap=name;
TotalLines=p*quty;

}
int getOrderItemID(){
return IDorderitem;}
int getIDProduct(){
return ProductID;}
int getQuantity(){
return quantity;}
double getPrice(){
return price;}
string getName(){
return namesnap;}
double getTOtalLines(){
return TotalLines;}


};












































#endif // OrderItem_h
