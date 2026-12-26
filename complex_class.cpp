#include<iostream>
#include<cmath>
using namespace std;

class Complex{

public:

    double real;
    double imag;
    Complex(double real, double imag){ // parameterised constructor
        this->real=real;
        this->imag=imag;
    }
    Complex(){ // default constructor

    }
    void print(){
        if(imag>0){
            cout<<real<<" + "<<imag<<"i"<<endl;
        }
        else if(imag<0){
            cout<<real<<" - "<<-imag<<"i"<<endl;
        }
        else{
            cout<<real<<endl;
        }   
    }
    void add(Complex &c){
        real=real+c.real;
        imag=imag+c.imag;
    }
    void subtract(Complex &c){
        real=real-c.real;
        imag=imag-c.imag;
    }
    void scalar(double k){ // k(a+ib)=ka+i(kb)
        real*=k;
        imag*=k;
    }
    void multiply(Complex &c){ // (a+ib)*(c+id)=(ac-bd)+(ad+bc)i
        double old_real=real; // creating a copy of origial/old real
        real=(real*c.real)-(imag*c.imag); // real got updated!
        imag=(old_real*c.imag)+(imag*c.real);
    }
    void divide(Complex &c){ // (a+ib)/(c+id)=(a+ib)*(c-id)/(c^2+d^2)
        double modcsq=pow(c.modulus(),2);
        Complex cConjunit=c.conjugate(); // took conjugate of c
        cConjunit.scalar(1/modcsq); // (c-id)/(c^2+d^2)
        multiply(cConjunit); // now did (a+ib)*[(c-id)/(c^2+d^2)]
    }
    Complex conjugate(){ // return conjugate of a complex number
        Complex cj(real,-imag);
        return cj; // original complex number remains same!
    }
    double modulus(){ // return |a+ib|=(a^2+b^2)^0.5
        return pow((real*real)+(imag*imag),0.5);
    }
};
// NOTE: In a class it is not necessary that if a function(a) is being used inside...
//       another function(b) then (a) must be defined before/above (b). class ke functions...
//       kabhi bhi kahin bhi define kar kar sakte hain without thinking of order or...
//       any rule(jo abhi bataya) that we use for normal/general functions.

// NOTE: we are taking the complex number by reference(&) in parameter...
//       so that no extra copy of it is created. Don't take it ...
//       by reference in case the function is using some function...
//       which can change/alter the complex number passed as argument. 
int main(){

    Complex c1(3,-5);
    Complex c2(9,3);
    Complex c3(-4,2);
    Complex c4(3,4);
    Complex c5(2,-5);

    c1.print();
    c1.add(c2);
    c1.print();
    cout<<endl;

    c2.print();
    c2.subtract(c3);
    c2.print();
    cout<<endl;

    c3.print();
    c3.multiply(c4);
    c3.print();
    cout<<endl;

    c4.print();
    c4.divide(c5);
    c4.print();
    cout<<endl;

    c4.scalar(100);
    cout<<"c4=100*c4: ";
    c4.print();
    cout<<endl;

    cout<<"c5 is: ";
    c5.print();
    cout<<"mod of c5: "<<c5.modulus()<<endl;
    cout<<endl;

    Complex c6=c5.conjugate();
    cout<<"c6 is conjugate of c5: ";
    c6.print();
    cout<<"c5 is still: ";
    c5.print();

}