#include <iostream>
#include <string>
#include <cmath>
using namespace std;

const string frac1= "+\\frac{" ;
const string frac2= "}{" ;
const string frac3= "}";

string generateLatex(int end,int now=1 ){
    int upNumber=2 *now;
    if (upNumber >= end)
        return to_string(now);

    return to_string(now) + frac1 + generateLatex(end,upNumber) + frac2 + generateLatex(end,upNumber+1) + frac3;
}

int main(){
    int n,endNumber=0;
    cin >> n;
    for (int i=0;i<n;i++){
        endNumber += pow(2,i);
    }
    cout << generateLatex(endNumber) << endl;
    return 0;
}