#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int EXIT = -1;
const int NOT_FOUND = -1;

int findLeftOldest(vector<int> &ages,int mainPerson){
    int index = NOT_FOUND;
    for (int i = mainPerson - 1; i >= 0; i--){
        if (ages[i] == EXIT)
            break;
        if (ages[i] > ages[index])
            index = i;
    }
    return index;
}

int findRightOldest(vector<int> &ages,int mainPerson){
    int index = NOT_FOUND;
    for (int i = mainPerson + 1; i<ages.size(); i++){
        if (ages[i] == EXIT)
            break;
        if (ages[i] > ages[index])
            index = i;
    }
    return index;
}

void distributeGifts(vector<int> &ages,const vector<int> &gifts, vector<int> &received, int curPerson){
    int rightIndex = findRightOldest(ages,curPerson);
    int leftIndex = findLeftOldest(ages,curPerson);

    if (leftIndex != NOT_FOUND && rightIndex != NOT_FOUND){
        received[leftIndex] += gifts[curPerson] / 2;
        received[rightIndex] += gifts[curPerson] / 2;
        ages[curPerson] = EXIT;
        distributeGifts(ages, gifts, received, leftIndex);
        distributeGifts(ages, gifts, received, rightIndex);
    }
    else if (leftIndex != NOT_FOUND){
        received[leftIndex] += gifts[curPerson];
        ages[curPerson] = EXIT;
        distributeGifts(ages, gifts, received, leftIndex);
    }
    else if (rightIndex != NOT_FOUND){
        received[rightIndex] += gifts[curPerson];
        ages[curPerson] = EXIT;
        distributeGifts(ages, gifts, received, rightIndex);
    }
    else{
        received[curPerson] += gifts[curPerson];
        ages[curPerson] = EXIT;
    }
}

vector<int> getInput(int numberOfInput){
    vector<int> list(numberOfInput,0);
    for ( int i=0;i<numberOfInput ; i++){
        cin >> list[i];
    }
    return list;
}

int main(){
    int n;
    cin >> n;

    vector<int> ages=getInput(n);
    vector<int> gifts=getInput(n);

    int sultan= max_element(ages.begin(), ages.end()) - ages.begin();

    vector<int> received(n, 0);
    distributeGifts(ages, gifts, received, sultan);

    for (int i=0 ; i<received.size()-1; i++){
        cout << received[i] << " ";
    }
    cout << received[received.size()-1];
    return 0;
}