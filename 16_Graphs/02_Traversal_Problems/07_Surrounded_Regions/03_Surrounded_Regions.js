//Problem Link : https://leetcode.com/problems/surrounded-regions/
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

function bfs(board){
    let n=board.length;
    let m=board[0].length;
    let visited=Array.from({length:n},()=>Array(m).fill(false));// SC - O(n*m)
    let q=[];
    let front=0;

    for(let j=0;j<m;j++){
        if(board[0][j]=='O' && !visited[0][j]){
            q.push([0,j]);
            visited[0][j]=true;
        }
        if(board[n-1][j]=='O' && !visited[n-1][j]){
            q.push([n-1,j]);
            visited[n-1][j]=true;
        }
    }

    for(let i=0;i<n;i++){
        if(board[i][0]=='O' && !visited[i][0]){
            q.push([i,0]);
            visited[i][0]=true;
        }
        if(board[i][m-1]=='O' && !visited[i][m-1]){
            q.push([i,m-1]);
            visited[i][m-1]=true;
        }
    }

    while(front<q.length){                  // TC - O(n*m)
        let [x,y]=q[front++];
        for(let it=0;it<4;it++){
            let newx=x+movex[it];
            let newy=y+movey[it];
            if(newx>=0 && newx<n && newy>=0 && newy<m && board[newx][newy]=='O' && !visited[newx][newy]){
                q.push([newx,newy]);
                visited[newx][newy]=true;
            }
        }
    }

    for(let i=0;i<n;i++){
        for(let j=0;j<m;j++){
            if(board[i][j]=='O' && !visited[i][j])
                board[i][j]='X';
        }
    }

    return;
}

function main(){

    let board=[['X','X','X','X'],['X','O','O','X'],['X','X','O','X'],['X','O','X','X']];

    bfs(board);

    for(let i=0;i<board.length;i++){
        for(let j=0;j<board[0].length;j++){
            output.push(board[i][j]+" ");
        }output.push("\n");
    }
}


main();
fs.writeFileSync('output.txt', output.join(''));
