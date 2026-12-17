//Problem Link : https://www.geeksforgeeks.org/problems/shortest-path-in-directed-acyclic-graph/1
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

    void dfs(int node,vector<int>&ans,vector<bool>&visited){
        visited[node]=true;
        for(auto [adjNode,wt]:adjlist[node]){
            if(!visited[adjNode]){
                dfs(adjNode,ans,visited);
            }
        }
        ans.push_back(node);
        return;
    }

    vector<int> toposortdfs(){
        vector<int>ans;
        vector<int>dist(nodes,INT_MAX);
        vector<bool>visited(nodes,false);

        for(int node=0;node<nodes;node++){
            if(!visited[node])
                dfs(node,ans,visited);
        }
        reverse(ans.begin(),ans.end());
        dist[0]=0;
        for(int i=0;i<ans.size();i++){
            int node=ans[i];
            int weight_node=dist[node];
            if(weight_node==INT_MAX)
                continue;
            for(auto [adjNode,wt]:adjlist[node]){
                dist[adjNode]=min(dist[adjNode],wt+weight_node);
            }
        }
        for(int node=0;node<nodes;node++){
            if(dist[node]==INT_MAX)
                dist[node]=-1;
        }
        return dist;
    }

    vector<int> toposortbfs(){
        vector<int>ans;
        vector<bool>visited(nodes,false);
        vector<int>indegree(nodes,0);
        queue<int>q;

        for(int node=0;node<nodes;node++){
            for(auto [adjNode,wt]:adjlist[node]){
                indegree[adjNode]++;
            }
        }

        for(int node=0;node<nodes;node++){
            if(indegree[node]==0)
                q.push(node);
        }

        while(!q.empty()){
            auto tempNode=q.front();
            q.pop();
            ans.push_back(tempNode);
            for(auto [adjNode,wt]:adjlist[tempNode]){
                indegree[adjNode]--;
                if(indegree[adjNode]==0)
                    q.push(adjNode);
            }
        }

        return ans;
    }
};

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    vector<vector<int>>input={{0,1,2},{0,2,1}};

    int nodes=4;
    
    Graph newGraph=Graph(nodes,input,true,true);
    newGraph.printGraph();


    for(auto &num:newGraph.toposortdfs())
        cout<<num<<" ";
    cout<<endl;

    // newGraph.bfs();
    // newGraph.dfs();
    return 0;
}