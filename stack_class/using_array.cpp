#include<iostream>
#include<vector>
using namespace std;

// STACK'S IMPLEMENTATION VIA ARRAY

class Stack{ // user-defined data structure

private:

    vector<int> arr; // using array/vector.
    int length;

public:

    Stack(){
        length=0;
    }
    void push(int val){ // TC=O(1).
        arr.push_back(val); // truly unlimited stack capacity!
        length++;
    } 
    void pop(){ // TC=O(1).
        if(empty()){ // stack underflow condition!
            cout<<"stack is already empty!"<<endl;
            return;
        }
        arr.pop_back();
        length--; 
    } 
    int top(){ // TC=O(1).
        if(empty()){
            cout<<"stack is empty, returned -1!"<<endl;
            return -1;
        }
        return arr[length-1];
    } 
    int size(){ // TC=O(1).
        return length;
    } 
    bool empty(){ // TC=O(1).
        return length==0;
    } 
    void display(){ // TC=O(n).
        if(empty()){
            cout<<"stack is empty, nothing to display!"<<endl;
            return;
        }
        for(int elem : arr) cout<<elem<<" ";
        cout<<endl;
    }

};

int main(){

    Stack st;
    st.pop(); // pop when st is empty
    cout<<"element at top:"<<st.top()<<endl; // get top in empty st
    st.display(); // displaying an empty st
    cout<<"stack is empty:"<<st.empty()<<endl;
    cout<<endl;

    st.push(2);
    st.push(3);
    st.push(5);
    st.push(7);
    st.push(11);
    st.display();
    cout<<"stack's size: "<<st.size()<<endl;
    cout<<endl;

    st.display();
    st.pop();
    st.pop();
    st.pop();
    st.display(); // after popping out 3 elements
    cout<<"at top: "<<st.top()<<endl;
    cout<<"size: "<<st.size()<<endl;
    cout<<"stack is empty: "<<st.empty()<<endl;
    cout<<endl;

    st.push(13);
    st.push(17);
    st.push(19);
    st.display(); // after pushing 3 more elements

}