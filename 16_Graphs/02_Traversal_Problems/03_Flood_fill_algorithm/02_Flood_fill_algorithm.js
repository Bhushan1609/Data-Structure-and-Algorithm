//Problem Link : https://leetcode.com/problems/flood-fill/description/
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

function bfs(image,sr,sc,color){
    let n=image.length;
    let m=image[0].length;
    let visited=Array.from({length:n},()=>Array(m).fill(false));
    let ans=image.map(row=>[...row]);//create seperate copy in terms of memory
    let q=[];
    let front=0;
    q.push([sr,sc]);
    visited[sr][sc]=true;
    while(front<q.length){
        let [x,y]=q[front++];
        ans[x][y]=color;
        for(let it=0;it<4;it++){
            let newx=x+movex[it];
            let newy=y+movey[it];
            if(newx>=0 && newx<n && newy>=0 && newy<m && image[newx][newy]==image[sr][sc] && visited[newx][newy]==false){
                q.push([newx,newy]);
                visited[newx][newy]=true;
            }
        }
    }
    return ans;
}

function main(){

    let image=[[1,1,1],[1,1,0],[1,0,1]];
    let sr=1,sc=1,color=2;
    let ans=bfs(image,sr,sc,color);
    for(let i=0;i<ans.length;i++){
        for(let j=0;j<ans[i].length;j++){
            output.push(ans[i][j]+" ");
        }output.push("\n");
    }
}


main();
fs.writeFileSync('output.txt', output.join(''));
