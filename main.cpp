#include <iostream>
#include "product.h"
#include "catalog.h"
#include "filerepository.h"
#include "CartItem.h"
#include "Cart.h"
#include "OrderItem.h"
#include"Order.h"
#include"Checkoutservice.h"
#include<ctime>

using namespace std;
string todayDate(){
time_t now=time(0);//عداد للثواني
char buf[20];//كمصفوفه فاضيه هنكتب فيها التاريخ كنص
strftime(buf,20,"%d-%m-%y",localtime(&now));//تحول الوقت لليوم وشهر وسنه  وتحطه في المصفوفه
return buf;

}

int main()
{Product p(102,"Labtop","HP",25000,5,"15 inch");
cout<<"This is Device  Name-> "<<p.getName()<<endl;
cout<<"This is Device  Description-> "<<p.getDescription()<<endl;
if(p.setPrice(-150000)){
    cout<<" accepted"<<endl;
}
   else{
     cout<<"rejected! "<<endl;
   }
 cout<<p.getPrice()<<endl;
 if(p.setStock(2)){
     cout<<"accepted "<<endl;
 }
 else{
     cout<<"rejected!"<<endl;
   }
   cout<<p.getStock()<<endl;
try{
Product b(101,"PC1","Z",-15000,-3,"desc");
cout<<"Created"<<endl;

}
catch(const invalid_argument&x){
    cout<<"Error! "<<x.what()<<endl;

}
catalog c;
Product p1(1,"Labtop","HP",25000,5,"15 inch");
Product p2(2,"Mouse","Dell",200,4,"wirless");
cout<<c.addProduct(p1)<<endl;
cout<<c.addProduct(p2)<<endl;
Product*found=c.findID(2);
if(found!=nullptr){
    cout<<"Found-> "<<found->getName()<<endl;
}
else{
    cout<<"NOT Found! "<<endl;
}
cout<<c.deactiveProduct(111)<<endl;;
vector<Product>active=c.getactiveProduct();
for(int i=0;i<active.size();i++){
    cout<<active[i].getName()<<endl;
}


Filerepository savenamefiles("products.txt","order.txt","orderItem.txt");//لتخزين اسم الملفات
cout<<savenamefiles.saveproducts(c)<<endl;
vector<Product>load= savenamefiles.LoadingProduct();
for(int i=0;i<load.size();i++){
        cout<<load[i].getName()<<"-" <<load[i].getPrice()<<endl;
}


try{
CartItem a(2,3);
cout<<a.increasquantity(3)<<"->"<<a.getquantity()<<endl;
cout<<a.setquantity(-1)<<"->"<<a.getquantity()<<endl;
cout<<a.setquantity(10)<<"->"<<a.getquantity()<<endl;

cout<<"This is Product ID: "<<a.getProductID()<<endl;
CartItem t(1,0);

}
catch(const invalid_argument&e){
    cout<<"Error: "<<e.what()<<endl;
}
Cart mycart;
cout<<"AddProduct: "<<mycart.addproduct(2,2)<<endl;;
cout<<"AddProduct: "<<mycart.addproduct(3,4);
cout<<mycart.UpdateItems(2,6)<<endl;
cout<<mycart.UpdateItems(3,8)<<endl;
cout<<mycart.removeProduct(1)<<endl;
vector<CartItem> returnitems =mycart.getItems();
cout<<"returnitems "<<returnitems.size()<<endl;
for(int i=0;i<returnitems.size();i++){
    cout<<"returnitems"<<returnitems[i].getProductID()<<" X "
    <<returnitems[i].getquantity()<<endl;
}
mycart.Clear();
cout<<"Do Cart IsEmpty or not: "<<mycart.ISEmpty()<<endl;
cout<<"///////////////////////////////////////////"<<endl;
try{

OrderITem t(2,1,4,25.5,"Laptop");
cout<<"Item ID : "<<t.getOrderItemID()<<endl<<"Product ID: "<<t.getIDProduct()<<endl<<"Name: "<<t.getName()<<endl;
cout<<"Quantity: "<<t.getQuantity()<<endl<<"Price: "<<t.getPrice()<<endl<<"Total: "<<t.getTOtalLines()<<endl;
}
catch (const exception&e){
cout<<"UNEXPECTED ERROR:"<<e.what()<<endl;//علشان لو مش متوقعه اي خطا وطلع في غلط يمسك الخطا
}
try{

OrderITem t(-2,1,4,25.5,"pc1");
cout<<"FAIL:negative ID accepted"<<endl;

}catch(const invalid_argument&e){
cout<<"OK:"<<e.what()<<endl;
}
try{

OrderITem t(2,1,0,25.5,"pc1");
cout<<"FAIL:zero Quantity accepted"<<endl;

}catch(const invalid_argument&e){
cout<<"OK:"<<e.what()<<endl;
}
try{

OrderITem t(2,1,4,-25.5,"pc1");
cout<<"FAIL:negative price accepted"<<endl;

}catch(const invalid_argument&e){
cout<<"OK:"<<e.what()<<endl;
}
cout<<"///////////////////////////////////////////"<<endl;

OrderITem a(1,2,6,12.5,"lap");
OrderITem b(2,1,3,100.0,"Keyboard");
vector<OrderITem>items={a,b};
try{
    Order o(1,items,todayDate(),"placed");
    cout<<"Order ID: "<<o.getOrderID()<<endl;
    cout<<"Created: "<<o.getCreated()<<endl;
    cout<<"Status: "<<o.getstatus()<<endl;
  cout<<"Items: "<<o.getitemsorder().size()<<endl;
  cout<<"Total: "<<o.getTotalamount()<<endl;
}
catch(const exception&o){
cout<<"UNEXPECTED ERROR:"<<o.what()<<endl;
}
try{
  Order o(0,items,todayDate(),"placed");
cout<<"FAIL:zero ID accepted"<<endl;

}
catch(const invalid_argument&o){
cout<<"OK:"<<o.what()<<endl;

}
vector<OrderITem>empty;
try{
  Order o(1,empty,todayDate(),"placed");
cout<<"FAIL:empty order accepted"<<endl;

}
catch(const invalid_argument&o){
cout<<"OK:"<<o.what()<<endl;

}

cout<<"///////////////////////////////////////////"<<endl;
catalog shop;
shop.addProduct(Product(1,"Labtop","HP",2500,5,"15 inch"));
shop.addProduct(Product(2,"Mouse","Dell",200,4,"wirless"));
shop.addProduct(Product(3,"cable","Z",3400,8,"wied"));
shop.addProduct(Product(6,"lap","Appale",1000,9,"wirless"));
Cart cart1;
cart1.addproduct(1,4);
cart1.addproduct(3,8);
cart1.addproduct(6,3);
cart1.addproduct(2,2);
Filerepository repo("products.txt","order.txt","orderItem.txt");
Checkoutservice service(repo.getNextID(),1);
try{
Order o=service.checkout(cart1,shop,todayDate());
cout<<"order "<<o.getOrderID()<<"  "<<"Total= "<<o.getTotalamount()<<endl;
cout<<"Stock "<<shop.findID(1)->getStock()<<endl;
cout<<"Items: "<<o.getitemsorder()[0].getPrice()<<endl;
cout<<"X "<<o.getitemsorder()[0].getQuantity()<<endl;

if(repo.saveOrder(o)){
    cout<<"Order Save"<<endl;
}
else{
    cout<<"Order not Save"<<endl;
}

vector<Order>loadorder=repo.LoadingOrder();
for(int i=0;i<loadorder.size();i++){
    cout<<"Order: "<<loadorder[i].getOrderID()<<"/"<<loadorder[i].getCreated()<<"/"<<loadorder[i].getstatus()<<endl;
}
}
catch(const exception&e){
cout<<"Failed! "<<e.what()<<endl;}


catalog emptyShow;
if(emptyShow.findID(1)==nullptr){
    cout<<"T 04: null as expected"<<endl;//لو ببحث في كتالوج فاضي
}
catalog oneshop;
oneshop.addProduct(Product(1,"Labtop","HP",25000,5,"15 inch"));
cout<<"T 05: "<<oneshop.findID(1)->getID()<<"/";//لو المنتج موجود
cout<<(oneshop.findID(2)==nullptr?"null":"not null")<<endl;
Product*pp1=oneshop.findID(1);
Product*pp2=oneshop.findID(1);
cout<<"T 06: "<<pp1->getID()<<"   "<<pp2->getID()<<"   "<<"same= "<<(pp1==pp2)<<endl;
try{
Product t(0,"X","Z",10,2,"y");// لانه 0ID بيترفض ال
cout<<"T 10:accepted! "<<endl;

}
catch(const exception&e){
cout<<"T 10: "<<e.what()<<endl;
}
try{
Product t1(1,"V","Q",0,1,"C");//السعر مرفوض
cout<<"T 11:accepted! "<<endl;
}
catch(const exception&e){
cout<<"T 11: "<<e.what()<<endl;
}
Cart t2cart;
bool ok=t2cart.addproduct(1,-1);
cout<<"T 12:returend "<<ok<<endl;
cout<<"T 12:size= "<<t2cart.getItems().size()<<endl;
catalog shop8;
shop8.addProduct(Product(1,"Labtop","HP",25000,5,"15 inch"));
Cart c8;
c8.addproduct(1,5);
Checkoutservice s8(100,1);
try{
Order o8=s8.checkout(c8,shop8,todayDate());
cout<<"T08:Total= "<<o8.getTotalamount()<<"   " <<"Stock= "<<shop8.findID(1)->getStock()<<endl;
}
catch(const exception&e){
    cout<<"T08: "<<e.what()<<endl;}

    catalog shop9;
    cout<<"BEFORE shop9"<<"  ";
    cout<<"After catalog"<<endl;

    shop9.addProduct(Product(2,"Mouse","Dell",200,1,"wirless"));
     cout<<"After Addproduct"<<endl;
     cout<<"T09: Stock= "<<shop9.findID(2)->setStock(0)<<endl;
    Cart c9;
    c9.addproduct(2,1);//المخزون اقل من الكميه
    cout<<"T09: size= "<<c9.getItems().size()<<endl;
    cout<<"T09: Stock= "<<shop9.findID(2)->getStock()<<endl;

    Checkoutservice s9(150,1);
    try{
    Order o9=s9.checkout(c9,shop9,todayDate());
    cout<<"T09: eccepted!"<<endl;
    }
catch(const exception&e){
    cout<<"T09:rejected "<<e.what()<<endl;}
 catalog shop13;
 Cart c13;
    c13.addproduct(99,1);
    Checkoutservice s13(250,1);
    try{
    Order o13=s13.checkout(c13,shop13,todayDate());
    cout<<"T13: eccepted!"<<endl;
    }
catch(const exception&e){
    cout<<"T013: "<<e.what()<<endl;}

catalog shop7;
    shop7.addProduct(Product(1,"Labtop","HP",25000,5,"15 inch"));
     cout<<"After Addproduct"<<"    ";
    Cart c7;
    cout<<"T07: before "<<shop7.findID(1)->getStock()<<endl;
    Checkoutservice s7(50,1);
    try{
   s7.checkout(c7,shop7,todayDate());
    cout<<"T07: eccepted!"<<endl;
    }
catch(const exception&e){
    cout<<"T07:rejected "<<e.what()<<endl;}

cout<<"T07: After "<<shop7.findID(1)->getStock()<<endl;

catalog shop18;
    shop18.addProduct(Product(1,"Labtop","HP",25000,5,"15 inch"));
    Cart c18;
     c18.addproduct(1,4);
    cout<<"T18: before "<<shop18.findID(1)->getStock()<<endl;
    Checkoutservice s18(200,1);
    try{
   s18.checkout(c18,shop18,todayDate());
    cout<<"T18: eccepted!"<<endl;
    }
catch(const exception&e){
    cout<<"T18:rejected "<<e.what()<<endl;}

cout<<"T18: After "<<shop18.findID(1)->getStock()<<endl;

catalog shop19;
    shop19.addProduct(Product(1,"Labtop","HP",25000,5,"15 inch"));
    Cart c19;
     c19.addproduct(1,99);
    cout<<"T19: before "<<shop19.findID(1)->getStock()<<endl;
    Checkoutservice s19(300,1);
    try{
   s19.checkout(c19,shop19,todayDate());
    cout<<"T19: eccepted!"<<endl;
    }
catch(const exception&e){
    cout<<"T19:rejected "<<e.what()<<endl;}

cout<<"T19: After "<<shop19.findID(1)->getStock()<<endl;






    return 0;
}
