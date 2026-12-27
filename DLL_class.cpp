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
    ~DoublyLinkedList(){ // custom destructor(TC=O(n))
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
    int get(int idx){ // TC=O(n);
        if(idx<0 || idx>=length){ // invalid index
            cout<<"Index Out of Bound!"<<endl;
            return -1;
        }
        Node* target= head; // traverse via head
        for(int i=1; i<=idx; i++) target=target->next;
        return target->val;
    } // NOTE: we can also traverse via tail in DLL!
    void set(int idx, int val){ // TC=O(n);
        if(idx<0 || idx>=length){ // invalid index
            cout<<"Index Out of Bound!"<<endl;
            return;
        }
        Node* target= tail; // traverse via tail
        for(int i=length-1; i>idx; i--) target=target->prev;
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
        Node* target= head; // traverse via head
        for(int i=1; i<=idx-1; i++) target=target->next;
        n->next=target->next;
        n->prev=target; // extra line for doubly!
        target->next->prev=n; // extra line for doubly!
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
        if(idx==length-1){ // delete at tail
            deleteAtTail();
            return;
        }
        // for middle cases
        Node* target= head; // traverse via head
        for(int i=1; i<=idx; i++) target=target->next; 
        // stitch neighbors together
        target->prev->next=target->next;
        target->next->prev=target->prev;
        // free the memory
        delete target;
        target=NULL; // good practice!
        length--;
    }
};

int main(){
     
    DoublyLinkedList list;
    list.insertAtTail(10);
    list.insertAtTail(20);
    list.insertAtTail(30);
    list.display();

    list.insertAtHead(40);
    list.insertAtHead(50);
    list.display();

    list.deleteAtHead();
    list.display();

    list.displayReverse();
    list.deleteAtTail();
    list.displayReverse();

    cout<<"size: "<<list.size()<<endl;

    cout<<"at 2nd index: "<<list.get(2)<<endl;

    list.set(2,999);
    list.display();

    list.insert(list.size(),100);
    list.display();
    
    list.deleteNode(3);
    list.display();

    list.deleteNode(3);
    list.display();

    list.deleteNode(2);
    list.display();

    list.deleteNode(1);
    list.display();

    list.deleteNode(1);
    list.display();

    list.insertAtTail(70);
    list.display();

    list.deleteNode(list.size()-1);
    list.display();
    list.displayReverse();

    list.deleteNode(0);
    list.display();

    list.deleteNode(0);


}
