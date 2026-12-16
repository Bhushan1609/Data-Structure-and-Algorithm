//Problem Link : https://leetcode.com/problems/is-graph-bipartite/
const fs=require('fs');
let output=[];
const input=fs.readFileSync('input.txt','utf8').trim().split(/\s+/);

class Pair{
    constructor(first,second){
        this.first=first;
        this.second=second;
    }
}

class Graph {
    _bfs=[];
    _dfs=[];
    constructor(nodes,input,directed=false,weighted=false){
        this._bfs=[];
        this.nodes=nodes;
        this.directed=directed;
        this.weighted=weighted;

        // SC - O(V)+O(E)
        this.adjlist=Array.from({length:nodes},()=>[]);

        // TC - O(V)for resize + O(E) for iterating over input 
        for(const iterator of input){
            let u=iterator[0];
            let v=iterator[1];
            let wt=(weighted)?iterator[2]:0;
            this.adjlist[u].push(new Pair(v,wt));
            if(!directed)
                this.adjlist[v].push(new Pair(u,wt));
        }
    }

    // TC - O(V) + O(2E)
    printGraph(){
        for(let node=0;node<this.nodes;node++){
            output.push("{"+node+"} : [");
            for(const edge of this.adjlist[node])
                output.push("{"+edge.first+","+edge.second+"} ");
            output.push("]\n");
        }
    }

    bfs(){
        let visited=Array(this.nodes).fill(false); // SC - O(V)
        for(let node=0;node<this.nodes;node++){  // TC - O(V)+O(E)
            if(visited[node]==false){
                let q=[];
                q.push(node);                   // SC - O(V)
                let front=0;
                visited[node]=true;
                while(front<q.length){
                    let frontNode=q[front++];
                    this._bfs.push(frontNode);
                    for(const edge of this.adjlist[frontNode]){
                        if(visited[edge.first]==false){
                            q.push(edge.first);
                            visited[edge.first]=true;
                        }
                    }
                }
            }
        }
        this.print(this._bfs);
        return ;
    }

    dfs_rec(node,visited){
        visited[node]=true;
        this._dfs.push(node);
        for(const edge of this.adjlist[node]){
            if(visited[edge.first]==false){
                this.dfs_rec(edge.first,visited);
            }
        }
    }

    dfs(){
        let visited=Array(this.nodes).fill(false); // SC - O(V)
        for(let node=0;node<this.nodes;node++){  // TC - O(V)+O(E)
            if(visited[node]==false){
                this.dfs_rec(node,visited);     // SC - O(V for stack) 
            }
        }
        this.print(this._dfs);
        return ;
    }

    print(vec){
        for(const iterator of vec){
            output.push(iterator+" ");
        }
        output.push("\n");
    }

    bipartite(){
        let visited=Array(this.nodes).fill(-1); // SC - O(V)
        let q=[];
        let front=0;
        for(let node=0;node<this.nodes;node++){
            if(visited[node]==-1){
                q.push(node);
                visited[node]=0;
                while(front<q.length){
                    let tempNode=q[front++];
                    for(const edge of this.adjlist[tempNode]){
                        let adjNode=edge.first;
                        if(visited[adjNode]==-1){
                            q.push(adjNode);
                            visited[adjNode]=!(visited[tempNode]);
                        }else{
                            if(visited[tempNode]==visited[adjNode]){
                                return false;
                            }
                        }
                    }
                }
            }
        }
        return true;
    }
}

function main(){

    let graph=[[1,2,3],[0,2],[0,1,3],[0,2]];

    let nodes=graph.length;
    let input=[];
    for(let i=0;i<nodes;i++){
        for(const iterator of graph[i]){
            input.push([i,iterator]);
        }
    }

    const newGraph=new Graph(nodes,input,true);
    newGraph.printGraph();
    // graph.bfs();
    // graph.dfs();
    output.push(newGraph.bipartite()+"\n");
}


main();
fs.writeFileSync('output.txt', output.join(''));
