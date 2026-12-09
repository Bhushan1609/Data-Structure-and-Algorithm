//Problem Link : 
// BFS : https://www.geeksforgeeks.org/problems/bfs-traversal-of-graph/1
// DFS : http://geeksforgeeks.org/problems/depth-first-traversal-for-a-graph/1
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

vector<int>bfs(int nodes,vector<int>graphList[]){
    vector<int>ans;
    vector<bool>visited(nodes+1,false);
    queue<int>q;
    q.push(0);
    visited[0]=true;
    while(!q.empty()){
        int node=q.front();
        q.pop();
        ans.push_back(node);
        
        for(auto &adjNode:graphList[node]){
            if(!visited[adjNode]){
                q.push(adjNode);
                visited[adjNode]=true;
            }
        }
    }
    return ans;
}
// TC - O(N) + O(2E) 
// SC - O(3N) queue,visited,answer

void dfs_(int node,vector<int>graphList[],vector<bool>&visited,vector<int>&ans){
    visited[node]=true;
    ans.push_back(node);
    for(auto &adjNode:graphList[node]){
        if(!visited[adjNode])
            dfs_(adjNode,graphList,visited,ans);
    }
    return ;
}

vector<int> dfs(int nodes,vector<int>graphList[]){
    vector<int>ans;
    vector<bool>visited(nodes+1,false);
    dfs_(0,graphList,visited,ans);
    return ans;
}
// TC - O(N) + O(2E) 
// SC - O(3N) stack space,visited,answer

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

    for(auto node:bfs(nodes,graphList))
        cout<<node<<" ";
    cout<<endl;

    for(auto node:dfs(nodes,graphList))
        cout<<node<<" ";
    cout<<endl;

    return 0;
}