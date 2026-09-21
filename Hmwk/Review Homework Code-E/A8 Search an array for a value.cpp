/*
  Author: Luke N. Matar
  Date: September 13th, 2026
  Purpose: A8 Search an array for a value
*/

//System Libraries Here
#include <iostream>//cin,cout,getline()
#include <cstring> //strlen()
using namespace std;

//User Libraries Here

//Global Constants Only, No Global Variables
//PI, e, Gravity, or conversions

//Function Prototypes Begins Here
//srch1 utility function Input->start position, Output->position found or not
//srch1 is a simple linear search function, repeat in srchAll till all found
//srch1 Input->sentence, pattern, start position Output-> position found
//Remember arrays start at index/position 0
//srchAll Input->sentence, pattern Output->position array
int  srch1(const char [],const char [],int);//Search for 1 occurrence
void srchAll(const char [],const char [],int []);//Search for all occurrences
void print(const char []);//Print the character arrays
void print(const int []); //Print the array of indexes where the pattern found

//Program Execution Begins Here
int main(int argc, char** argv) {
    //Declare all Variables Here
    const int LINE=81;               //Size of sentence or pattern to find
    char sntnce[LINE],pattern[LINE]; //80 + null terminator
    int match[LINE];                 //Index array where pattern was found
    
    //Input a sentence and a pattern to match
    cout<<"Match a pattern in a sentence."<<endl;
    cout<<"Input a sentence"<<endl;
    cin.getline(sntnce,LINE);
    cout<<"Input a pattern."<<endl;
    cin.getline(pattern,LINE);
    
    //Search for the pattern
    //Input the sentence and pattern, Output the matching positions
    //Remember, indexing starts at 0 for arrays.
    srchAll(sntnce,pattern,match);
    
    //Display the inputs and the Outputs
    cout<<endl<<"The sentence and the pattern"<<endl;
    print(sntnce);
    print(pattern);
    cout<<"The positions where the pattern matched"<<endl;
    print(match);
    
    //Exit
    return 0;
}
//Search for 1 occurrence of pattern in sentence starting at position start
int srch1(const char sntnce[],const char pattern[],int start){
    int sLen=strlen(sntnce);
    int pLen=strlen(pattern);
    for(int i=start;i<=sLen-pLen;i++){
        int j=0;
        while(j<pLen&&sntnce[i+j]==pattern[j])j++;
        if(j==pLen)return i;
    }
    return -1;
}
//Search for all occurrences of pattern in sentence, store positions in match
void srchAll(const char sntnce[],const char pattern[],int match[]){
    int idx=0;
    int pos=0;
    while((pos=srch1(sntnce,pattern,pos))!=-1){
        match[idx++]=pos;
        pos++;
    }
    match[idx]=-1;//Sentinel value to mark end
}
//Print a character array
void print(const char str[]){
    cout<<str<<endl;
}
//Print the array of indexes where pattern was found
void print(const int match[]){
    int i=0;
    while(match[i]!=-1){
        cout<<match[i]<<endl;
        i++;
    }
    if(i==0)cout<<"None"<<endl;
}