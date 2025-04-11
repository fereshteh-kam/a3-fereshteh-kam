#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

const float TAX_RATE = 1.1;

float calculatediscount(int orderPrice, float discountRate){
    return (float(orderPrice) * TAX_RATE) * discountRate;
}

void findOptimalOrder(const vector<int> &priceList, const float &discountRate, const int &maxDiscoount, vector<int> currentOrder, vector<int> &optimalOrder, int &maxTotal, int index = 0){
    if (index >= priceList.size()){
        int subTotal = 0;
        for (int num : currentOrder){
            subTotal += priceList[num];
        }
        float discount = calculatediscount(subTotal, discountRate);
        if (subTotal > maxTotal && discount < maxDiscoount){
            optimalOrder = currentOrder;
            maxTotal = subTotal;
        }
        return;
    }

    currentOrder.push_back(index);
    findOptimalOrder(priceList, discountRate, maxDiscoount, currentOrder, optimalOrder, maxTotal, index + 1);
    currentOrder.pop_back();
    findOptimalOrder(priceList, discountRate, maxDiscoount, currentOrder, optimalOrder, maxTotal, index + 1);
}

int main(){
    int foodCount, discountRate, minBillCost, maxDiscount;
    cin >> foodCount >> discountRate >> minBillCost >> maxDiscount;
    vector<string> foodList(foodCount);
    vector<int> priceList(foodCount);
    for (int i = 0; i < foodCount; i++){
        cin >> foodList[i] >> priceList[i];
    }

    vector<int> optimalOrder;
    int maxTotal = 0;
    findOptimalOrder(priceList, float(discountRate) / 100, maxDiscount, {}, optimalOrder, maxTotal);
    
    if (maxTotal >= minBillCost){
        for (int j = 0; j < optimalOrder.size(); j++){
            cout << foodList[optimalOrder[j]] << '\n';
        }
    }
}