#include<bits/stdc++.h>
using namespace std;

class Graph{
public:
    int nodes;
    bool directed,weighted; 
    vector<vector<pair<int,int>>>adjlist;

    Graph(int nodes,vector<vector<int>>input,bool directed=false,bool weighted=false){

        this->nodes=nodes;
        this->directed=directed;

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
};

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    int nodes=6;
    vector<vector<int>>input;
    input.push_back({1,4});
    input.push_back({1,2});
    input.push_back({2,5});
    input.push_back({2,3});
    input.push_back({3,5});
    input.push_back({4,5});

    Graph newGraph=Graph(nodes,input);
    newGraph.printGraph();
    return 0;
}