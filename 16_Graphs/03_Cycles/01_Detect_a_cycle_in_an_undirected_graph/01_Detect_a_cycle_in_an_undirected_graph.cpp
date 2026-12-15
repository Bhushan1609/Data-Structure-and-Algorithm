//Problem Link : https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1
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
    void bfs(){
        _bfs.clear();
        vector<bool>visited(nodes,false); // SC - O(V)
        for(int node=0;node<nodes;node++){  // TC - O(V)+O(E)
            if(!visited[node]){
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
        print(_bfs);
        return ;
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

    void dfs(){
        _dfs.clear();   
        vector<bool>visited(nodes,false); // SC - O(V)
        for(int node=0;node<nodes;node++){  // TC - O(V)+O(E)
            if(!visited[node]){
                dfs_rec(node,visited);  // SC - O(V for stack) 
            }
        }
        print(_dfs);
        return ;
    }

    void print(vector<int>&vec){
        for(auto &num:vec)
            cout<<num<<" ";
        cout<<endl;
    }

    bool cycle(){
        vector<bool>visited(nodes,false);                   // SC - O(V)
        queue<pair<int,int>>q;
        for(int node=0;node<nodes;node++){              // O(V)
            if(!visited[node]){
                q.push({node,-1});
                visited[node]=true;
                while(!q.empty()){                      // O(2E)
                    auto [tempNode,parent]=q.front();
                    q.pop();
                    for(auto [adjNode,wt]:adjlist[tempNode]){
                        if(!visited[adjNode]){
                            q.push({adjNode,tempNode});
                            visited[adjNode]=true;
                        }else{
                            if(parent !=-1 && parent!=adjNode){
                                return true;
                            }
                        }
                    }
                }
            }
        }
        return false;
    }
};

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    vector<vector<int>>adj={{1},{0,2},{1,3},{2,4},{3}};

    int nodes=adj.size();
    vector<vector<int>>input;
    for(int i=0;i<adj.size();i++){
        for(auto &it:adj[i]){
            input.push_back({i,it});
        }
    }

    Graph newGraph=Graph(nodes,input,true);
    newGraph.printGraph();
    cout<<newGraph.cycle()<<endl;
    return 0;
}