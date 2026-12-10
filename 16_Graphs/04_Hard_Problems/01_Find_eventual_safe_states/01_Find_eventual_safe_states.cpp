//Problem Link : https://leetcode.com/problems/find-eventual-safe-states/
#include<bits/stdc++.h>
using namespace std;

bool dfs(int node,vector<bool>&visited,vector<bool>&pathVis,vector<int>graphList[],vector<int>&check){
    visited[node]=true;
    pathVis[node]=true;
    for(auto &adjNode:graphList[node]){
        if(visited[adjNode]){
            if(pathVis[adjNode])
                return true;
        }else{
            if(dfs(adjNode,visited,pathVis,graphList,check)==true)
                return true;
        }
    }
    check[node]=1;
    pathVis[node]=false;
    return false;
}

vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
    int nodes=graph.size();
    vector<bool>visited(nodes,false),pathVis(nodes,false);
    vector<int>graphList[nodes];
    vector<int>ans,check(nodes,0);
    for(int i=0;i<nodes;i++)
        for(int j=0;j<graph[i].size();j++)
            graphList[i].push_back(graph[i][j]);
    
    for(int node=0;node<nodes;node++){
        if(!visited[node])
            dfs(node,visited,pathVis,graphList,check);        
    }

    for(int node=0;node<nodes;node++){
        if(check[node])
            ans.push_back(node);
    }
    return ans;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<int>>graph={{1,2},{2,3},{5},{0},{5},{},{}};
    
    for(auto &num:eventualSafeNodes(graph))
        cout<<num<<" ";
    cout<<endl;
    
    return 0;
}