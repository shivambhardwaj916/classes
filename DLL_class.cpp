#include <iostream>
using namespace std;

class Node{ // user defined data type

public:

    int val;
    Node* next;
    Node* prev;
    Node(int val){
        this->val=val;
        next=prev=NULL; 
    }
};

class DoublyLinkedList{ // user defined data structure

private: // accessible in class only, not in main etc.(encapsulation)!

    Node* head;
    Node* tail;
    int length;

public: // accessible everywhere, in main also!

    DoublyLinkedList(){ // constructor
        head=tail=NULL;
        length=0;
    }

    ~DoublyLinkedList(){ // custom destructor(O(n))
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
        while(temp){ // same as (temp!= NULL)
            cout<<temp->val<<" ";
            temp=temp->next;
        }
        cout<<endl;
    } // NOTE: displayReverse(); id also done easily in DLL!

    void displayReverse(){ // TC=O(n) and AS=O(1); 
        if(length==0){
            cout<<"List is Empty!"<<endl;
            return;
        }
        Node* temp=tail; // actual head change naa ho isiliye we used temp!
        while(temp){ // same as (temp!= NULL)
            cout<<temp->val<<" ";
            temp=temp->prev;
        }
        cout<<endl;
    }

    void insertAtHead(int val){ // TC=AS=O(1); 
        Node* n= new Node(val);
        if(length==0) head=tail=n;
        else{
            n->next=head;
            head->prev=n; // extra line for Doubly!
            head=n;
        }
        length++;
    }

    void insertAtTail(int val){ // TC=AS=O(1);
        Node* n= new Node(val);
        if(length==0) head=tail=n;
        else{
            tail->next=n;
            n->prev=tail; // extra line for Doubly!
            tail=n;
        }
        length++;
    }

    void deleteAtHead(){ // TC=AS=O(1);
        if(length==0){
            cout<<"List is Already Empty!"<<endl;
            return;
        }
        else if(length==1){ // edge case!
            delete head;
            head=tail=NULL;
        }
        else{
            Node* toBeDeleted= head; // keeping old head's address!
            head= head->next; // head changed!
            head->prev=NULL; // extra line for Doubly!
            delete toBeDeleted; // released heap memory(manually)!
            toBeDeleted=NULL; // good practice!
        }
        length--;
    } // NOTE: deleteAtTail(); is also done easily in DLL!

    void deleteAtTail(){ // TC=AS=O(1);
        if(length==0){
            cout<<"List is Already Empty!"<<endl;
            return;
        }
        else if(length==1){ // edge case!
            delete tail;
            head=tail=NULL;
        }
        else{
            Node* toBeDeleted= tail; // keeping old tail's address!
            tail= tail->prev; // tail changed!
            tail->next=NULL;
            delete toBeDeleted; // released heap memory(manually)!
            toBeDeleted=NULL; // good practice!
        }
        length--;
    }

    int get(int idx){ // TC=O(n/2)=O(n);
        if(idx<0 || idx>=length){ // invalid index
            cout<<"Index Out of Bound!"<<endl;
            return -1;
        }
        Node* target=NULL;
        if(idx<length/2){
            target= head; // traverse via head
            for(int i=1; i<=idx; i++) target=target->next;
        }
        else{ // for efficient traversal in DLL!...
            target= tail; // traverse via tail!
            for(int i=length-2; i>=idx; i--) target=target->prev;
        }
        return target->val;
    }

    void set(int idx, int val){ // TC=O(n/2)=O(n);
        if(idx<0 || idx>=length){ // invalid index
            cout<<"Index Out of Bound!"<<endl;
            return;
        }
        Node* target=NULL;
        if(idx<length/2){
            target= head; // traverse via head
            for(int i=1; i<=idx; i++) target=target->next;
        }
        else{ // for efficient traversal in DLL!...
            target= tail; // traverse via tail!
            for(int i=length-2; i>=idx; i--) target=target->prev;
        }
        target->val=val;
    }

    void insert(int idx,int val){ // TC=O(n);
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
        // for middle cases, TC=O(n/2)=O(n).
        Node* n= new Node(val);
        Node* target= NULL;
        if(idx<length/2){ 
            target= head; // traverse via head
            for(int i=1; i<=idx-1; i++) target=target->next;
            n->prev=target; // extra line for doubly!
            n->next=target->next;
            target->next->prev=n; // extra line for doubly!
            target->next=n;
        }
        else{ // for efficient traversal in DLL!...
            target=tail; // traverse via tail!
            for(int i=length-2; i>=idx; i--) target=target->prev;
            n->prev=target->prev;
            n->next=target;
            target->prev->next=n;
            target->prev=n;
        }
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
        if(idx==length-1){ // delete at tail
            deleteAtTail();
            return;
        }
        // for middle cases, TC=O(n/2)=O(n).
        Node* toBeDeleted= NULL;
        // move toBeDeleted to the node to be deleted
        if(idx<length/2){
            toBeDeleted= head; // traverse via head
            for(int i=1; i<=idx; i++) toBeDeleted=toBeDeleted->next;
        }
        else{ // for efficient traversal in DLL!...
            toBeDeleted=tail; // traverse via tail!
            for(int i=length-2; i>=idx; i--) toBeDeleted=toBeDeleted->prev;
        }
        // stitch neighbors together
        toBeDeleted->prev->next=toBeDeleted->next;
        toBeDeleted->next->prev=toBeDeleted->prev;
        // free the memory
        delete toBeDeleted;
        toBeDeleted=NULL; // good practice!
        length--;
    }

};

int main(){
     
    DoublyLinkedList list;
    list.insertAtTail(10);
    list.insertAtTail(20);
    list.insertAtTail(30);
    list.display(); // 10 20 30

    list.insertAtHead(40);
    list.insertAtHead(50);
    list.display(); // 50 40 10 20 30

    list.deleteAtHead();
    list.display(); // 40 10 20 30 

    list.displayReverse(); // 30 20 10 40
    list.deleteAtTail(); 
    list.displayReverse(); // 20 10 40

    cout<<"size: "<<list.size()<<endl; // 3

    cout<<"at 2nd index: "<<list.get(2)<<endl; // 20

    list.set(2,999);
    list.display(); // 40 10 999

    list.insert(list.size(),100); 
    list.display(); // 40 10 999 100
    
    list.deleteNode(3); 
    list.display(); // 40 10 999

    list.deleteNode(3); // deleting with index out of range
    list.display();

    list.deleteNode(2);
    list.display(); // 40 10

    list.deleteNode(1);
    list.display(); // 40

    list.deleteNode(1); // deleting with index out of range
    list.display();

    list.insertAtTail(70); 
    list.display(); // 40 70

    list.deleteNode(list.size()-1);
    list.display(); // 40
    list.displayReverse(); // 40

    list.deleteNode(0); 
    list.display(); // displaying empty list

    list.deleteNode(0); // deleting node from empty list
    cout<<endl;

    list.insertAtTail(2);
    list.insertAtTail(3);
    list.insertAtTail(5);
    list.insertAtTail(7);
    list.insertAtTail(11);
    list.insertAtTail(13);
    list.display(); // 2 3 5 7 11 13

    list.insert(2,99); // insert at any idx(left)
    list.display(); // 2 3 99 5 7 11 13
    list.insert(5,-99); // insert at any idx(right)
    list.display(); // 2 3 99 5 7 -99 11 13
    cout<<endl;

    cout<<"at index 2:"<<list.get(2)<<endl; // 99
    cout<<"at index 5:"<<list.get(5)<<endl; // -99
    cout<<endl;

    list.set(2,100);
    list.set(5,-100);
    list.display(); // 2 3 100 5 7 -100 11 13
    
    list.deleteNode(2); // delete at any idx(left)
    list.display(); // 2 3 5 7 -100 11 13
    list.deleteNode(4); // delete at any idx(right)
    list.display(); // 2 3 5 7 11 13
    cout<<endl;

}
