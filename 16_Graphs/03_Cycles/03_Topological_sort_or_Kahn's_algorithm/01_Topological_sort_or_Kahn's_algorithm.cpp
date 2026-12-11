//Problem Link : https://www.geeksforgeeks.org/problems/topological-sort/1
#include<bits/stdc++.h>
using namespace std;

// void dfs(int node,vector<bool>&visited,vector<int>graphList[],stack<int>&st){
//     visited[node]=true;
//     for(auto &adjNode:graphList[node]){
//         if(!visited[adjNode])
//             dfs(adjNode,visited,graphList,st);
//     }
//     st.push(node);
//     return; 
// }

// vector<int> topoSort(vector<vector<int>>& adj) {
//     int nodes=adj.size();
//     vector<bool>visited(nodes,false);
//     vector<int>graphList[nodes];
//     stack<int>st;
//     vector<int>ans;
//     for(int i=0;i<nodes;i++)
//         for(int j=0;j<adj[i].size();j++)
//             graphList[i].push_back(adj[i][j]);
            
//     for(int node=0;node<nodes;node++){
//         if(!visited[node]){
//             dfs(node,visited,graphList,st);
//         }
//     }
    
//     while(!st.empty()){
//         ans.push_back(st.top());
//         st.pop();
//     }
//     return ans;
// }

vector<int> topoSort(vector<vector<int>>& adj) {
    int nodes=adj.size();
    vector<int>graphList[nodes];
    vector<int>ans;
    vector<int>indegree(nodes,0);
    queue<int>q;
    for(int i=0;i<nodes;i++){
        for(int j=0;j<adj[i].size();j++){
            graphList[i].push_back(adj[i][j]);
            indegree[adj[i][j]]++;
        }
    }
    for(int i=0;i<nodes;i++){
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
    
    return ans;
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