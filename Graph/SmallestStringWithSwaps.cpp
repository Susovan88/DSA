#include<iostream>
#include<unordered_map>
#include<unordered_set>
#include<vector>
#include<list>
#include <bits/stdc++.h>
using namespace std;

// 1202. Smallest String With Swaps
class Solution {
public:
    // DSU
    vector<int>parent;
    vector<int>rank;
    int Find(int x){
        if(parent[x]==x)return x;
        return parent[x]=Find(parent[x]);
    }
    void Union(int a,int b){
        int pa=Find(a);
        int pb=Find(b);
        if(rank[pa]>rank[pb]){
            rank[pa]+=rank[pb];
            parent[pb]=pa;
        }else{
            rank[pb]+=rank[pa];
            parent[pa]=parent[pb];
        }
        return;
    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n=s.size();
        parent.resize(n,0);
        rank.resize(n,0);
        for(int i=0;i<n;i++)parent[i]=i;
        unordered_map<int,vector<int>>mp;  // <parent idx, array of child idxs>
        for(auto pr:pairs){
            Union(pr[0],pr[1]);
        }
        for(int i=0;i<n;i++){
            int p=Find(i);
            mp[p].push_back(i);
        }
        for(auto &[par,idxs] : mp){
            string temp="";
            for(auto &idx : idxs){
                temp.push_back(s[idx]);
            }
            sort(temp.begin(),temp.end());
            int i=0;
            for(auto &idx: idxs){
                s[idx]=temp[i];
                i++;
            }
        }
        return s;
    }
};

int main(){
    string s = "dcab";
    vector<vector<int>> pairs = {{0, 3}, {1, 2}, {0, 2}};

    string ans=smallestStringWithSwaps(s,pairs);
    cout<<ans<<endl;
}