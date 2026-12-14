#ifndef Catalog_h
#define Catalog_h
#include<vector>
#include "product.h"

class catalog{
private:
    vector<Product>Products;
public:
bool addProduct(Product x){
for(int i=0;i<Products.size();i++){
    if(Products[i].getID()==x.getID())
        return false;//علشان  ما اضفش الحاجه مرتين
}
Products.push_back(x);
return true;

}
Product*findID(int id){//علشان ترجع العنوان الحقيقيٍ
for(int i=0;i<Products.size();i++){
    if(Products[i].getID()==id)
        return &Products[i];
}
 return nullptr;
}

bool deactiveProduct(int id){
Product*b=findID(id);
if(b==nullptr){
    return false;
}
 b->setActive(false);
 return true;

}
vector<Product>getactiveProduct(){//يخزن حالات المنتجات
vector<Product>result;//لتخزين المنتجات المتاحه فقط للعرض
for(int i=0;i<Products.size();i++){
    if(Products[i].getIsactive())
        result.push_back(Products[i]);
}
 return result;




}

  vector<Product>getAllProduct(){
  return Products;}











};




















#endif // Catalog_h
