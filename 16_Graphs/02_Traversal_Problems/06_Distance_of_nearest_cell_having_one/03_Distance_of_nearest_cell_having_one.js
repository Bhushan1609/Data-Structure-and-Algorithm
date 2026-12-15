//Problem Link : https://leetcode.com/problems/number-of-islands/
const fs=require('fs');
let output=[];
const input=fs.readFileSync('input.txt','utf8').trim().split(/\s+/);

class Pair{
    constructor(first,second){
        this.first=first;
        this.second=second;
    }
}
let movex=[0,1,0,-1,-1,-1,1,1];
let movey=[-1,0,1,0,-1,+1,1,-1];

function bfs(mat){
    let n=mat.length;
    let m=mat[0].length;
    let visited=Array.from({length:n},()=>Array(m).fill(false));// SC - O(n*m)
    let q=[];
    let front=0;
    let ans=mat;// SC - O(n*m)

    for(let i=0;i<n;i++){// TC - O(n*m)
        for(let j=0;j<m;j++){
            if(mat[i][j]==0){
                q.push([[i,j],0]);
                visited[i][j]=true;
            }
        }
    }

    while(front<q.length){// TC - O(n*m)
        let [[x,y],dist]=q[front++];
        ans[x][y]=dist;
        for(let it=0;it<4;it++){
            let newx=x+movex[it];
            let newy=y+movey[it];
            if(newx>=0 && newx<n && newy>=0 && newy<m && mat[newx][newy]==1 && !visited[newx][newy]){
                q.push([[newx,newy],dist+1]);
                visited[newx][newy]=true;
            }
        }
    }
    
    return mat;
}

function main(){

    let mat=[[0,0,0],[0,1,0],[0,0,0]];

    mat=bfs(mat);

    for(let i=0;i<mat.length;i++){
        for(let j=0;j<mat[0].length;j++){
            output.push(mat[i][j]+" ");
        }output.push("\n");
    }
}


main();
fs.writeFileSync('output.txt', output.join(''));
