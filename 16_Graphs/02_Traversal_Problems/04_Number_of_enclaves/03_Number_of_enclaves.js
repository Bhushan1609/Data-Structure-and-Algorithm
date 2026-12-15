//Problem Link : https://leetcode.com/problems/number-of-enclaves/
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

function bfs(grid){
    let n=grid.length;
    let m=grid[0].length;
    let ans=0;
    let visited=Array.from({length:n},()=>Array(m).fill(false));// SC - O(n*m)
    let q=[];
    let front=0;

    for(let j=0;j<m;j++){
        if(grid[0][j]==1 && !visited[0][j]){
            q.push([0,j]);
            visited[0][j]=true;
        }
        if(grid[n-1][j]==1 && !visited[n-1][j]){
            q.push([n-1,j]);
            visited[n-1][j]=true;
        }
    }

    for(let i=0;i<n;i++){
        if(grid[i][0]==1 && !visited[i][0]){
            q.push([i,0]);
            visited[i][0]=true;
        }
        if(grid[i][m-1]==1 && !visited[i][m-1]){
            q.push([i,m-1]);
            visited[i][m-1]=true;
        }
    }

    while(front<q.length){                  // TC - O(n*m)
        let [x,y]=q[front++];
        for(let it=0;it<4;it++){
            let newx=x+movex[it];
            let newy=y+movey[it];
            if(newx>=0 && newx<n && newy>=0 && newy<m && grid[newx][newy]==1 && !visited[newx][newy]){
                q.push([newx,newy]);
                visited[newx][newy]=true;
            }
        }
    }

    for(let i=0;i<n;i++){
        for(let j=0;j<m;j++){
            if(grid[i][j]==1 && !visited[i][j])
                ans++;
        }
    }

    return ans;
}

function main(){

    let grid=[[0,0,0,0],[1,0,1,0],[0,1,1,0],[0,0,0,0]];
    output.push(bfs(grid));
}


main();
fs.writeFileSync('output.txt', output.join(''));
