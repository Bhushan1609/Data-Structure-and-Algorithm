//Problem Link : https://leetcode.com/problems/word-ladder/description/
#include<bits/stdc++.h>
using namespace std;

int bfs(string beginWord,string endWord,vector<string>&wordList){
    int n=wordList.size();
    set<string>exist(begin(wordList),end(wordList));
    queue<pair<string,int>>q;

    q.push({beginWord,1});

    while(!q.empty()){
        auto [word,dist]=q.front();
        q.pop();
        if(word==endWord)
            return dist;
        for(int i=0;i<word.size();i++){
            char backtrack=word[i];
            for(char ch='a';ch<='z';ch++){
                word[i]=ch;
                if(exist.find(word)!=exist.end()){
                    q.push({word,dist+1});
                    exist.erase(word);
                }
            }
            word[i]=backtrack;
        }
    }
    return 0;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    string beginWord="hit";
    string endWord="cog";
    vector<string>wordList={"hot","dot","dog","lot","log","cog"};
    cout<<bfs(beginWord,endWord,wordList)<<endl;
    return 0;
}