#ifndef cart.h
#define cart.h
#include "CartItem.h"
#include<vector>
class Cart{
private:
vector<CartItem>items;
public:
bool addproduct(int IDproduct,int quant){
if(quant<1){
    return false;
}
for(int i=0;i<items.size();i++){
    if(items[i].getProductID()==IDproduct){
        return items[i].increasquantity(quant);
    }
}
items.push_back(CartItem(IDproduct,quant));
return true;


}

bool ISEmpty(){
return items.empty();
}

vector<CartItem>getItems(){
return items;

}
void Clear(){
items.clear();
}
bool UpdateItems(int ID,int qty){
if(qty<1){
    return false;
}
for(int i=0;i<items.size();i++){
if(items[i].getProductID()==ID){
        return items[i].setquantity(qty);

}
}
return false;
}
bool removeProduct(int ID){
for(int i=0;i<items.size();i++){
    if(items[i].getProductID()==ID){
       items.erase(items.begin()+i);
       return true;}

}

return false;
}














};




























#endif // cart
