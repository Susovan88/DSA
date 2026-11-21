#include<iostream>
#include <bits/stdc++.h>
using namespace std;

// 3331. Find Subtree Sizes After Changes
int close[26];
void dfs(vector<vector<int>>&adj,int curr,int prev,string &s,vector<int>&sz){
    int cidx=s[curr]-'a';
    int nIdx=close[cidx]; // closest node of same char
    close[cidx]=curr;
    for(auto ele : adj[curr]){
        dfs(adj,ele,curr,s,sz);
    }
    if(nIdx==-1){
        if(prev!=-1)sz[prev]+=sz[curr];
    }else{
        sz[nIdx]+=sz[curr];
    }
    close[cidx]=nIdx;
}
vector<int> findSubtreeSizes(vector<int>& parent, string s) {
    int n=parent.size();
    vector<int>sz(n,1);
    memset(close,-1,sizeof(close));
    vector<vector<int>>adj(n,vector<int>());
    for(int i=1;i<n;i++){
        adj[parent[i]].push_back(i);
    }
    dfs(adj,0,-1,s,sz);
    return sz;
}


// => brute force approch
vector<int> findSubtreeSizes1(vector<int>& parent, string s) {
    int n=parent.size();
    vector<int>nwP(n,-1);
    vector<unordered_map<char,int>>mps;
    vector<int>sz(n,0);
    // find ancestor 
    for(int i=0;i<n;i++){
        int j=parent[i];
        while(j!=-1 && s[i]!=s[j]){
            j=parent[j];
        }
        if(j!=-1)nwP[i]=j;
        else nwP[i]=parent[i];
    }
    // find size 
    for(int i=n-1;i>=0;i--){
        sz[i]++;
        int j=nwP[i];
        while(j!=-1){
            sz[j]++;
            j=nwP[j];
        }
    }
    return sz;
}


int main(){
    vector<int>parent={-1,2,4,0,2,1,2,3,0,1,2,3,2,0,5};
    string s="abcaababcaabbab";
    vector<int>sz=findSubtreeSizes(parent,s);
    for(auto ele : sz)cout<<ele<<" ";
    cout<<endl;
}