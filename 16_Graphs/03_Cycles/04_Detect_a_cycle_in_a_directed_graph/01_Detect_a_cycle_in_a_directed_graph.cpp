//Problem Link : https://www.geeksforgeeks.org/problems/detect-cycle-in-a-directed-graph/1
#include<bits/stdc++.h>
using namespace std;

bool dfs(int node,vector<bool>&visited,vector<bool>&pathVis,vector<int>graphList[]){
    visited[node]=true;
    pathVis[node]=true;
    for(auto &adjNode:graphList[node]){
        if(visited[adjNode]){
            if(pathVis[adjNode])
                return true;
        }else{
            if(dfs(adjNode,visited,pathVis,graphList)==true)
                return true;
        }
    }
    pathVis[node]=false;
    return false;
}

bool isCyclic(vector<vector<int>>& adj) {
    int nodes=adj.size();
    vector<bool>visited(nodes,false),pathVis(nodes,false);
    vector<int>graphList[nodes];
    for(int i=0;i<nodes;i++)
        for(int j=0;j<adj[i].size();j++)
            graphList[i].push_back(adj[i][j]);
    
    for(int node=0;node<nodes;node++){
        if(!visited[node])
            if(dfs(node,visited,pathVis,graphList)==true)
                return true;
    }
    return false;
    
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<int>>adj={{1},{2},{0,3},{}};
    cout<<isCyclic(adj)<<endl;
    return 0;
}