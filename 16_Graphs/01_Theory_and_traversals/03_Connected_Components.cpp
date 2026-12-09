//Problem Link : https://www.geeksforgeeks.org/problems/number-of-provinces/1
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

int countConnected(int nodes, vector<int>graphList[]) {
    vector<bool>visited(nodes,false);
    int cnt=0;
    for(int node=0;node<nodes;node++){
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
    int nodes,edges;
    cin>>nodes>>edges;

    vector<int>graphList[nodes+1];
    createGraphList(nodes,edges,graphList);
    printGraphList(nodes,edges,graphList);
    cout<<"Total Component of graph is : "<<countConnected(nodes,graphList)<<endl;
    return 0;
}