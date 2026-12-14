//Problem Link : https://www.naukri.com/code360/problems/alien-dictionary_630423?leftPanelTabValue=PROBLEM
#include<bits/stdc++.h>
using namespace std;

vector<int> topoSort(int k,vector<int>graphList[]){
    int nodes=k;
    vector<int>ans;
    vector<int>indegree(nodes,0);
    queue<int>q;
    for(int i=0;i<nodes;i++){
        for(auto &adjNode : graphList[i]){
            indegree[adjNode]++;
        }
    }
    for(int i=0;i<nodes;i++){
        if(indegree[i]==0){
            q.push(i);
        }
    }
    while(!q.empty()){
        int node=q.front();
        q.pop();
        ans.push_back(node);
        for(auto &adjNode:graphList[node]){
            indegree[adjNode]--;
            if(indegree[adjNode]==0){
                q.push(adjNode);
            }
        }
    }
    return ans;
}

string getAlienLanguage(vector<string> &dictionary, int k)
{
    vector<int>graphList[k];
    int n=dictionary.size();
    string ans="";
    for(int i=0;i<n-1;i++){
        string s1=dictionary[i];
        string s2=dictionary[i+1];
        int len=min(s1.size(),s2.size());
        for(int i=0;i<len;i++){
            if(s1[i]!=s2[i]){
                graphList[s1[i]-'a'].push_back(s2[i]-'a');
                break;
            }
        }
    }
    vector<int>vec=topoSort(k,graphList);
    for(auto i:vec){
        ans=ans+char(i+'a');
    }
    return ans;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<string>dictionary={"b","aa","aaa"};
    
    cout<<getAlienLanguage(dictionary,2)<<endl;
    return 0;
}