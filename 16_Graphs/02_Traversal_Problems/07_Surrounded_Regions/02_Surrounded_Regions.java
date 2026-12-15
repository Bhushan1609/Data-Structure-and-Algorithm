//Problem Link : https://leetcode.com/problems/surrounded-regions/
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

    static void bfs(char[][] board){
        int n=board.length;
        int m=board[0].length;
        ArrayList<ArrayList<Boolean>> visited=new ArrayList<>();
        for(int i=0;i<n;i++)
            visited.add(new ArrayList<>(Collections.nCopies(m,false)));// SC - O(n*m)
        Queue<Pair<Integer,Integer>>q=new ArrayDeque<>();

        for(int j=0;j<m;j++){
            if(board[0][j]=='O' && !visited.get(0).get(j)){
                q.offer(new Pair<>(0,j));
                visited.get(0).set(j,true);
            }
            if(board[n-1][j]=='O' && !visited.get(n-1).get(j)){
                q.offer(new Pair<>(n-1,j));
                visited.get(n-1).set(j,true);
            }
        }

        for(int i=0;i<n;i++){
            if(board[i][0]=='O' && !visited.get(i).get(0)){
                q.offer(new Pair<>(i,0));
                visited.get(i).set(0,true);
            }
            if(board[i][m-1]=='O' && !visited.get(i).get(m-1)){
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
                if(newx>=0 && newx<n && newy>=0 && newy<m && board[newx][newy]=='O' && !visited.get(newx).get(newy)){
                    q.offer(new Pair<>(newx,newy));
                    visited.get(newx).set(newy,true);
                }
            }
        }

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(board[i][j]=='O' && !visited.get(i).get(j))
                    board[i][j]='X';
            }
        }

        return;
    }

    public static void main(String[] args) throws IOException {
        System.setIn(new FileInputStream("input.txt"));
        System.setOut(new PrintStream("output.txt"));
        Scanner sc=new Scanner(System.in);
        String input_file=sc.nextLine();

        char[][] board={{'X','X','X','X'},{'X','O','O','X'},{'X','X','O','X'},{'X','O','X','X'}};

        bfs(board);

        for(int i=0;i<board.length;i++){
            for(int j=0;j<board[i].length;j++){
                System.out.print(board[i][j]+" ");
            }System.out.println();
        }
        sc.close();
    }
}