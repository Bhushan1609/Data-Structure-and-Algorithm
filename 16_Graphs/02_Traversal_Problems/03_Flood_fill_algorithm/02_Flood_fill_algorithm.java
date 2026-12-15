//Problem Link : https://leetcode.com/problems/flood-fill/description/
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
        static ArrayList<ArrayList<Integer>> bfs(ArrayList<ArrayList<Integer>>image,int sr,int sc,int color){
            int n=image.size();
            int m=image.get(0).size();
            ArrayList<ArrayList<Integer>>ans=new ArrayList<>(); // SC - O(n*m)
            ArrayList<ArrayList<Boolean>>visited=new ArrayList<>();// SC - O(n*m)
            for(int i=0;i<n;i++){
                visited.add(new ArrayList<>(Collections.nCopies(m,false)));
                ans.add(new ArrayList<>(image.get(i)));
            }
            Queue<Pair<Integer,Integer>>q=new ArrayDeque<>();// TC - O(n*m)
            q.offer(new Pair<>(sr,sc));
            visited.get(sr).set(sc,true);
            while(!q.isEmpty()){
                Pair<Integer,Integer>temp=q.peek();
                q.poll();
                int x=temp.first;
                int y=temp.second;
                ans.get(x).set(y,color);
                for(int it=0;it<4;it++){
                    int newx=x+movex[it];
                    int newy=y+movey[it];
                    if(newx>=0 && newx<n && newy>=0 && newy<m && image.get(newx).get(newy)==image.get(sr).get(sc) && !visited.get(newx).get(newy)){
                        q.offer(new Pair<>(newx,newy));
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

        ArrayList<ArrayList<Integer>>image=new ArrayList<>();
        image.add(new ArrayList<>(Arrays.asList(1,1,1)));
        image.add(new ArrayList<>(Arrays.asList(1,1,0)));
        image.add(new ArrayList<>(Arrays.asList(1,0,1)));
        int sr=1,scol=1,color=2;
        
        ArrayList<ArrayList<Integer>>ans=bfs(image,sr,scol,color);
        for(int i=0;i<ans.size();i++){
            for(int j=0;j<ans.get(i).size();j++){
                System.out.print(ans.get(i).get(j)+" ");
            }System.out.println();
        }
        sc.close();
    }
}