/*
  Author: Luke N. Matar
  Date: September 13th, 2026
  Purpose: Calculate Weight on Different Planets
*/

//System Libraries Here
#include <iostream>//cin,cout
#include <iomanip> //setw(10)
using namespace std;


//Global Constants Only, No Global Variables
//Allowed like PI, e, Gravity, conversions, array dimensions necessary
const int COLMAX=80;  //Max Columns much larger than needed.

//Function Prototypes Here
void read(int [][COLMAX],int &,int &);//Prompt for size then table
void sum(const int [][COLMAX],int,int,int[][COLMAX]);//Sum rows,col,grand total
void print(const int [][COLMAX],int,int,int);//Either table can be printed

//Program Execution Begins Here
int main(int argc, char** argv) {
    //Declare all Variables Here
    const int ROW=80;           //Max Rows much larger than needed
    int array[ROW][COLMAX]={};  //Declare original array
    int augAry[ROW][COLMAX]={}; //Actual augmented table row+1, col+1
    int row,col;                
    
    //Input the original table
    read(array,row,col);
    
    //Augment the original table by the sums
    sum(array,row,col,augAry);
    
    //Output the original array
    cout<<endl<<"The Original Array"<<endl;
    print(array,row,col,10);//setw(10)
    
    //Output the augmented array
    cout<<endl<<"The Augmented Array"<<endl;
    print(augAry,row+1,col+1,10);//setw(10)
    
    //Exit
    return 0;
}
//Read the rows, columns, then the table
void read(int a[][COLMAX],int &row,int &col){
    cout<<"Input a table and output the Augment row,col and total sums."<<endl;
    cout<<"First input the number of rows and cols. <20 for each"<<endl;
    cin>>row>>col;
    cout<<"Now input the table."<<endl;
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++){
            cin>>a[i][j];
        }
    }
}
//Sum rows, columns, and grand total into augmented array
void sum(const int a[][COLMAX],int row,int col,int aug[][COLMAX]){
    //Copy original into augmented
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++){
            aug[i][j]=a[i][j];
        }
    }
    //Row sums in last column
    for(int i=0;i<row;i++){
        int rSum=0;
        for(int j=0;j<col;j++){
            rSum+=a[i][j];
        }
        aug[i][col]=rSum;
    }
    //Column sums in last row
    for(int j=0;j<col;j++){
        int cSum=0;
        for(int i=0;i<row;i++){
            cSum+=a[i][j];
        }
        aug[row][j]=cSum;
    }
    //Grand total in lower right corner
    int grand=0;
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++){
            grand+=a[i][j];
        }
    }
    aug[row][col]=grand;
}
//Print the table with setw(n) formatting
void print(const int a[][COLMAX],int row,int col,int n){
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++){
            cout<<setw(n)<<a[i][j];
        }
        cout<<endl;
    }
}