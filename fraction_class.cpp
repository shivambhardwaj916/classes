#include<iostream>
using namespace std;

class Fraction{

private: // these attributes and functions can only be accessed in this class not in the main function.

    int Nr;
    int Dr;
    void simplify(){
        int hcf=gcd(Nr,Dr);
        Nr/=hcf;
        Dr/=hcf;
    }
    int gcd(int p, int q){
        if(p%q==0) return q; // base-case
        else return gcd(q,p%q); // recursion call
    }
// NOTE: In a class it is not necessary that if a function(a) is being used inside...
//       another function(b) then (a) must be defined before/above (b). class ke functions...
//       kabhi bhi kahin bhi define kar kar sakte hain without thinking of order or...
//       any rule(jo abhi bataya) that we use for normal/general functions. 

public: // these functions can be accessed anywhere in the code(class, main or globally)

    Fraction(int Nr,int Dr){ // parameterised constructor
        this->Nr=Nr;
        this->Dr=Dr;
        simplify();
    }
    void print(){
        cout<<Nr<<"/"<<Dr<<endl;
    }
    void add(Fraction &f){ // a/b + c/d = (ad+bc)/bd
        Nr= (Nr*f.Dr)+(Dr*f.Nr);
        Dr=Dr*f.Dr;
        simplify();
    }
    void subtract(Fraction &f){ // a/b - c/d = (ad-bc)/bd
        Nr= (Nr*f.Dr)-(Dr*f.Nr);
        Dr=Dr*f.Dr;
        simplify();
    }
    void multiply(Fraction &f){ // a/b * c/d = ac/bd
        Nr= Nr*f.Nr;
        Dr=Dr*f.Dr;
        simplify();
    }
    void divide(Fraction &f){ // a/b / c/d = ad/bc
        Nr= Nr*f.Dr;
        Dr=Dr*f.Nr;
        simplify();
    }
};
// NOTE: taking the fraction in parameter by reference(&) to avoid...
//       creation of a copy as long as the function's body is not...
//       intended to change the fraction passed as argument.

// NOTE: hum aise functions bhi bana sakte the(inside or outside the class) that will...
//       return a fraction which is the add/subtract/multiply/divide of two fractions...
//       that are passed as arguments in the function.

int main(){
    
    Fraction f1(3,9);
    Fraction f2(9,3);
    Fraction f3(4,6);
    Fraction f4(6,24);
    Fraction f5(8,2);

    f1.print();
    f1.add(f2);
    f1.print();
    cout<<endl;

    f2.print();
    f2.subtract(f3);
    f2.print();
    cout<<endl;

    f3.print();
    f3.multiply(f4);
    f3.print();
    cout<<endl;

    f4.print();
    f4.divide(f5);
    f4.print();

}