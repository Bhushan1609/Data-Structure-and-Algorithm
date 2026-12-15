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

function bfs(grid){
    let n=grid.length;
    let m=grid[0].length;
    let island=0;
    let visited=Array.from({length:n},()=>Array(m).fill(false));

    for(let i=0;i<n;i++){
        for(let j=0;j<m;j++){
            if(grid[i][j]=='1' && visited[i][j]==false){
                let q=[];
                let front=0;
                q.push([i,j]);
                visited[i][j]=true;
                island++;
                while(front<q.length){
                    let [x,y]=q[front++];
                    for(let it=0;it<4;it++){
                        let newx=x+movex[it];
                        let newy=y+movey[it];
                        if(newx>=0 && newx<n && newy>=0 && newy<m && grid[newx][newy]=='1' && visited[newx][newy]==false){
                            q.push([newx,newy]);
                            visited[newx][newy]=true;
                        }
                    }
                }
            }
        }
    }
    return island;
}

function main(){

    let grid=[['1','1','1','1','0'],['1','1','0','1','0'],['1','1','0','0','0'],['0','0','0','0','0']];
    output.push("Number of Island are : "+bfs(grid));
}


main();
fs.writeFileSync('output.txt', output.join(''));
