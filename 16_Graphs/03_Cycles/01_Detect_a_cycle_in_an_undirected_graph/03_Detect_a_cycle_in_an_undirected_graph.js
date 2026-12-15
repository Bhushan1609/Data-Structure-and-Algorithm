//Problem Link : https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1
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

    cycle(){
        let visited=Array(this.nodes).fill(false); // SC - O(V)
        for(let node=0;node<this.nodes;node++){     // TC - O(V)
            if(!visited[node]){
                let q=[];
                let front=0;
                q.push([node,-1]);
                visited[node]=true;
                while(front<q.length){      // O(2E)
                    let [tempNode,parent]=q[front++];
                    for(const edge of this.adjlist[tempNode]){
                        if(!visited[edge.first]){
                            q.push([edge.first,tempNode]);
                            visited[edge.first]=true;
                        }else{
                            if(parent != -1 && parent!=edge.first){
                                return true;
                            }
                        }
                    }
                }
            }
        }
        return false;
    }
}

function main(){

    let adj=[[1],[0,2],[1,3],[2,4],[3]];

    let nodes=adj.length;
    let input=[];
    for(let i=0;i<nodes;i++){
        for(const iterator of adj[i]){
            input.push([i,iterator]);
        }
    }

    const graph=new Graph(nodes,input,true);
    graph.printGraph();
    // graph.bfs();
    // graph.dfs();
    output.push(graph.cycle());
}


main();
fs.writeFileSync('output.txt', output.join(''));
