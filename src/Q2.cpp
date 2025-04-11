#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int EXIT = -1;
const int NOT_FOUND = -1;

void distributeGifts(const vector<int> &ages, vector<int> &gifts, vector<int> &received, int curPerson, const int &n){

    int rightIndex = NOT_FOUND, rightAge = NOT_FOUND;
    for (int i = curPerson + 1; i < n; i++){
        if (gifts[i] == EXIT)
            break;

        if (ages[i] > rightAge){
            rightAge = ages[i];
            rightIndex = i;
        }
    }
    int leftIndex = NOT_FOUND, leftAge = NOT_FOUND;
    for (int i = curPerson - 1; i >= 0; i--){
        if (gifts[i] == EXIT)
            break;
        
        if (ages[i] > leftAge){
            leftAge = ages[i];
            leftIndex = i;
        }
    }

    if (leftIndex != NOT_FOUND && rightIndex != NOT_FOUND){
        received[leftIndex] += gifts[curPerson] / 2;
        received[rightIndex] += gifts[curPerson] / 2;
        gifts[curPerson] = EXIT;
        distributeGifts(ages, gifts, received, leftIndex, n);
        distributeGifts(ages, gifts, received, rightIndex, n);
    }
    else if (leftIndex != NOT_FOUND){
        received[leftIndex] += gifts[curPerson];
        gifts[curPerson] = EXIT;
        distributeGifts(ages, gifts, received, leftIndex, n);
    }
    else if (rightIndex != NOT_FOUND){
        received[rightIndex] += gifts[curPerson];
        gifts[curPerson] = EXIT;
        distributeGifts(ages, gifts, received, rightIndex, n);
    }
    else{
        received[curPerson] += gifts[curPerson];
        gifts[curPerson] = EXIT;
    }
}

int main(){
    int n;
    cin >> n;

    vector<int> ages(n);
    for (int i = 0; i < n; ++i){
        cin >> ages[i];
    }

    vector<int> gifts(n);
    for (int i = 0; i < n; ++i){
        cin >> gifts[i];
    }

    int sultan= max_element(ages.begin(), ages.end()) - ages.begin();

    vector<int> received(n, 0);
    distributeGifts(ages, gifts, received, sultan, n );

    for (int i=0 ; i<received.size()-1; i++){
        cout << received[i] << " ";
    }
    cout << received[received.size()-1];
    return 0;
}