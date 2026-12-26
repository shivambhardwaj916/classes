#include <iostream>
using namespace std;

// STACK'S IMPLEMENTATION VIA LINKED LIST

class Node{ // user-defined data type

public:

    int val;
    Node* next;
    Node(int val){
        this->val=val;
        next=NULL;
    }
};

class Stack{ // user-defined data structure

private: // can only be accessed/modified within the class, not in main.

    Node* head;
    int length;

public:

    Stack(){ // constructor
        head=NULL;
        length=0;
    }
    void push(int val){ // same as insertAtHead();
        Node* n= new Node(val);
        n->next=head;
        head=n;
        length++;
    } // TC=O(1).
    void pop(){ // same as deleteAtHead();
        if(length==0){
            cout<<"stack is already empty!"<<endl;
            return;
        }
        Node* oldHead=head; // storing old head's address
        head=head->next; // head updated
        delete oldHead; // memory released
        oldHead=NULL; // good practice
        length--;
    } // TC=O(1).
    int top(){ // only access top element(can't modify it!)
        if(length==0){
            cout<<"stack is empty, returned -1!"<<endl;
            return -1;
        }
        else return head->val;
    } // TC=O(1).
    int size(){
        return length;
    } // TC=O(1).
    bool empty(){
        return length ? false : true; // length=0; condtion is false else true.
    } // TC=O(1).
    void display(){
        if(length==0){
            cout<<"stack is empty, nothing to display!"<<endl;
            return;
        }
        Node* temp=head;
        while(temp){
            cout<<temp->val<<" ";
            temp=temp->next;
        }
        cout<<endl;
    }
};

int main(){
     
    Stack st;
    st.push(10);
    st.push(20);
    st.push(30);
    st.push(40);
    st.push(50);
    while(st.size()>0){
        cout<<st.top()<<" ";
        st.pop();
    }
    cout<<endl;
    st.pop();
    cout<<"element at top: "<<st.top()<<endl;
    cout<<"stack is empty: "<<st.empty()<<endl;
    st.display();
    st.push(50);
    st.push(30);
    st.push(10);
    st.display();


   
    
}
