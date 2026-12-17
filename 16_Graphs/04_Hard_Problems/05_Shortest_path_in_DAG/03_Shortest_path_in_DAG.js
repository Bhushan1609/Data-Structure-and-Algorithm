//Problem Link : https://www.geeksforgeeks.org/problems/shortest-path-in-directed-acyclic-graph/1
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

    dfs(node,ans,visited){
        visited[node]=true;
        for(const edge of this.adjlist[node]){
            let adjNode=edge.first;
            if(!visited[adjNode]){
                this.dfs(adjNode,ans,visited);
            }
        }
        ans.push(node);
        return;
    }

    toposortdfs(){
        let ans=[];
        let visited=Array(this.nodes).fill(false); // SC - O(V)
        let dist=Array(this.nodes).fill(Infinity); // SC - O(V)

        for(let node=0;node<this.nodes;node++){
            if(!visited[node])
                this.dfs(node,ans,visited);
        }
        ans.reverse();
        dist[0]=0;
        for(let i=0;i<ans.length;i++){
            let node=ans[i];
            let weight_node=dist[node];
            if(weight_node==Infinity)
                continue;
            for(const edge of this.adjlist[node]){
                dist[edge.first]=Math.min(dist[edge.first],edge.second+weight_node);
            }
        }
        for(let node=0;node<this.nodes;node++){
            if(dist[node]==Infinity)
                dist[node]=-1;
        }
        return dist;
    }

    toposortbfs(){
        let ans=[];
        let visited=Array(this.nodes).fill(false); // SC - O(V)
        let indegree=Array(this.nodes).fill(0); // SC - O(V)
        let q=[];
        let front=0;

        for(let node=0;node<this.nodes;node++){
            for(const edge of this.adjlist[node]){
                let adjNode=edge.first;
                indegree[adjNode]++;
            }
        }

        for(let node=0;node<this.nodes;node++){
            if(indegree[node]==0)
                q.push(node);
        }

        while(front<q.length){
            let tempNode=q[front++];
            ans.push(tempNode);
            for(const edge of this.adjlist[tempNode]){
                let adjNode=edge.first;
                indegree[adjNode]--;
                if(indegree[adjNode]==0)
                    q.push(adjNode);
            }
        }

        return ans;
    }
}

function main(){

    let input=[[0,1,2],[0,2,1]];

    let nodes=4;

    const newGraph=new Graph(nodes,input,true,true);
    newGraph.printGraph();

    let ansdfs=newGraph.toposortdfs();

    for(let i=0;i<ansdfs.length;i++){
        output.push(ansdfs[i]+" ");
    }
    output.push("\n");
    // graph.bfs();
    // graph.dfs();
}


main();
fs.writeFileSync('output.txt', output.join(''));
