
//System Libraries Here
#include <iostream>//cin,cout
#include <vector>  //vectors<>
#include <iomanip> //Format setw(),right
using namespace std;

//User Libraries Here

//Global Constants Only, No Global Variables
//Allowed like PI, e, Gravity, conversions, array dimensions necessary
const int COLMAX=2;//Only 2 columns needed, even and odd

//Function Prototypes Here
void read(vector<int> &, vector<int> &);
void copy(vector<int>, vector<int>,int [][COLMAX]);
void prntVec(vector<int>, vector<int>,int);//int n is the format setw(n)
void prntAry(const int [][COLMAX],int,int,int);

//Program Execution Begins Here
int main(int argc, char** argv) 
{
    //Declare all Variables Here
    const int ROW=80;           //No more than 80 rows
    int array[ROW][COLMAX];     //Really, just an 80x2 array, even vs. odd
    vector<int> even(0),odd(0); //Declare even,odd vectors
    
    //Input data and place even in one vector odd in the other
    read(even,odd);
    
    //Now output the content of the vectors
    //          setw(10)
    prntVec(even,odd,10);//Input even, odd vectors with setw(10);
    
    //Copy the vectors into the 2 dimensional array
    copy(even,odd,array);
    
    //Now output the content of the array
    //                              setw(10)
    prntAry(array,even.size(),odd.size(),10);//Same format as even/odd vectors
    
    //Exit
    return 0;
}
//Read integers and separate into even and odd vectors
void read(vector<int> &even,vector<int> &odd){
    int size,val;
    cout<<"Input the number of integers to input."<<endl;
    cin>>size;
    cout<<"Input each number."<<endl;
    for(int i=0;i<size;i++){
        cin>>val;
        if(val%2==0)even.push_back(val);
        else odd.push_back(val);
    }
}
//Copy even vector to column 0 and odd vector to column 1
void copy(vector<int> even,vector<int> odd,int a[][COLMAX]){
    int rows=even.size()>odd.size()?even.size():odd.size();
    for(int i=0;i<rows;i++){
        a[i][0]=i<(int)even.size()?even[i]:0;
        a[i][1]=i<(int)odd.size()?odd[i]:0;
    }
}
//Print the even and odd vectors side by side
void prntVec(vector<int> even,vector<int> odd,int n)
{
    cout<<setw(n)<<right<<"Vector"<<setw(n)<<right<<"Even"<<setw(n)<<right<<"Odd"<<endl;
    int rows=even.size()>odd.size()?even.size():odd.size();
    for(int i=0;i<rows;i++)
    {
        cout<<setw(n)<<right<<" ";
        if(i<(int)even.size())cout<<setw(n)<<right<<even[i];
        else cout<<setw(n)<<right<<" ";
        if(i<(int)odd.size())cout<<setw(n)<<right<<odd[i];
        else cout<<setw(n)<<right<<" ";
        cout<<endl;
    }
}
//Print the 2-D array with even and odd columns
void prntAry(const int a[][COLMAX],int evSize,int odSize,int n)
{
    cout<<setw(n)<<right<<"Array"<<setw(n)<<right<<"Even"<<setw(n)<<right<<"Odd"<<endl;
    int rows=evSize>odSize?evSize:odSize;
    for(int i=0;i<rows;i++)
    {
        cout<<setw(n)<<right<<" ";
        if(i<evSize)cout<<setw(n)<<right<<a[i][0];
        else cout<<setw(n)<<right<<" ";
        if(i<odSize)cout<<setw(n)<<right<<a[i][1];
        else cout<<setw(n)<<right<<" ";
        cout<<endl;
    }
}