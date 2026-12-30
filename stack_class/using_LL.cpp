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
    ~Stack(){ // custom destructor(TC=O(n))
        while(not empty()) pop(); // heap memory released(manually)
    }
    void push(int val){ // same as insertAtHead(), TC=O(1).
        Node* n= new Node(val); // truly unlimited stack capacity!
        n->next=head;
        head=n;
        length++;
    } 
    void pop(){ // same as deleteAtHead(), TC=O(1).
        if(empty()){ // stack underflow condition!
            cout<<"stack is already empty!"<<endl;
            return;
        }
        Node* oldHead=head; // storing old head's address
        head=head->next; // head updated
        delete oldHead; // memory released
        oldHead=NULL; // good practice
        length--;
    } 
    int top(){ // TC=O(1).
        if(empty()){
            cout<<"stack is empty, returned -1!"<<endl;
            return -1;
        }
        else return head->val;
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
