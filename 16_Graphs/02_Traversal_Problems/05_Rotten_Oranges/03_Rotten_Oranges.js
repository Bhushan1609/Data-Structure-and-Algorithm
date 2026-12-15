//Problem Link : https://leetcode.com/problems/rotting-oranges/description/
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
    let q=[];                       // SC- O(n*m)
    let front=0;
    
    for(let i=0;i<n;i++){               // O(n*m)
        for(let j=0;j<m;j++){
            if(grid[i][j]==2){
                q.push([[i,j],0]);
            }
        }
    }

    while(front<q.length){                      // O(n*m)
        let [[x,y],time]=q[front++];
        ans=Math.max(ans,time);
        for(let it=0;it<4;it++){
            let newx=x+movex[it];
            let newy=y+movey[it];
            if(newx>=0 && newx<n && newy>=0 && newy<m && grid[newx][newy]==1){
                q.push([[newx,newy],time+1]);
                grid[newx][newy]=2;
            }
        }
    }

    for(let i=0;i<n;i++){               // O(n*m)
        for(let j=0;j<m;j++){
            if(grid[i][j]==1)
                ans=-1;
        }
    }
    return ans;
}

function main(){

    let grid=[[2,1,1],[1,1,0],[0,1,1]];
    output.push(bfs(grid));
}


main();
fs.writeFileSync('output.txt', output.join(''));
