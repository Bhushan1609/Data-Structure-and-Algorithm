//Problem Link : https://www.geeksforgeeks.org/problems/word-ladder-ii/1
#include<bits/stdc++.h>
using namespace std;

vector<vector<string>> bfs(string beginWord,string endWord,vector<string>&wordList){
    int n=wordList.size();
    vector<vector<string>>ans;
    set<string>exist(begin(wordList),end(wordList));
    queue<vector<string>>q;
    vector<string>usedOnLevel={beginWord};
    int level=0;

    q.push({beginWord});

    while(!q.empty()){
        auto path=q.front();
        q.pop();

        if(path.size()>level){
            level++;
            for(auto it:usedOnLevel)
                exist.erase(it);
            usedOnLevel.clear();
        }
        string word=path.back();
        if(word==endWord){
            if(ans.size()==0){
                ans.push_back(path);
            }else if(ans[0].size()==path.size()){
                ans.push_back(path);
            }
        }

        for(int i=0;i<word.size();i++){
            char backtrack=word[i];
            for(char ch='a';ch<='z';ch++){
                word[i]=ch;
                if(exist.find(word)!=exist.end()){
                    path.push_back(word);
                    q.push(path);
                    usedOnLevel.push_back(word);
                    path.pop_back();
                }
            }
            word[i]=backtrack;
        }
    }
    return ans;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif

    string beginWord="hit";
    string endWord="cog";
    vector<string>wordList={"hot","dot","dog","lot","log","cog"};
    for(auto &vec:bfs(beginWord,endWord,wordList)){
        for(auto &num:vec){
            cout<<num<<" ";
        }cout<<endl;
    }
    return 0;
}