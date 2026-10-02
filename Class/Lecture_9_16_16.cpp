/*
  Author: Luke N. Matar
  Date: September 13th, 2026
  Purpose: Calculate Weight on Different Planets
*/

//System Libraries
#include <iostream> //Input/Output Library
#include <cstdlib>  //Random Number Library
#include <ctime>    //Time Library
#include <string>   //String Library
#include <iomanip>  //Formatting Library
#include <cmath>
using namespace std;

//User Libraries

//Global Constants - Physics/Chemistry/Conversions/Array Dimensions
unsigned char PERCENT=100; //conversion to Percentage 
//Function Prototypes
float save1(float,float, int); //Using Power Fucntion
float save1(float,float, float); //Using Overloaded Function Name
float save2(float,float, int); //Using Exp-Log
float save3(float,float, int); //Using For-Loop Function
float save5(float,float, int); //Using Recursive Function
void save5(float &, float,int); //Pass by Reference 
void save6(float &, float, int=9); //Defaulted Parameter
int save7(float &, float, int = 9); //Static Variable


//Execution Begins Here
int main(int argv, char **argc) {
    // Set the Random Number seed
    srand(static_cast<unsigned int>(time(0)));

    //Declare Variables
    float pv, //Present Value in Dollars
          intRate, //Interest Rate in Percent
          fv;      // Future Value in Dollars
    char nCmpds; //Number of compounding periods Years

    //Initialize Variables
    pv=1e2f; //$100
  

    //Mapping process -> Input to Outputs & Display Input/Outputs

    //Exit the Program
    return 0;
};

float save1(float pv, float i, int n)
{
    return pv*pow((1+i),n);
}

float save2(float pv, float i, int n)
{
  return pv*exp(n*log(1+i));
}

float save3(float pv, float i, int n)
{
  float fv=pv;
  for(int j=1; j<=n; j++)
  {
    fv*=(1+i);
  }
  return fv;
}

float save4(float pv, float i, int n)
{
  //Base condition
  if(n<=0) return pv;
  //Recrusion Call
  return save4(pv,i,n-1)*(1+i);
}

void save5(float &pvfv, float i, int n)
{
  for(int j=1; j<=n; j++)
  {
    pvfv*=(1+i);
  }
}

void save6(float &pvfv, float i, int n)
{
  for(int j =1; j<=n; j++)
  {
  pvfv*=(1+i);
  }
}

int save7(float &pvfv, float i, int n)
{
  static int count = 0;
  for(int j =1; j<=n; j++)
  {
    pvfv*=(1+i);
  }
  return ++count;
}    
