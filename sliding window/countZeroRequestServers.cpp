#include <iostream>
#include <bits/stdc++.h>
using namespace std;

bool cmd(vector<int>&a,vector<int>&b){ // custom sorting 
    return a[1]<b[1];
}
// 2747. Count Zero Request Servers
class Solution {
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        int sz=queries.size();
        vector<vector<int>>qur;
        for(int i=0;i<sz;i++){
            qur.push_back({queries[i],i});
        }
        sort(logs.begin(),logs.end(),cmd); // sort based on time 
        sort(qur.begin(),qur.end());  // sort based on time , also storing the index
        unordered_map<int,int>mp;
        vector<int>ans(sz,n);
        int i=0,j=0;
        int k=0;
        int m=logs.size();
        // using sliding window and hashmap try to find the free servers in the given time range
        while(j<m || i<m){
            if(k==sz)break;
            while(j<m && logs[j][1]<=qur[k][0]){
                mp[logs[j][0]]++;
                j++;
            }
            while(i<j && logs[i][1]+x<qur[k][0]){
                mp[logs[i][0]]--;
                if(mp[logs[i][0]]==0)mp.erase(logs[i][0]);
                i++;
            }
            ans[qur[k][1]]=n-mp.size();
            k++;
        }
        return ans;
    }
};

int main(){
    int n = 3;
    vector<vector<int>> logs = {{2, 4}, {2, 1}, {1, 2}, {3, 1}};
    int x = 2;
    vector<int> queries = {3, 4};
    Solution sol;
    vector<int>ans=sol.countServers(n,logs,x,queries);
    for(auto ele : ans)cout<<ele<<endl;
}