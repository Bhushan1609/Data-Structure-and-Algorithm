//Problem Link : https://leetcode.com/problems/rotting-oranges/description/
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
    static int bfs(ArrayList<ArrayList<Integer>>grid){
        int n=grid.size();
        int m=grid.get(0).size();
        int ans=0;
        Queue<Pair<Pair<Integer,Integer>,Integer>>q=new ArrayDeque<>();// SC - O(n*m)
    
        for(int i=0;i<n;i++){                               // TC - O(n*m)      
            for(int j=0;j<m;j++){
                if(grid.get(i).get(j)==2){
                    q.offer(new Pair<>(new Pair<>(i,j),0));
                }
            }
        }

        while(!q.isEmpty()){                                        // O(n*m)
            Pair<Pair<Integer,Integer>,Integer>temp=q.peek();
            q.poll();
            int x=temp.first.first;
            int y=temp.first.second;
            int time=temp.second;
            ans=Math.max(ans,time);
            for(int it=0;it<4;it++){
                int newx=x+movex[it];
                int newy=y+movey[it];
                if(newx>=0 && newx<n && newy>=0 && newy<m && grid.get(newx).get(newy)==1){
                    q.offer(new Pair<>(new Pair<>(newx,newy),time+1));
                    grid.get(newx).set(newy,2);
                }
            }
        }

        for(int i=0;i<n;i++){                   // O(n*m)
            for(int j=0;j<m;j++){
                if(grid.get(i).get(j)==1)
                    ans=-1;
            }
        }
        return ans;
    }
    public static void main(String[] args) throws IOException {
        System.setIn(new FileInputStream("input.txt"));
        System.setOut(new PrintStream("output.txt"));
        Scanner sc=new Scanner(System.in);
        String input_file=sc.nextLine();

        ArrayList<ArrayList<Integer>>grid=new ArrayList<>();
        grid.add(new ArrayList<>(Arrays.asList(2,1,1)));
        grid.add(new ArrayList<>(Arrays.asList(1,1,0)));
        grid.add(new ArrayList<>(Arrays.asList(0,1,1)));
        
        System.out.println(bfs(grid));
        sc.close();
    }
}