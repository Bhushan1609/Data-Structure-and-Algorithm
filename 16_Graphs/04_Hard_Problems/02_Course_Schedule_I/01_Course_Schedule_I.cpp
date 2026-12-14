//Problem Link : https://www.geeksforgeeks.org/problems/prerequisite-tasks/1
#include<bits/stdc++.h>
using namespace std;

bool prerequisiteTasks(int n, vector<vector<int>>& pre) {
    vector<int>graphList[n];
    vector<int>ans;
    vector<int>indegree(n,0);
    queue<int>q;
    for(auto it:pre){
        int v=it[0];
        int u=it[1];
        graphList[v].push_back(u);
        indegree[u]++;
    }
    for(int i=0;i<n;i++){
        if(indegree[i]==0){
            q.push(i);
        }
    }
    while(!q.empty()){
        int node=q.front();
        q.pop();
        ans.push_back(node);
        for(auto &adjNode:graphList[node]){
            indegree[adjNode]--;
            if(indegree[adjNode]==0){
                q.push(adjNode);
            }
        }
    }

    return ans.size()==n;
}       

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<int>>adj={{},{0},{0},{0}};
    
    for(auto &num:topoSort(adj))
        cout<<num<<" ";
    cout<<endl;

    return 0;
}