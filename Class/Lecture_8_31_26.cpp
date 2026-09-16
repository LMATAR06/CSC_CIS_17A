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
    unsigned short score; //Number between 50 and 100
    char grade;
    //Initialize Variables
  score = rand()%51+50; //Number between 50 and 100

    //Mapping process -> Input to Outputs
    /* Independant If
    if(score>=90) grade = 'A';
    if(score>=80 && score<90) grade = 'B';
    if(score>=70 && score,80) grade = 'C';
    if(score>=60 && score<70) grade = 'D';
    if(score<60) grade = 'F';
    */
    /* TERNARY OPERATOR
    grade = score>=90 ? 'A' :
            score>=80 ? 'B' :
            score>=70 ? 'C':
            score>=60 ? 'D':
            'F';
    */
    /* Dependent If
     if(score>=90) grade = 'A';
     else if(score>=80) grade = 'B';
     else if(score>=70) grade = 'C';
     else if(score>=60 && score<70) grade = 'D';
     else if(score<60) grade = 'F';
     */
     /*SWITCH CASE
    switch(score/10)
    {
      case 10:                   THIS DROPS DOWN TO CASE 9
      case 9: grade = 'A'; break;
      case 8: grade = 'B'; break;
      case 7: grade = 'C'; break;
      case 6: grade = 'D'; break;
      default: grade = 'F';
    }
    */
    
    
    
    //Display the results
    cout<<endl<<"Score of "<<score<<" = Grade of "<<grade<<endl;
    //Exit the Program
    return 0;
};

