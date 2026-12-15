//Problem Link : https://leetcode.com/problems/number-of-islands/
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
        static int bfs(ArrayList<ArrayList<Character>>grid){
            int n=grid.size();
            int m=grid.get(0).size();
            int island=0;
            ArrayList<ArrayList<Boolean>> visited=new ArrayList<>();
            for(int i=0;i<n;i++)
                visited.add(new ArrayList<>(Collections.nCopies(m,false)));

            for(int i=0;i<n;i++){
                for(int j=0;j<m;j++){
                    if(grid.get(i).get(j)=='1' && visited.get(i).get(j)==false){
                        Queue<Pair<Integer,Integer>>q=new ArrayDeque<>();
                        q.offer(new Pair<>(i,j));
                        visited.get(i).set(j,true);
                        island++;
                        while(!q.isEmpty()){
                            Pair<Integer,Integer>temp=q.peek();
                            q.poll();
                            int x=temp.first;
                            int y=temp.second;
                            for(int it=0;it<4;it++){
                                int newx=x+movex[it];
                                int newy=y+movey[it];
                                if(newx>=0 && newx<n && newy>=0 && newy<m && grid.get(newx).get(newy)=='1' && visited.get(newx).get(newy)==false){
                                    q.offer(new Pair<>(newx,newy));
                                    visited.get(newx).set(newy,true);
                                }
                            }
                        }
                    }
                }
            }
        return island;
    }
    public static void main(String[] args) throws IOException {
        System.setIn(new FileInputStream("input.txt"));
        System.setOut(new PrintStream("output.txt"));
        Scanner sc=new Scanner(System.in);
        String input_file=sc.nextLine();

        ArrayList<ArrayList<Character>>grid=new ArrayList<>();
        grid.add(new ArrayList<>(Arrays.asList('1','1','1','1','0')));
        grid.add(new ArrayList<>(Arrays.asList('1','1','0','1','0')));
        grid.add(new ArrayList<>(Arrays.asList('1','1','0','0','0')));
        grid.add(new ArrayList<>(Arrays.asList('0','0','0','0','0')));
        
        System.out.printf("Number of Island are : %d",bfs(grid));
        sc.close();
    }
}