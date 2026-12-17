//Problem Link : https://www.naukri.com/code360/problems/alien-dictionary_630423?leftPanelTabValue=PROBLEM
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

        for(let node=0;node<this.nodes;node++){
            if(!visited[node])
                this.dfs(node,ans,visited);
        }
        ans.reverse();
        return ans;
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

    let words=["baa","abcd","abca","cab","cad"];

    let nodes=4;
    let input=[];
    for(let i=0;i<words.length-1;i++){
        let s1=words[i];
        let s2=words[i+1];
        let len=Math.min(s1.length,s2.length);
        for(let j=0;j<len;j++){
            if(s1[j]!=s2[j]){
                input.push([s1[j].charCodeAt(0)-'a'.charCodeAt(0),s2[j].charCodeAt(0)-'a'.charCodeAt(0)]);
                break;
            }
        }
    }

    const newGraph=new Graph(nodes,input,true);
    newGraph.printGraph();

    let ansbfs=newGraph.toposortbfs();
    
    for(const it of ansbfs){
        output.push(String.fromCharCode(it + 97) + " ");
    }
    output.push("\n");
    // graph.bfs();
    // graph.dfs();
}


main();
fs.writeFileSync('output.txt', output.join(''));
