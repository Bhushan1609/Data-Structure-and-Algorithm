//Problem Link : https://leetcode.com/problems/is-graph-bipartite/
#include<bits/stdc++.h>
using namespace std;

// bool dfs(int node,vector<int>&visited,int color,vector<int>graphList[]){
//     visited[node]=color;
//     for(auto &adjNode:graphList[node]){
//         if(visited[node]==visited[adjNode] && visited[adjNode]!=-1){
//             return false;
//         }else if(visited[adjNode]==-1){
//             if(dfs(adjNode,visited,!color,graphList)==false)
//                 return false;
//         }
//     }
//     return true;
// }

// bool isBipartite(vector<vector<int>>& graph) {
//     int nodes=graph.size();
//     vector<int>graphList[nodes];
//     vector<int>visited(nodes,-1);
//     for(int i=0;i<nodes;i++)
//         for(int j=0;j<graph[i].size();j++)
//             graphList[i].push_back(graph[i][j]);
        
//     for(int node=0;node<nodes;node++){
//         if(visited[node]==-1){
//             if(dfs(node,visited,0,graphList)==false)
//                 return false;
//         }
//     }
//     return true;
// }

bool isBipartite(vector<vector<int>>& graph) {
    int nodes=graph.size();
    vector<int>graphList[nodes];
    vector<int>visited(nodes,-1);
    queue<int>q;
    for(int i=0;i<nodes;i++)
        for(int j=0;j<graph[i].size();j++)
            graphList[i].push_back(graph[i][j]);
    
    for(int node=0;node<nodes;node++){
        if(visited[node]==-1){
            q.push(node);
            visited[node]=0;
            while(!q.empty()){
                int temp=q.front();
                q.pop();
                for(auto &adjNode:graphList[temp]){
                    if(visited[temp]==visited[adjNode] && visited[adjNode]!=-1){
                        return false;
                    }else if(visited[adjNode]==-1){
                        q.push(adjNode);
                        visited[adjNode]=!(visited[temp]);
                    }
                }
            }
        }
    }
    return true;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<int>>grid={{1,2,3},{0,2},{0,1,3},{0,2}};
    cout<<isBipartite(grid)<<endl;
    return 0;
}