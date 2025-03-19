#include <iostream>
#include <string>
using namespace std;

string generateLatex(int end,int now=1 ){
    if (now > end)
        return to_string(now);

    return to_string(now) + "+\\frac{" + generateLatex(end,now * 2) + "}{" + generateLatex(end,(now * 2) + 1) + "}";
}

int main(){
    int n;
    cin >> n;
    if (n == 1)
        cout << 1 << endl;
    else
        cout << generateLatex(n) << endl;
    return 0;
}