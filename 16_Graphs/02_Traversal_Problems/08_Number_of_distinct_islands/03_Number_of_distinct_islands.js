//Problem Link : https://algo.monster/liteproblems/694
const fs=require('fs');
let output=[];
const input=fs.readFileSync('input.txt','utf8').trim().split(/\s+/);

class Pair{
    constructor(first,second){
        this.first=first;
        this.second=second;
    }
}

class Set{
    constructor(){
        this.elements=[];
    }

    equals(a,b){
        if(a.length !== b.length) return false;
        for(let i=0;i<a.length;i++){
            if(a[i][0] !== b[i][0] || a[i][1] !== b[i][1])
                return false;
        }
        return true;
    }

    add(coordinates){
        if(!this.elements.some(x=>this.equals(x,coordinates))){
            this.elements.push(coordinates);
        }
    }

    get size(){
        return this.elements.length;
    }
}

let movex=[0,1,0,-1,-1,-1,1,1];
let movey=[-1,0,1,0,-1,+1,1,-1];

function dfs(i,j,base_i,base_j,visited,grid,coordinates){
    coordinates.push([i-base_i,j-base_j]);
    for(let it=0;it<4;it++){
        let newi=i+movex[it];
        let newj=j+movey[it];
        if(newi>=0 && newi<grid.length && newj>=0 && newj<grid[0].length && grid[newi][newj]==1 && !visited[newi][newj]){
            visited[newi][newj]=true;
            dfs(newi,newj,base_i,base_j,visited,grid,coordinates);
        }
    }
}

function solve(grid){
    let n=grid.length;
    let m=grid[0].length;
    
    let visited=Array.from({length:n},()=>Array(m).fill(false));// SC - O(n*m)
    let uniques=new Set();

    for(let i=0;i<n;i++){
        for(let j=0;j<m;j++){
            if(grid[i][j]==1 && !visited[i][j]){
                let coordinates=[];
                visited[i][j]=true;
                dfs(i,j,i,j,visited,grid,coordinates);
                uniques.add(coordinates);
            }
        }
    }

    return uniques.size;
}

function main(){

    let grid=[[1,1,0,1,1],[1,0,0,1,0],[0,0,0,0,0],[1,0,1,1,0]];
    output.push(solve(grid));
}


main();
fs.writeFileSync('output.txt', output.join(''));
