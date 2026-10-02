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
using namespace std;

//User Libraries

//Global Constants - Physics/Chemistry/Conversions/Array Dimensions

//Function Prototypes
 
//Execution Begins Here
int main(int argv, char **argc) {
    // Set the Random Number seed
    srand(static_cast<unsigned int>(time(0)));

    //Declare Variables


    //Initialize Variables


    //Mapping process -> Input to Outputs & Display Input/Outputs

    //Exit the Program
    return 0;
};
/* MRKSORT SEPERATED IN 3 Functions
void smlList(int a[], int n, int pos)
{
  for(int i=pos+1; i<n; i++)
  if(a[pos]>a[i]) memSwap(a[i], a[pos]);

}

void memSwap(int &a, int &b)
{
  int temp= a;
  a=b;
  b=temp;
}

void lgcSwap(int &a, int &b)
{
a=a^b;
b=a^b;
a=a^b;
}

void mrkSort(int a[], int n)
{
  for(int i=0; i<n-1; i++) smlList(a,n,i);

}
*/
void mrkSort(int a[], int n) //MRKSORT IN ONE FUNCTION
{
  for(int i=0; i<n-1; i++) 
  {
    for(int j=i+1; j<n; j++)
    {
      if(a[i]>a[j])
      {
        int temp= a[j];
        a[j]=a[i];
        a[i]=temp;
      }
    }
  }

}

void bubSort(int a[],int n) //BUBBLE SORT
{
bool swap;
do{
    swap = false;
    for(int j=0;j<n-1;j++)
      if(a[j]>a[j+1])
      {
        int temp= a[j];
        a[j]=a[j+1];
        a[j+1]=temp;
        swap=true;
      }
      n--;
  }while(swap);
}

void selSort(int a[],int n) //Selection Sort 
{
  for(int i=0; i<n-1; i++)
  {
    int minIndx = i;
    for(int j=i+1;j<n;j++)
      if(a[minIndx]>a[j])
      {
        minIndx=j;
      }
      int temp=a[i];
      a[i]=a[minIndx];
      a[minIndx]=temp;
  }
}

int linSrch(int a[],int n, int val) //Linear Search
{
  for (int indx=0;indx<n;indx++)
  {
    if(val == a[indx]) return indx;
  }
  return -1;
}
