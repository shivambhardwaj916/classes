#include <iostream>
using namespace std;

class Vector{ // user defined data structure using class

private:

    int Size; // kitne elements hain Vector me
    int Capacity; // Vector me total kitne elements aa sakte hain
    int* arr; // pointer pointing to dynamically allocated array(in heap memory)

public:
    
    Vector(int initial_capacity,int default_value){
        Size=Capacity=initial_capacity; // yes we can do just like this in one line!
        arr= new int[initial_capacity];
        for(int i=0; i<initial_capacity; i++) arr[i]=default_value;
    }
    ~Vector(){ // custom destructor(TC=O(n))
        delete[] arr; // memory release(manually)
        arr=NULL; // good practice!
    }
    void display(){ // print complete Vector
        cout<<"elems: ";
        for(int i=0; i<Size; i++) cout<<arr[i]<<" ";
        cout<<endl;
    }
    int get(int index){ // returns element at given index
        if(index<0 || index>=Size){
            cout<<"Error: Index Out Of Bound!"<<endl;
            return -1;
        } 
        else return arr[index]; 
    }
    void set(int index,int new_value){ // update the value at given index
        if(index<0 || index>=Size){
            cout<<"Error: Index Out Of Bound!"<<endl;
            return;
        }  
        else arr[index]= new_value;
    }
    int size(){ // getter() function for Size i.e. a private member
        return Size;
    }
    int capacity(){ // getter() function for Capacity i.e. a private member 
        return Capacity;
    }
    void showSizeCapacity(){
        cout<<"size: "<<Size<<" | capacity: "<<Capacity<<" ; ";
    }
    void pop_back(){
        if(Size==0){
            cout<<"Error: Vector Is Already Empty!"<<endl;
            return;
        }
        Size--;
    }
    void push_back(int value){ 
        if(Size==Capacity){ // when array is full
            Capacity*=2; // double the capacity
            int* temp= new int[Capacity]; // new dynamic array of double capacity
            for(int i=0; i<Size; i++) temp[i]=arr[i]; // copy-pasting!
            delete[] arr; // released the dynamically allocated memory(heap) where arr was pointing to.
            arr=temp; // pointing pointer arr to the same address where temp is pointing in the heap memory.
        }   
        arr[Size++]=value;
    }
};

int main(){

    Vector v(2,0); // just like vector<int> v(2,0).
    v.display();

    v.pop_back();
    v.showSizeCapacity();
    v.display();

    v.set(0,13);
    v.display();

    v.push_back(9);
    v.showSizeCapacity();
    v.display();

    v.push_back(27);
    v.showSizeCapacity();
    v.display();

}
