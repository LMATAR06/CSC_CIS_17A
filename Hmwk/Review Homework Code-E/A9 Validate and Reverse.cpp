/* 
 * File:   main.cpp
 * Author: YOUR NAME HERE
 * Created on DATE AND TIME HERE
 * Purpose:  Input something, output it reversed with some modifications
 * Note:Range should be 5 digits, 321 = 00321 reverse = 12300 before subtraction
 *      12300 - 999 = 11301 after subtraction
 *      12300 = 00321 = 321 after reversal and no subtraction
 */

//System Libraries Here
#include <iostream>
#include <cstring> 
using namespace std;

bool  inRange(const char [],unsigned short &);
bool  reverse(unsigned short,signed short &);
short subtrct(signed short,int);
//Program Execution Begins Here
int main(int argc, char** argv) {
    //Declare all Variables Here
    const int SIZE=80;    
    char  digits[SIZE];   
    unsigned short unShort;
    short snShort;         
    
    //Input or initialize values Here
    cout<<"Reverse a number and subtract if possible."<<endl;
    cout<<"Input a number in the range of an unsigned short"<<endl;
    cin>>digits;
    
    //Test if it is in the Range of an unsigned short
    if(!inRange(digits,unShort)){
        cout<<"No Conversion Possible"<<endl;
        return 0;
    }
    
    //Reverse and see if it falls in the range of an signed short
    if(!reverse(unShort,snShort)){
        cout<<"No Conversion Possible"<<endl;
        return 0;
    }
    
    //Now subtract if the result is not negative else don't subtract
    snShort=subtrct(snShort,999);
    
    //Output the result
    cout<<snShort<<endl;
    
    //Exit
    return 0;
}
 

bool inRange(const char digits[], unsigned short &unShort) {
    int len = strlen(digits);
 
    // Must have at least one character
    if (len == 0) return false;
 
    // Every character must be a digit ('0' through '9' on the ASCII table)
    for (int i = 0; i < len; i++) {
        if (digits[i] < '0' || digits[i] > '9') return false;
    }
 
    // Convert character array to a long to check range before narrowing
    // unsigned short range: 0 to 65535
    unsigned long value = 0;
    for (int i = 0; i < len; i++) {
        value = value * 10 + (digits[i] - '0');
        if (value > 65535) return false; // Early exit on overflow
    }
 
    unShort = (unsigned short)value;
    return true;
}
 

bool reverse(unsigned short unShort, signed short &snShort) {
    // Extract all 5 digits (pad with leading zeros to 5 places)
    // e.g., 321 -> digits: 0,0,3,2,1
    int d[5];
    unsigned short temp = unShort;
    for (int i = 4; i >= 0; i--) {
        d[i] = temp % 10;
        temp /= 10;
    }
 

    unsigned long reversed = 0;
    for (int i = 4; i >= 0; i--) {
        reversed = reversed * 10 + d[i];
    }
 
    // signed short range: -32768 to 32767
    if (reversed > 32767) return false;
 
    snShort = (signed short)reversed;
    return true;
}
 

short subtrct(signed short val, int amt) {
    if (val - amt >= 0) return val - amt;
    return val;
}