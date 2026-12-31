#include<iostream>
using namespace std;

// NOTE: deque stands for Doubly Ended Queue, it can be...
//       implemented via Doubly Linked List. Hence, it's ...
//       capacity is truly unlimited. 

class Node{ // user-defined datatype

public:

    Node* prev;
    Node* next;
    int val;

    Node(int val){ // parameterized constructor
        this->val=val;
        prev=next=NULL;
    }

};

class Deque{ // user-defined data structure

private:

    Node* head;
    Node* tail;
    int length;

public:

    Deque(){ // constructor
        head=tail=NULL;
        length=0;
    }
    ~Deque(){ // custom destructor, TC=O(n).
        while(not empty()) pop_front(); // heap memory released manually! 
    }
    void push_back(int val){ // TC=O(1), same as insertAtTail() of DLL class.
        Node* n= new Node(val);
        if(empty()) head=tail=n;
        else{
            tail->next=n;
            n->prev=tail;
            tail=tail->next;
        }
        length++;
    }
    void push_front(int val){ // TC=O(1), same as insertAtHead() of DLL class.
        Node* n= new Node(val);
        if(empty()) head=tail=n;
        else{
            n->next=head;
            head->prev=n;
            head=head->prev;
        }
        length++;
    }
    void pop_front(){ // TC=O(1), same as deleteAtHead() of DLL class.
        if(empty()){ // deque underflow condition!
            cout<<"deque is already empty!"<<endl;
            return;
        } 
        if(length==1){
            delete head; // heap memory free(manually)!
            head=tail=NULL;
        }
        else{
            head=head->next; 
            delete head->prev; // releasing heap memory of old head(manually)!
            head->prev=NULL;
        }
        length--;      
    }
    void pop_back(){ // TC=O(1), same as deleteAtTail() of DLL class.
        if(empty()){ // deque underflow condition!
            cout<<"deque is already empty!"<<endl;
            return;
        } 
        if(length==1){
            delete tail; // heap memory free(manually)!
            tail=head=NULL;
        }
        else{
            tail=tail->prev; 
            delete tail->next; // releasing heap memory of old head(manually)!
            tail->next=NULL;
        }
        length--;      
    }
    int front(){ // TC=O(1).
        if(empty()){
            cout<<"deque is empty, -1 is returned!"<<endl;
            return -1;
        }
        return head->val;
    }
    int back(){ // TC=O(1).
        if(empty()){
            cout<<"deque is empty, -1 is returned!"<<endl;
            return -1;
        }
        return tail->val;
    }
    int size(){ // TC=O(1).
        return length;
    }
    bool empty(){ // TC=O(1).
        return length==0;
    }
    void display(){ // TC=O(n).
        if(empty()) cout<<"deque is empty, nothing to display!";
        else{
            Node* temp=head;
            while(temp){
                cout<<temp->val<<" ";
                temp=temp->next;
            }
        }
        cout<<endl;  
    }
    void displayReverse(){ // TC=O(n).
        if(empty()) cout<<"deque is empty, nothing to display!";
        else{
            Node* temp=tail;
            while(temp){
                cout<<temp->val<<" ";
                temp=temp->prev;
            }
        }
        cout<<endl;  
    }

};

int main(){

    Deque dq;
    dq.pop_front(); // pop_front when dq is empty
    dq.pop_back(); // pop_back when dq is empty
    cout<<"element at front:"<<dq.front()<<endl; // get front in empty dq
    cout<<"element at back:"<<dq.back()<<endl; // get back in empty dq
    dq.display(); // displaying an empty dq
    dq.displayReverse(); // displaying an empty dq in reverse
    cout<<"Deque is empty:"<<dq.empty()<<endl;
    cout<<endl;

    dq.push_front(5); // 5
    dq.push_front(3); // 3 5
    dq.push_front(2); // 2 3 5
    dq.push_back(7); // 2 3 5 7
    dq.push_back(11); // 2 3 5 7 11
    dq.display();
    dq.displayReverse(); // display in reverse
    cout<<"size: "<<dq.size()<<endl;
    cout<<endl;

    dq.display();
    dq.pop_back(); // 2 3 4 7
    dq.pop_front(); // 3 5 7
    dq.display(); // after popping out 2 elements
    cout<<"at front: "<<dq.front()<<" | at back: "<<dq.back()<<endl;
    cout<<"size: "<<dq.size()<<endl;
    cout<<"Deque is empty: "<<dq.empty()<<endl;
    cout<<endl;

    dq.push_back(13); // 3 5 7 13
    dq.push_front(17); // 17 3 5 7 13
    dq.push_front(19); // 19 17 3 5 7 13
    dq.display(); // after pushing 3 more elements
    dq.displayReverse(); // display in reverse 


}

