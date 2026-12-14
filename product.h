#ifndef product_h
#define product_h
#include<string>
#include<stdexcept>
using namespace std;
class Product{
private:
 string name;
 int ID;
 string Brand;
 double price;
 int stock;
 bool Isactive;
 string description;

public:
 Product(int id,string n,string bran,double p,int s,string des){
  if(id<=0){
    throw invalid_argument("ID must be positive");
  }
  if(p<=0){
    throw invalid_argument("Price must be greater then zero");
  }
  if(s<=0){
    throw invalid_argument("Stock cannot be negative");
  }

 name=n;
 ID=id;
 Brand=bran;
 price=p;
 stock=s;
 description=des;
 Isactive=true;
 }
  string getName(){
  return name;}
  int getID(){
  return ID;}
  string getDescription(){
  return description;}
  double getPrice(){
  return price;}
  int getStock(){
  return stock;}
  bool setPrice(double value){
      if(value<=0){
       return false; }

 price=value;
  return true; }

 bool setStock(int value){
     if(value<0){
     return false;
     }
 stock=value;
  return true;}
 void setActive(bool statue){
 Isactive=statue;}
 bool getIsactive(){
 return Isactive;}
string getBrand(){
return Brand;}
};

#endif // product_h

