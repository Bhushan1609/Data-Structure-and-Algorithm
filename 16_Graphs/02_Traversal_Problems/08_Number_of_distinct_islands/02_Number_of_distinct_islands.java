//Problem Link : https://algo.monster/liteproblems/694
import java.io.*;
import java.util.*;

class Pair<T,U>{
    T first;
    U second;
    Pair(T first,U second) {
        this.first=first;
        this.second=second;
    }
    @Override
    public boolean equals(Object obj) {
        if(this==obj) return true;

        if(!(obj instanceof Pair<?,?>)) return false;

        Pair<?,?> p = (Pair<?,?>) obj;

        return Objects.equals(first, p.first) && Objects.equals(second, p.second);
    }
    @Override
    public int hashCode(){
        return Objects.hash(first, second);
    }
}

public class Java{
    static int[] movex={0,1,0,-1,-1,-1,1,1};
    static int[] movey={-1,0,1,0,-1,+1,1,-1};

    static void dfs(int i,int j,int base_i,int base_j,ArrayList<ArrayList<Boolean>>visited,List<List<Integer>>grid,List<Pair<Integer,Integer>>coordinates){
        coordinates.add(new Pair<>(i-base_i,j-base_j));
        for(int it=0;it<4;it++){
            int newi=i+movex[it];
            int newj=j+movey[it];
            if(newi>=0 && newi<grid.size() && newj>=0 && newj<grid.get(0).size() && grid.get(newi).get(newj)==1 && !visited.get(newi).get(newj)){
                visited.get(newi).set(newj,true);
                dfs(newi,newj,base_i,base_j,visited,grid,coordinates);
            }
        }
    }

    static int solve(List<List<Integer>>grid){
        int n=grid.size();
        int m=grid.get(0).size();

        ArrayList<ArrayList<Boolean>> visited=new ArrayList<>();
        for(int i=0;i<n;i++)
            visited.add(new ArrayList<>(Collections.nCopies(m,false)));// SC - O(n*m)
        Set<List<Pair<Integer,Integer>>>uniques=new HashSet<>();

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid.get(i).get(j)==1 && !visited.get(i).get(j)){
                    List<Pair<Integer,Integer>>coordinates=new ArrayList<>();
                    visited.get(i).set(j,true);
                    dfs(i,j,i,j,visited,grid,coordinates);
                    uniques.add(coordinates);
                }
            }
        }

        return uniques.size();
    }

    public static void main(String[] args) throws IOException {
        System.setIn(new FileInputStream("input.txt"));
        System.setOut(new PrintStream("output.txt"));
        Scanner sc=new Scanner(System.in);
        String input_file=sc.nextLine();

        List<List<Integer>> grid=new ArrayList<>();
        grid.add(new ArrayList<>(Arrays.asList(1,1,0,1,1)));
        grid.add(new ArrayList<>(Arrays.asList(1,0,0,1,0)));
        grid.add(new ArrayList<>(Arrays.asList(0,0,0,0,0)));
        grid.add(new ArrayList<>(Arrays.asList(1,0,1,1,0)));

        System.out.print(solve(grid));

        sc.close();
    }
}