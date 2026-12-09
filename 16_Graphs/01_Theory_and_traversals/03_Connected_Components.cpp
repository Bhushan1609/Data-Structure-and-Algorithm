#include<bits/stdc++.h>
using namespace std;

void createGraphMatrix(int nodes,int edges,vector<vector<int>>&graphMat){
    int a,b;
    for(int i=0;i<edges;i++){
        cout<<"Enter the nodes having the edge in between : ";
        cin>>a>>b;
        graphMat[a][b]++,graphMat[b][a]++;
    }
    return ;
}

void printGraphMatrix(int nodes,int edges,vector<vector<int>>&graphMat){
    for(int i=0;i<nodes+1;i++){
        for(int j=0;j<nodes+1;j++){
            cout<<graphMat[i][j]<<" ";
        }cout<<endl;
    }
    return ;
}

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

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    int nodes,edges;
    cin>>nodes>>edges;

    // Matrix Graph 
    vector<vector<int>>graphMat(nodes+1,vector<int>(nodes+1,0));
    createGraphMatrix(nodes,edges,graphMat);
    printGraphMatrix(nodes,edges,graphMat);


    // List Graph
    vector<int>graphList[nodes+1];
    createGraphList(nodes,edges,graphList);
    printGraphList(nodes,edges,graphList);
    return 0;
}