//Problem Link : https://leetcode.com/problems/flood-fill/description/
#include<bits/stdc++.h>
using namespace std;

void dfs(int i,int j,int intial_color,int new_color,vector<vector<int>>&ans,vector<vector<int>>&image){
    ans[i][j]=new_color;
    int n=image.size(),m=image[0].size();
    if(i+1<n && image[i+1][j]==intial_color && ans[i+1][j]==intial_color)
        dfs(i+1,j,intial_color,new_color,ans,image);
    if(i-1>=0 && image[i-1][j]==intial_color && ans[i-1][j]==intial_color)
        dfs(i-1,j,intial_color,new_color,ans,image);
    if(j+1<m && image[i][j+1]==intial_color && ans[i][j+1]==intial_color)
        dfs(i,j+1,intial_color,new_color,ans,image);
    if(j-1>=0 && image[i][j-1]==intial_color && ans[i][j-1]==intial_color)
        dfs(i,j-1,intial_color,new_color,ans,image);
}

vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
    vector<vector<int>>ans=image;
    int intial_color=image[sr][sc],new_color=color;
    if(intial_color==new_color)
        return image;
    dfs(sr,sc,intial_color,new_color,ans,image);
    return ans;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
    vector<vector<int>>image={{1,1,1},{1,1,0},{1,0,1}};
    for(auto &vec:floodFill(image,1,1,2)){
        for(auto &num:vec){
            cout<<num<<" ";
        }cout<<endl;
    }
    return 0;
}