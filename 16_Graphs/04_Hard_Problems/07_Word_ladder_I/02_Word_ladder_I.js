//Problem Link : https://leetcode.com/problems/word-ladder/description/
const fs=require('fs');
let output=[];
const input=fs.readFileSync('input.txt','utf8').trim().split(/\s+/);

class Pair{
    constructor(first,second){
        this.first=first;
        this.second=second;
    }
}

function bfs(beginWord,endWord,wordList){
    let n=wordList.length;
    let exist=new Set(wordList);
    let q=[];
    let front=0;
    q.push([beginWord,1]);

    while(front<q.length){
        let [word,dist]=q[front++];
        if(word==endWord){
            return dist;
        }
        let arr=word.split('');
        for(let i=0;i<word.length;i++){
            let backtrack = arr[i];
            for(let ch='a';ch<='z';ch=String.fromCharCode(ch.charCodeAt(0)+1)){
                arr[i]=ch;
                let newWord=arr.join('');
                if(exist.has(newWord)) {
                    exist.delete(newWord);
                    q.push([newWord, dist + 1]);
                }
            }
            arr[i]=backtrack;
        }
    }
    return 0;
}

function main(){
    const beginWord="hit";
    const endWord="cog";
    const wordList=["hot","dot","dog","lot","log","cog"];
    output.push(bfs(beginWord,endWord,wordList)+"\n");
}


main();
fs.writeFileSync('output.txt', output.join(''));
