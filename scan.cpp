//#include <bits/stdc++.h>

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){

     vector<int> q={98,183,37,122,14,124,65,67};
    int movement=0,curr=53;
    vector<int> l1,l2;
    for(auto it: q){
        if(it<=curr)
        l1.push_back(it);
        else
        l2.push_back(it);
    }

    int completed=0;
    cout<<curr;
    sort(l1.begin(), l1.end(), greater<int>());
    sort(l2.begin(), l2.end());
    //moving towards left first
    for(int i=0; i<l1.size(); i++){
        cout<<"--> "<<l1[i];
        movement+= abs(curr-l1[i]);
        curr=l1[i];
        completed++;
    }
    //reversing direction
    if(completed<q.size()){
        movement+= abs(curr-0);
        curr=0;
        cout<<"--> "<<curr;
        for(int i=0; i<l2.size(); i++){
            cout<<"--> "<<l2[i];
            movement+= abs(curr-l2[i]);
            curr=l2[i];
            completed++;
        }
    }



    cout<<"\nHead movements= "<<movement<<endl;
    
    return 0;
}