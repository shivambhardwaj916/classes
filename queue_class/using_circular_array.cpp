#include<iostream>
#include<vector>
using namespace std;

// QUEUE'S IMPLEMENTAION VIA CIRCULAR ARRAY

// NOTE: 1. Advantage of Array implimentation:
//       -> saves space(only stores value, no next address)
//       2. Disadvantage of Array implimentation:
//       -> fixed size(LL implimentation has unlimited size).

class Queue{ // user-defined data structure

private: // can only be accessed/modified within the class, not outside the class!

    vector<int> arr; // using array/vector(circular).
    int f; // front track
    int b; // back track
    int length;
    
public:

    Queue(int capacity){ // parameterized constructor
        arr.resize(capacity); // giving vector a fixed size & capacity(as per user input).
        f=b=0;
        length=0;
    }
    void push(int val){ // TC=O(1).
        if(length==capacity()){ // queue overflow condition!
            cout<<"queue is already full!"<<endl;
            return;
        }
        if(b==arr.size()) b=0; // important to maintain the cycle!
        arr[b++]=val;
        length++;
    }
    void pop(){ // TC=O(1).
        if(empty()){ // queue underflow condition!
            cout<<"queue is already empty!"<<endl;
            return;
        }
        f++;
        length--;
        if(f==arr.size()) f=0; // important to maintain the cycle!
    }
    int front(){ // TC=O(1).
        if(empty()){
            cout<<"queue is empty, -1 returned!"<<endl;
            return -1;
        }
        return arr[f];
    }
    int back(){ // TC=O(1).
        if(empty()){
            cout<<"queue is empty, -1 returned!"<<endl;
            return -1;
        }
        if(b==0) return arr[arr.size()-1];
        else return arr[b-1];
    }
    int size(){ // TC=O(1).
        return length;
    }
    int capacity(){ // TC=O(1).
        return arr.size();
    }
    bool empty(){ // TC=O(1).
        return length==0;
    }
    void display(){ // TC=O(n).
        if(empty()) cout<<"queue is empty, nothing to display!";
        else if(f>=b){ // array is circular!
            for(int i=f; i<arr.size(); i++) cout<<arr[i]<<" ";
            for(int i=0; i<b; i++) cout<<arr[i]<<" ";
        }
        else for(int i=f; i<b; i++) cout<<arr[i]<<" "; // normal linear array!
        cout<<endl;
    }

};

int main(){

    Queue q(5);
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
    cout<<"size: "<<q.size()<<" | capacity: "<<q.capacity()<<endl;
    q.push(99); // pushing beyond capacity
    cout<<endl;

    q.display();
    q.pop();
    q.pop();
    q.pop();
    q.display(); // after popping out 3 elements
    cout<<"at front: "<<q.front()<<" | at back: "<<q.back()<<endl;
    cout<<"size: "<<q.size()<<" | capacity: "<<q.capacity()<<endl;
    cout<<"queue is empty: "<<q.empty()<<endl;
    cout<<endl;

    q.push(13);
    q.push(17);
    q.push(19);
    q.display(); // after pushing 3 more elements

}