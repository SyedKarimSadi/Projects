#include<iostream>
using namespace std;

class Node{
public:
    int id;
    string name;
    float price;
    int quantity;

    Node* left;
    Node* right;

    Node(int i,string n,float p,int q){
        id=i;
        name=n;
        price=p;
        quantity=q;
        left=NULL;
        right=NULL;
    }
};
class ProductBST{
private:
    Node* root;

    Node* insert(Node* current,int id,string name,float price,int quantity){
        if(current==NULL){
            return new Node(id,name,price,quantity);
        }

        if(id<current->id){
            current->left=insert(current->left,id,name,price,quantity);
        }
        else if(id>current->id){
            current->right=insert(current->right,id,name,price,quantity);
        }
        else{
            cout<<"Product ID Already Exists"<<endl;
        }

        return current;
    }
    Node* search(Node* current,int id){
        if(current==NULL || current->id==id){
            return current;
        }

        if(id<current->id){
            return search(current->left,id);
        }

        return search(current->right,id);
    }
    Node* findMin(Node* current){
        while(current!=NULL && current->left!=NULL){
            current=current->left;
        }

        return current;
    }
    Node* deleteProduct(Node* current,int id){
        if(current==NULL){
            return NULL;
        }
        if(id<current->id){
            current->left=deleteProduct(current->left,id);
        }
        else if(id>current->id){
            current->right=deleteProduct(current->right,id);
        }
        else{
            if(current->left==NULL){
                Node* temp=current->right;
                delete current;
                return temp;
            }
            if(current->right==NULL){
                Node* temp=current->left;
                delete current;
                return temp;
            }
            Node* temp=findMin(current->right);

            current->id=temp->id;
            current->name=temp->name;
            current->price=temp->price;
            current->quantity=temp->quantity;

            current->right=deleteProduct(current->right,temp->id);
        }
        return current;
    }
    void display(Node* current){
        if(current==NULL){
            return;
        }

        display(current->left);

        cout<<"ID: "<<current->id
            <<" | Name: "<<current->name
            <<" | Price: "<<current->price
            <<" | Stock: "<<current->quantity<<endl;

        display(current->right);
    }
    void updatePrice(Node* current,int id,float newPrice){
        if(current==NULL){
            cout<<"Product Not Found"<<endl;
            return;
        }
        if(id<current->id){
            updatePrice(current->left,id,newPrice);
        }
        else if(id>current->id){
            updatePrice(current->right,id,newPrice);
        }
        else{
            current->price=newPrice;
            cout<<"Price Updated Successfully"<<endl;
        }
    }

    int countProducts(Node* current){
        if(current==NULL){
            return 0;
        }

        return 1+countProducts(current->left)
                +countProducts(current->right);
    }
    void displayRange(Node* current,int low,int high){
        if(current==NULL){
            return;
        }
        if(current->id>low){
            displayRange(current->left,low,high);
        }

        if(current->id>=low && current->id<=high){
            cout<<"ID: "<<current->id
                <<" | Name: "<<current->name
                <<" | Price: "<<current->price
                <<" | Stock: "<<current->quantity<<endl;
        }
        if(current->id<high){
            displayRange(current->right,low,high);
        }
    }
public:
    ProductBST(){
        root=NULL;
    }
    void addProduct(int id,string name,float price,int quantity){
        if(id<=0 || price<0 || quantity<0){
            cout<<"Invalid Product Details"<<endl;
            return;
        }
        if(search(root,id)!=NULL){
            cout<<"Product ID Already Exists"<<endl;
            return;
        }        root=insert(root,id,name,price,quantity);
        cout<<"Product Added Successfully"<<endl;
    }
    void searchProduct(int id){
        Node* result=search(root,id);

        if(result==NULL){
            cout<<"Product Not Found"<<endl;
        }
        else{
            cout<<"\nProduct Found"<<endl;
            cout<<"ID: "<<result->id<<endl;
            cout<<"Name: "<<result->name<<endl;
            cout<<"Price: "<<result->price<<endl;
            cout<<"Quantity: "<<result->quantity<<endl;
        }
    }
    void removeProduct(int id){
        if(search(root,id)==NULL){
            cout<<"Product Not Found"<<endl;
            return;
        }

        root=deleteProduct(root,id);
        cout<<"Product Deleted Successfully"<<endl;
    }
    void changePrice(int id,float price){
        if(price<0){
            cout<<"Invalid Price"<<endl;
            return;
        }

        updatePrice(root,id,price);
    }
    void displayAll(){
        if(root==NULL){
            cout<<"No Products Available"<<endl;
            return;
        }

        cout<<"\n--- PRODUCT INVENTORY ---"<<endl;
        display(root);
    }
    void showMinimum(){
        Node* temp=findMin(root);

        if(temp==NULL){
            cout<<"No Products Available"<<endl;
            return;
        }

        cout<<"Lowest Product ID: "<<temp->id
            <<" ("<<temp->name<<")"<<endl;
    }
    void showMaximum(){
        if(root==NULL){
            cout<<"No Products Available"<<endl;
            return;
        }

        Node* temp=root;

        while(temp->right!=NULL){
            temp=temp->right;
        }

        cout<<"Highest Product ID: "<<temp->id
            <<" ("<<temp->name<<")"<<endl;
    }
    void totalProducts(){
        cout<<"Total Products: "<<countProducts(root)<<endl;
    }
    void productsInRange(int low,int high){
        if(root==NULL){
            cout<<"No Products Available"<<endl;
            return;
        }

        if(low>high){
            cout<<"Invalid Range"<<endl;
            return;
        }

        cout<<"\n--- PRODUCTS IN RANGE ---"<<endl;
        displayRange(root,low,high);
    }
};
int main(){
    ProductBST store;

    int choice,id,quantity,low,high;
    string name;
    float price;

    do{
        cout<<"\n===== E-COMMERCE PRODUCT MANAGEMENT ====="<<endl;
        cout<<"1. Add Product"<<endl;
        cout<<"2. Search Product"<<endl;
        cout<<"3. Delete Product"<<endl;
        cout<<"4. Update Product Price"<<endl;
        cout<<"5. Display All Products"<<endl;
        cout<<"6. Lowest Product ID"<<endl;
        cout<<"7. Highest Product ID"<<endl;
        cout<<"8. Total Products"<<endl;
        cout<<"9. Search Products By ID Range"<<endl;
        cout<<"10. Exit"<<endl;
        cout<<"=============================================="<<endl;

        cout<<"Enter Choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                cout<<"Enter Product ID: ";
                cin>>id;

                cout<<"Enter Product Name: ";
                cin>>name;

                cout<<"Enter Price: ";
                cin>>price;

                cout<<"Enter Quantity: ";
                cin>>quantity;

                store.addProduct(id,name,price,quantity);
                break;

            case 2:
                cout<<"Enter Product ID: ";
                cin>>id;
                store.searchProduct(id);
                break;

            case 3:
                cout<<"Enter Product ID: ";
                cin>>id;
                store.removeProduct(id);
                break;

            case 4:
                cout<<"Enter Product ID: ";
                cin>>id;

                cout<<"Enter New Price: ";
                cin>>price;

                store.changePrice(id,price);
                break;

            case 5:
                store.displayAll();
                break;

            case 6:
                store.showMinimum();
                break;

            case 7:
                store.showMaximum();
                break;

            case 8:
                store.totalProducts();
                break;

            case 9:
                cout<<"Enter Starting ID: ";
                cin>>low;

                cout<<"Enter Ending ID: ";
                cin>>high;

                store.productsInRange(low,high);
                break;

            case 10:
                cout<<"Exiting System..."<<endl;
                break;

            default:
                cout<<"Invalid Choice"<<endl;
        }

    }while(choice!=10);

    return 0;
}
