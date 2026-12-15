//Problem Link : https://leetcode.com/problems/number-of-enclaves/
import java.io.*;
import java.util.*;

class Pair<T,U>{
    T first;
    U second;
    Pair(T first,U second) {
        this.first=first;
        this.second=second;
    }
}

public class Java{
    static int[] movex={0,1,0,-1,-1,-1,1,1};
    static int[] movey={-1,0,1,0,-1,+1,1,-1};

    static int bfs(int[][] grid){
        int n=grid.length;
        int m=grid[0].length;
        int ans=0;
        ArrayList<ArrayList<Boolean>> visited=new ArrayList<>();
        for(int i=0;i<n;i++)
            visited.add(new ArrayList<>(Collections.nCopies(m,false)));// SC - O(n*m)
        Queue<Pair<Integer,Integer>>q=new ArrayDeque<>();

        for(int j=0;j<m;j++){
            if(grid[0][j]==1 && !visited.get(0).get(j)){
                q.offer(new Pair<>(0,j));
                visited.get(0).set(j,true);
            }
            if(grid[n-1][j]==1 && !visited.get(n-1).get(j)){
                q.offer(new Pair<>(n-1,j));
                visited.get(n-1).set(j,true);
            }
        }

        for(int i=0;i<n;i++){
            if(grid[i][0]==1 && !visited.get(i).get(0)){
                q.offer(new Pair<>(i,0));
                visited.get(i).set(0,true);
            }
            if(grid[i][m-1]==1 && !visited.get(i).get(m-1)){
                q.offer(new Pair<>(i,m-1));
                visited.get(i).set(m-1,true);
            }
        }

        while(!q.isEmpty()){                  // TC - O(n*m)
            Pair<Integer,Integer> temp=q.peek();
            q.poll();
            int x=temp.first;
            int y=temp.second;
            for(int it=0;it<4;it++){
                int newx=x+movex[it];
                int newy=y+movey[it];
                if(newx>=0 && newx<n && newy>=0 && newy<m && grid[newx][newy]==1 && !visited.get(newx).get(newy)){
                    q.offer(new Pair<>(newx,newy));
                    visited.get(newx).set(newy,true);
                }
            }
        }

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid[i][j]==1 && !visited.get(i).get(j))
                    ans++;
            }
        }

        return ans;
    }

    public static void main(String[] args) throws IOException {
        System.setIn(new FileInputStream("input.txt"));
        System.setOut(new PrintStream("output.txt"));
        Scanner sc=new Scanner(System.in);
        String input_file=sc.nextLine();

        int[][] grid={{0,0,0,0},{1,0,1,0},{0,1,1,0},{0,0,0,0}};

        System.out.print(bfs(grid));

        sc.close();
    }
}