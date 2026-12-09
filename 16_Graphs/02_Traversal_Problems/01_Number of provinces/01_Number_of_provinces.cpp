//Problem Link : https://leetcode.com/problems/number-of-provinces/description/
#include<bits/stdc++.h>
using namespace std;

void createGraphList(int nodes,int edges,vector<int>graphList[]){
    int a,b;
    for(int i=0;i<edges;i++){
        cout<<"Enter the nodes having the edge in between : ";
        cin>>a>>b;
        graphList[a].push_back(b);
        graphList[b].push_back(a);
    }
    return ;
}

void printGraphList(int nodes,int edges,vector<int>graphList[]){
    for(int i=0;i<=nodes;i++){
        cout<<"{"<<i<<":";
        for(auto &node:graphList[i]){
            cout<<node<<",";
        }
        cout<<"}"<<endl;
    }
    return ;
}

void dfs(int node,vector<bool>&visited,vector<int>graphList[]){
    visited[node]=true;
    for(auto &adjNode:graphList[node]){
        if(!visited[adjNode])
            dfs(adjNode,visited,graphList);
    }
}

int findCircleNum(vector<vector<int>>& isConnected) {
    int nodes=isConnected.size();
    int cnt=0;
    vector<int>graphList[nodes+1];
    vector<bool>visited(nodes+1,false);
    for(int i=0;i<nodes;i++){
        for(int j=0;j<nodes;j++){
            if(isConnected[i][j]==0)
                continue;
            graphList[i+1].push_back(j+1);
            graphList[j+1].push_back(i+1);
        }
    }
    for(int node=1;node<=nodes;node++){
        if(!visited[node]){
            cnt++;
            dfs(node,visited,graphList);
        }
    }
    return cnt;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<int>>isConnected={{1,1,0},{1,1,0},{0,0,1}};
    cout<<"Total Component of graph is : "<<findCircleNum(isConnected)<<endl;
    return 0;
}