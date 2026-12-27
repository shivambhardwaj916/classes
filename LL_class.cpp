#include <iostream>
using namespace std;

class Node{ // user defined data type

public:

    int val;
    Node* next;
    Node(int val){
        this->val=val;
        next=nullptr; 
    }
};

class LinkedList{ // user defined data structure

private: // accessible in class only, not in main etc.(encapsulation)!

    Node* head;
    Node* tail;
    int length;

public: // accessible everywhere, in main also!

    LinkedList(){ // constructor
        head=tail=NULL;
        length=0;
    }
    ~LinkedList(){ // custom destructor(TC=O(n))
        while(head!=NULL) deleteAtHead(); // heap memory clean-up(manually)
    }
    int size(){
        return length;
    }
    void display(){ // TC=O(n) and AS=O(1); 
        if(length==0){
            cout<<"List is Empty!"<<endl;
            return;
        }
        Node* temp=head; // actual head change naa ho isiliye we used temp!
        while(temp!= NULL){
            cout<<temp->val<<" ";
            temp=temp->next;
        }
        cout<<endl;
    }
    void insertAtHead(int val){ // TC=AS=O(1); 
        Node* n= new Node(val);
        if(length==0) head=tail=n;
        else{
            n->next=head;
            head=n;
        }
        length++;
    }
    void insertAtTail(int val){ // TC=AS=O(1);
        Node* n= new Node(val);
        if(length==0) head=tail=n;
        else{
            tail->next=n;
            tail=n;
        }
        length++;
    }
    void deleteAtHead(){ // TC=AS=O(1);
        if(length==0){
            cout<<"List is Already Empty!"<<endl;
            return;
        }
        Node* toBeDeleted= head; // keeping old head's address!
        head= head->next; 
        delete toBeDeleted; // released heap memory(manually)!
        toBeDeleted=NULL; // good practice!
        length--;
        if(length==0) tail=NULL;
    }
    int get(int idx){ // TC=O(n);
        if(idx<0 || idx>=length){ // invalid index
            cout<<"Index Out of Bound!"<<endl;
            return -1;
        }
        Node* target= head;
        for(int i=1; i<=idx; i++) target=target->next;
        return target->val;
    }
    void set(int idx, int val){ // TC=O(n);
        if(idx<0 || idx>=length){ // invalid index
            cout<<"Index Out of Bound!"<<endl;
            return;
        }
        Node* target= head;
        for(int i=1; i<=idx; i++) target=target->next;
        target->val=val;
    }
    void insert(int idx,int val){ // TC=O(n) for middle cases;
        if(idx<0 || idx>length){ // invalid index
            cout<<"Index Out of Bound!"<<endl;
            return;
        }
        if(idx==0){ // insert at head
            insertAtHead(val);
            return;
        }
        if(idx==length){ // insert at tail
            insertAtTail(val);
            return;
        }
        // for middle cases
        Node* n= new Node(val);
        Node* target= head;
        for(int i=1; i<=idx-1; i++) target=target->next;
        n->next=target->next;
        target->next=n;
        length++;
    }
    void deleteNode(int idx){ // TC=O(n);
        if(idx<0 || idx>=length){ // invalid index
            cout<<"Index Out of Bound!"<<endl;
            return;
        }
        if(idx==0){ // delete at head
            deleteAtHead();
            return;
        }
        // for middle cases
        Node* target= head;
        for(int i=1; i<=idx-1; i++) target=target->next;
        Node* toBeDeleted= target->next; // keeping that node's address!
        target->next=target->next->next; // magical line to delete a Node!
        if(idx==length-1) tail= target; // IMPORTANT(relocate the tail)!
        delete toBeDeleted; // released heap memory(manually)!
        toBeDeleted=NULL; // good practice!
        length--;
    }
};

int main(){
     
    LinkedList list;
    list.insertAtTail(10);
    list.insertAtTail(20);
    list.insertAtTail(30);
    list.display();

    list.insertAtHead(40);
    list.insertAtHead(50);
    list.display();

    list.deleteAtHead();
    list.display();

    cout<<"size: "<<list.size()<<endl;

    cout<<"at 2nd index: "<<list.get(2)<<endl;

    list.set(2,999);
    list.display();

    list.insert(3,100);
    list.display();
    
    list.deleteNode(3);
    list.display();

    list.deleteNode(3);
    list.display();

    list.deleteNode(2);
    list.display();

    list.deleteNode(1);
    list.display();

    list.deleteNode(0);
    list.display();

    list.deleteNode(0);
    list.display();

}
