#include<iostream>
#include<unordered_map>
#include<unordered_set>
#include<vector>
#include<list>
#include <bits/stdc++.h>
using namespace std;

// 2076. Process Restricted Friend Requests
// DSU
vector<int>parent;
vector<int>DSUrank;
int Find(int x){
    if(parent[x]==x)return x;
    return parent[x]=Find(parent[x]);
}
bool Union(int a,int b){
    int pa=Find(a);
    int pb=Find(b);

    if(DSUrank[pa]>DSUrank[pb]){
        DSUrank[pa]+=DSUrank[pb];
        parent[pb]=pa;
    }else{
        DSUrank[pb]+=DSUrank[pa];
        parent[pa]=parent[pb];
    }

    return true;
}
vector<bool> friendRequests(int n, vector<vector<int>>& rest, vector<vector<int>>& requests) {
    vector<bool>ans;
    parent.resize(n,0);
    DSUrank.resize(n,0);
    for(int i=0;i<n;i++)parent[i]=i;

    for(auto ele : requests){
        int pa=Find(ele[0]);
        int pb=Find(ele[1]);
        bool canBeFrined=true;
        if(pa!=pb){
            for(auto rj : rest){
                int px=Find(rj[0]);
                int py=Find(rj[1]);
                if((pa==px && pb==py) || (pb==px && pa==py) ){
                    canBeFrined=false;
                    break;
                }
            }
        }
        if(canBeFrined){
            Union(ele[0],ele[1]);
        }
        ans.push_back(canBeFrined);
    }
    return ans;
}


// using DFS 
vector<unordered_set<int>>adj;
vector<unordered_set<int>>dirRes;
bool isVisited[1000][1000];
bool helper(int f1,int f2){
    if(dirRes[f1].find(f2)!=dirRes[f1].end())return false;
    if(isVisited[f1][f2])return true;
    isVisited[f1][f2]=true;
    isVisited[f2][f1]=true;
    bool ans=true;
    for(auto ele : adj[f1]){
        if(!helper(ele,f2)){
            ans=false;
            break;
        }
    }
    for(auto ele : adj[f2]){
        if(!ans)break;
        if(!helper(ele,f1)){
            ans=false;
            break;
        }
    }
    for(auto ele1 : adj[f1]){
        if(!ans)break;
        for(auto ele2 : adj[f2]){
            if(!helper(ele1,ele2)){
                ans=false;
                break;
            }
        }
    }
    isVisited[f1][f2]=false;
    isVisited[f2][f1]=false;
    return ans;
}
vector<bool> friendRequests2(int n, vector<vector<int>>& restr, vector<vector<int>>& req) {
    for(int i=0;i<n;i++){
        unordered_set<int>st,ts;
        adj.push_back(st);
        dirRes.push_back(ts);
    }
    memset(isVisited,false,sizeof(isVisited));
    int sz=req.size();
    vector<bool>ans;
    for(auto ele:restr){
        dirRes[ele[0]].insert(ele[1]);
        dirRes[ele[1]].insert(ele[0]);
    }
    for(auto ele : req){
        bool temp=helper(ele[0],ele[1]);
        ans.push_back(temp);
        if(temp){
            adj[ele[0]].insert(ele[1]);
            adj[ele[1]].insert(ele[0]);
        }
    }
    return ans;
}

int main(){
    int n = 5;
    vector<vector<int>> restrictions = {{0, 1}, {1, 2}, {2, 3}};
    vector<vector<int>> requests = {{0, 4}, {1, 2}, {3, 1}, {3, 4}};

    vector<bool>ans=friendRequests(n,restrictions,requests);
    for(auto ele:ans)cout<<ele<<" ";
}