#include <iostream>
#include <bits/stdc++.h>
using namespace std;


// 2673. Make Costs of Paths Equal in a Binary Tree
int minInc=0;
int helper(int node,vector<int>&cost,int mxS,int &n){
    if(node*2>n)return mxS-cost[node-1];
    int lfInc=helper(node*2,cost,mxS-cost[node-1],n);
    int rgInc=helper(node*2+1,cost,mxS-cost[node-1],n);
    minInc+=abs(lfInc-rgInc);
    return min(lfInc,rgInc);
}
int maxPathSum(vector<int>&cost,int node,int &n){
    if(node>n)return 0;
    return cost[node-1]+max(maxPathSum(cost,node*2,n),maxPathSum(cost,node*2+1,n));
}
int minIncrements(int n, vector<int>& cost) {
    int mxS=maxPathSum(cost,1,n);
    helper(1,cost,mxS,n);
    return minInc;
}

int main(){
    int n = 7;
    vector<int> cost = {1, 5, 2, 2, 3, 3, 1};
    int ans=minIncrements(n,cost);
    cout<<ans<<endl;
}