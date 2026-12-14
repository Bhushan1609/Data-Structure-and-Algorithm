//Problem Link : https://www.geeksforgeeks.org/problems/number-of-provinces/1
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
        let connected_components=0;
        let visited=Array(this.nodes).fill(false); // SC - O(V)
        for(let node=0;node<this.nodes;node++){  // TC - O(V)+O(E)
            if(visited[node]==false){
                connected_components++;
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
        // this.print(this._bfs);
        return connected_components;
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
        let connected_components=0;
        let visited=Array(this.nodes).fill(false); // SC - O(V)
        for(let node=0;node<this.nodes;node++){  // TC - O(V)+O(E)
            if(visited[node]==false){
                connected_components++;
                this.dfs_rec(node,visited);     // SC - O(V for stack) 
            }
        }
        // this.print(this._dfs);
        return connected_components;
    }

    print(vec){
        for(const iterator of vec){
            output.push(iterator+" ");
        }
        output.push("\n");
    }
}

function main(){

    let nodes=5;
    let input=[[0,1],[2,1],[3,1]];

    const graph=new Graph(nodes,input,false);
    graph.printGraph();
    output.push("Number of Connected Components are : "+graph.bfs()+"\n");
    output.push("Number of Connected Components are : "+graph.dfs()+"\n");
}


main();
fs.writeFileSync('output.txt', output.join(''));
