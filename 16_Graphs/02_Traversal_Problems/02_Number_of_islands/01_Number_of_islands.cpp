//Problem Link : https://leetcode.com/problems/number-of-islands/
#include<bits/stdc++.h>
using namespace std;

int movex[]={0,1,0,-1,-1,-1,1,1};
int movey[]={-1,0,1,0,-1,+1,1,-1};

int bfs(vector<vector<char>>&grid){
    int n=grid.size();
    int m=grid[0].size();
    int island=0;
    vector<vector<bool>>visited(n,vector<bool>(m,false)); // SC - O(n*m)
    
    for(int i=0;i<n;i++){               // O(n*m)
        for(int j=0;j<m;j++){
            if(grid[i][j]=='1' && !visited[i][j]){
                queue<pair<int,int>>q;                  // SC - O(n*m) worst case if all elemets are '1'
                q.push({i,j});
                visited[i][j]=true;
                island++;
                while(!q.empty()){
                    auto [x,y]=q.front();
                    q.pop();
                    for(int it=0;it<4;it++){
                        int newx=x+movex[it];
                        int newy=y+movey[it];
                        if(newx>=0 && newx<n && newy>=0 && newy<m && grid[newx][newy]=='1' && !visited[newx][newy]){
                            q.push({newx,newy});
                            visited[newx][newy]=true;
                        }
                    }
                }

            }
        }
    }

    return island;
}

int main(){
    #ifndef ONLINE_JUDGE
        freopen("input.txt","r",stdin);
        freopen("output.txt","w",stdout);
    #endif
        
    vector<vector<char>>input={
        {'1','1','1','1','0'},
        {'1','1','0','1','0'},
        {'1','1','0','0','0'},
        {'0','0','0','0','0'}
    };

    cout<<"Number of Island are : "<<bfs(input)<<endl;
    return 0;
}