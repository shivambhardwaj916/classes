#include<iostream>
using namespace std;

// QUEUE'S IMPLEMENTATION VIA LINKED LIST

// NOTE: 1. Advantage of LL implimentation:
//       -> can make truly unlimited size queue
//       2. Disadvantage of Array implimentation:
//       -> takes more space(stores value & next address also).

class Node{ // user-defined datatype

public:

    Node* next;
    int val;

    Node(int val){ // constructor
        this->val=val;
        next=NULL;
    }
};

class Queue{

private: // can only be accessed/modified within the class, not outside!

    Node* head;
    Node* tail;
    int length;

public:

    Queue(){ // constructor
        head=tail=NULL;
        length=0;
    }
    ~Queue(){ // custom destructor(TC=O(n))
        while(not empty()) pop(); // heap memory released(manually)
    }
    void push(int val){ // TC=O(1).
        Node* n= new Node(val); // truly unlimited queue capacity!
        if(empty()) head=tail=n;
        else{
            tail->next=n;
            tail=tail->next;
        } 
        length++;
    }
    void pop(){ // TC=O(1).
        if(empty()){ // queue underflow condition!
            cout<<"queue is already empty!"<<endl;
            return;
        }
        Node* oldHead=head;
        head=head->next;
        delete oldHead; // heap memory free(manually).
        oldHead=NULL; // good practice!
        length--;
        if(empty()) tail=NULL; // important edge case!   
    }
    int front(){ // TC=O(1).
        if(empty()){
            cout<<"queue is empty, -1 returned!"<<endl;
            return -1;
        }
        return head->val; 
    }
    int back(){ // TC=O(1).
        if(empty()){
            cout<<"queue is empty, -1 returned!"<<endl;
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
        if(empty()) cout<<"queue is empty, nothing to display!";
        else{
            Node* temp=head;
            while(temp){
                cout<<temp->val<<" ";
                temp=temp->next;
            }
        }
        cout<<endl;
    }  

};

int main(){

    Queue q;
    q.pop(); // pop when q is empty
    cout<<"element at front:"<<q.front()<<endl; // get front in empty q
    cout<<"element at back:"<<q.back()<<endl; // get back in empty q
    q.display(); // displaying an empty q
    cout<<"queue is empty:"<<q.empty()<<endl;
    cout<<endl;

    q.push(2);
    q.push(3);
    q.push(5);
    q.push(7);
    q.push(11);
    q.display();
    cout<<"size: "<<q.size()<<endl;
    cout<<endl;

    q.display();
    q.pop();
    q.pop();
    q.pop();
    q.display(); // after popping out 3 elements
    cout<<"at front: "<<q.front()<<" | at back: "<<q.back()<<endl;
    cout<<"size: "<<q.size()<<endl;
    cout<<"queue is empty: "<<q.empty()<<endl;
    cout<<endl;

    q.push(13);
    q.push(17);
    q.push(19);
    q.display(); // after pushing 3 more elements

}