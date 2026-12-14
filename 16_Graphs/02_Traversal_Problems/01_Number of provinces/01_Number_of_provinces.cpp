//Problem Link : https://www.geeksforgeeks.org/problems/number-of-provinces/1
#include<bits/stdc++.h>
using namespace std;

class Graph{
public:
    int nodes;
    bool directed,weighted; 
    vector<vector<pair<int,int>>>adjlist;
    vector<int>_bfs,_dfs;

    Graph(int nodes,vector<vector<int>>input,bool directed=false,bool weighted=false){

        this->nodes=nodes;
        this->directed=directed;
        this->weighted=weighted;

        // SC - O(V)+O(E)
        adjlist.resize(nodes);             

        // TC - O(V)for resize + O(E) for iterating over input 
        for(auto &iterator:input){
            int u=iterator[0];
            int v=iterator[1];
            int wt=(weighted?iterator[2]:0);
            adjlist[u].push_back({v,wt});
            if(!directed)
                adjlist[v].push_back({u,wt});
        }
    }

    // TC - O(V) + O(2E)
    void printGraph(){                                                              
        for(int node=0;node<nodes;node++){
            cout<<"{"<<node<<"} : [";
            for(auto &[adjNode,weight]:adjlist[node])
                cout<<"{"<<adjNode<<","<<weight<<"} ";
            cout<<"]"<<endl;
        }
    }

    // TC - O(V+E)
    // SC - O(2V)
    int bfs(){
        int connected_components=0;
        _bfs.clear();
        vector<bool>visited(nodes,false); // SC - O(V)
        for(int node=0;node<nodes;node++){  // TC - O(V)+O(E)
            if(!visited[node]){
                connected_components++;
                queue<int>q;            // SC - O(V)
                q.push(node);
                visited[node]=true;
                while(!q.empty()){
                    int frontNode=q.front();
                    _bfs.push_back(frontNode);
                    q.pop();
                    for(auto &[adjNode,wt]:adjlist[frontNode]){
                        if(!visited[adjNode]){
                            q.push(adjNode);
                            visited[adjNode]=true;
                        }
                    }
                }
            }
        }
        // print(_bfs);
        return connected_components;
    }

    void dfs_rec(int node,vector<bool>&visited){
        visited[node]=true;
        _dfs.push_back(node);
        for(auto &[adjNode,wt]:adjlist[node]){
            if(!visited[adjNode]){
                dfs_rec(adjNode,visited);
            }
        }
    }

    int dfs(){
        int connected_components=0;
        _dfs.clear();   
        vector<bool>visited(nodes,false); // SC - O(V)
        for(int node=0;node<nodes;node++){  // TC - O(V)+O(E)
            if(!visited[node]){
                connected_components++;
                dfs_rec(node,visited);  // SC - O(V for stack) 
            }
        }
        //print(_dfs);
        return connected_components;
    }

    void print(vector<int>&vec){
        for(auto &num:vec)
            cout<<num<<" ";
        cout<<endl;
    }
};

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    int nodes=5;
    vector<vector<int>>input={{0,1},{2,1},{3,4}};

    Graph newGraph=Graph(nodes,input);
    newGraph.printGraph();
    cout<<"Number of Connected Components are : "<<newGraph.bfs()<<endl;
    cout<<"Number of Connected Components are : "<<newGraph.dfs()<<endl;
    return 0;
}