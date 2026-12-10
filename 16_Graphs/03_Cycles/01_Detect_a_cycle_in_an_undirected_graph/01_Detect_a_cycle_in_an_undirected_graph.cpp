//Problem Link : https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1
#include<bits/stdc++.h>
using namespace std;

bool bfs(int node,vector<bool>&visited,vector<int>graphList[]){
    queue<pair<int,int>>q;
    q.push({node,-1});
    visited[node]=true;
    while(!q.empty()){
        int node=q.front().first;
        int parent=q.front().second;
        q.pop();
        for(auto &adjNode:graphList[node]){
            if(adjNode==parent)
                continue;
            if(visited[adjNode])
                return true;
            else{
                q.push({adjNode,node});
                visited[adjNode]=true;
            }
        }
    }
    return false;
}

bool isCycle(vector<vector<int>>& adj) {
    int nodes=adj.size();
    vector<int>graphList[nodes];
    vector<bool>visited(nodes,false);
    for(int i=0;i<adj.size();i++){
        for(int j=0;j<adj[i].size();j++){
            graphList[i].push_back(adj[i][j]);
        }
    }
    for(int node=0;node<nodes;node++){
        if(!visited[node]){
            if(bfs(node,visited,graphList))
                return true;
        }
    }
    return false;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<int>>adj={{1,2},{0,2},{0,1,3},{2}};
    cout<<isCycle(adj)<<endl;
    return 0;
}