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

class Graph{
    int nodes;
    boolean directed,weighted;
    List<List<Pair<Integer,Integer>>>adjlist;

    Graph(int nodes,List<List<Integer>>input,boolean directed,boolean weighted){

        this.nodes=nodes;
        this.directed=directed;
        this.weighted=weighted;

        // SC - O(V)+O(E)
        adjlist=new ArrayList<>();
        
        for(int i=0;i<nodes;i++)
            adjlist.add(new ArrayList<>());

        // TC - O(V)for resize + O(E) for iterating over input 
        for(List<Integer>iterator:input){
            int u=iterator.get(0);
            int v=iterator.get(1);
            int wt=(weighted?iterator.get(2):0);
            adjlist.get(u).add(new Pair<>(v,wt));
            if(!directed)
                adjlist.get(v).add(new Pair<>(u,wt));
        }        
    }

    // TC - O(V) + O(2E)
    void printGraph(){
        for(int node=0;node<nodes;node++){
            System.out.print("{"+node+"} : [");
            for(Pair<Integer,Integer>edge:adjlist.get(node))
                System.out.print("{"+edge.first+","+edge.second+"} ");
            System.out.print("]\n");
        }
    }
}

public class Java{
    public static void main(String[] args) throws IOException {
        System.setIn(new FileInputStream("input.txt"));
        System.setOut(new PrintStream("output.txt"));
        Scanner sc=new Scanner(System.in);
        String input_file=sc.nextLine();

        int nodes=6;
        List<List<Integer>> input = new ArrayList<>();
        input.add(Arrays.asList(1,4));
        input.add(Arrays.asList(1,2));
        input.add(Arrays.asList(2,5));
        input.add(Arrays.asList(2,3));
        input.add(Arrays.asList(3,5));
        input.add(Arrays.asList(4,5));

        Graph graph=new Graph(nodes,input,false,false);
        graph.printGraph();

        sc.close();
    }
}