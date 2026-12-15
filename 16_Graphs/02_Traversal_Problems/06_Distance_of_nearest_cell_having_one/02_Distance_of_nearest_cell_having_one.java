//Problem Link : https://leetcode.com/problems/01-matrix/description/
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

    static int[][] bfs(int[][] mat){
        int n=mat.length;
        int m=mat[0].length;
        ArrayList<ArrayList<Boolean>> visited=new ArrayList<>();
        for(int i=0;i<n;i++)
            visited.add(new ArrayList<>(Collections.nCopies(m,false)));// SC - O(n*m)
        Queue<Pair<Pair<Integer,Integer>,Integer>>q=new ArrayDeque<>();
        int[][] ans=mat;// SC - O(n*m)

        for(int i=0;i<n;i++){// TC - O(n*m)
            for(int j=0;j<m;j++){
                if(mat[i][j]==0){
                    q.offer(new Pair<>(new Pair<>(i,j),0));
                    visited.get(i).set(j,true);
                }
            }
        }

        while(!q.isEmpty()){// TC - O(n*m)
            Pair<Pair<Integer,Integer>,Integer>temp=q.peek();
            q.poll();
            int x=temp.first.first;
            int y=temp.first.second;
            int dist=temp.second;
            ans[x][y]=dist;
            for(int it=0;it<4;it++){
                int newx=x+movex[it];
                int newy=y+movey[it];
                if(newx>=0 && newx<n && newy>=0 && newy<m && mat[newx][newy]==1 && !visited.get(newx).get(newy)){
                    q.offer(new Pair<>(new Pair<>(newx,newy),dist+1));
                    visited.get(newx).set(newy,true);
                }
            }
        }

        return ans;
    }

    public static void main(String[] args) throws IOException {
        System.setIn(new FileInputStream("input.txt"));
        System.setOut(new PrintStream("output.txt"));
        Scanner sc=new Scanner(System.in);
        String input_file=sc.nextLine();

        int[][] mat={
            {0,0,0},
            {0,1,0},
            {0,0,0}
        };

        int [][]ans=bfs(mat);

        for(int i=0;i<ans.length;i++){
            for(int j=0;j<ans[i].length;j++){
                System.out.print(ans[i][j]+" ");
            }System.out.println();
        }
        sc.close();
    }
}