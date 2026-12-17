//Problem Link : https://leetcode.com/problems/find-eventual-safe-states/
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

    bool dfs(int node,vector<bool>&visited,vector<bool>&pathVisited,vector<int>&safe){
        visited[node]=true;
        pathVisited[node]=true;

        for(auto [adjNode,wt]:adjlist[node]){
            if(visited[adjNode]){
                if(pathVisited[adjNode])
                    return true;
            }else{
                if(dfs(adjNode,visited,pathVisited,safe)==true)
                    return true;
            }
        }

        safe[node]=1;
        pathVisited[node]=false;
        return false;
    }

    vector<int> eventualSafeNodes(){
        vector<bool>visited(nodes,false),pathVisited(nodes,false);
        vector<int>safe(nodes,0);
        vector<int>ans;
        for(int node=0;node<nodes;node++){
            if(!visited[node]){
                dfs(node,visited,pathVisited,safe); 
            }
        }
        
        for(int node=0;node<nodes;node++){
            if(safe[node])
                ans.push_back(node);
        }

        return ans;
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
        vector<bool>visited(nodes,false);

        for(int node=0;node<nodes;node++){
            if(!visited[node])
                dfs(node,ans,visited);
        }
        reverse(ans.begin(),ans.end());
        return ans;
    }

    vector<int> toposortbfs(){
        vector<int>safe;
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
            safe.push_back(tempNode);
            for(auto [adjNode,wt]:adjlist[tempNode]){
                indegree[adjNode]--;
                if(indegree[adjNode]==0)
                    q.push(adjNode);
            }
        }

        sort(safe.begin(),safe.end());
        return safe;
    }
};

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    vector<vector<int>>graph={{1,2},{2,3},{5},{0},{5},{},{}};

    int nodes=graph.size();
    vector<vector<int>>input;
    for(int i=0;i<graph.size();i++){
        for(auto &it:graph[i]){
            input.push_back({it,i}); // reverse the edge for toposort if you want 
                                    // to perform eventualSafeNodes method just reverse the edges
        }
    }

    Graph newGraph=Graph(nodes,input,true);
    newGraph.printGraph();

    for(auto &num:newGraph.toposortbfs())
        cout<<num<<" ";
    cout<<endl;


    // newGraph.bfs();
    // newGraph.dfs();
    return 0;
}