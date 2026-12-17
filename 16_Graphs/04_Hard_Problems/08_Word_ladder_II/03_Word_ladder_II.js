//Problem Link : https://www.geeksforgeeks.org/problems/word-ladder-ii/1
const fs=require('fs');
let output=[];
const input=fs.readFileSync('input.txt','utf8').trim().split(/\s+/);

class Pair{
    constructor(first,second){
        this.first=first;
        this.second=second;
    }
}

function bfs(beginWord, endWord, wordList) {
    let n=wordList.length;
    let ans=[];
    let exist=new Set(wordList);
    let q=[];
    let front=0;
    let usedOnLevel=[beginWord];
    let level=0;

    q.push([beginWord]);

    while (front<q.length){
        let path=q[front++];
        if(path.length>level){
            level++;
            for(let it of usedOnLevel){
                exist.delete(it);
            }
            usedOnLevel=[];
        }
        let word=path[path.length-1];
        if(word==endWord){
            if(ans.length==0){
                ans.push(path);
            }
            else if(ans[0].length==path.length){
                ans.push(path);
            }
        }
        for(let i=0;i<word.length;i++) {
            let backtrack=word[i];
            let arr=word.split('');
            for (let ch=97;ch <=122;ch++) {
                arr[i]=String.fromCharCode(ch);
                let newWord=arr.join('');
                if(exist.has(newWord)){
                    path.push(newWord);
                    q.push([...path]);
                    usedOnLevel.push(newWord);
                    path.pop();
                }
            }
            arr[i]=backtrack;
        }
    }
    return ans;

}

function main(){
    const beginWord="hit";
    const endWord="cog";
    const wordList=["hot","dot","dog","lot","log","cog"];
    let ans=bfs(beginWord,endWord,wordList);
    for(let i=0;i<ans.length;i++){
        for(let j=0;j<ans[i].length;j++){
            output.push(ans[i][j]+" ");
        }
        output.push("\n");
    }
}


main();
fs.writeFileSync('output.txt', output.join(''));
