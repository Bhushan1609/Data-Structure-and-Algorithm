//Problem Link : https://www.geeksforgeeks.org/problems/detect-cycle-in-an-undirected-graph/1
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
    ArrayList<Integer>_bfs,_dfs;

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

    // TC - O(V+E)
    // SC - O(2V)
    void bfs(){
        _bfs=new ArrayList<>();
        List<Boolean>visited=new ArrayList<>(Collections.nCopies(nodes,false));// SC - O(V)
        for(int node=0;node<nodes;node++){   // TC - O(V)+O(E)
            if(visited.get(node)==false){ 
                Queue<Integer>q=new ArrayDeque<>();// SC - O(V)
                q.offer(node);
                visited.set(node,true);
                while(!q.isEmpty()){
                    int frontNode=q.peek();
                    _bfs.add(frontNode);
                    q.poll();
                    for(Pair<Integer,Integer>edge:adjlist.get(frontNode)){
                        if(visited.get(edge.first)==false){
                            q.offer(edge.first);
                            visited.set(edge.first,true);
                        }    
                    }
                }
            }
        }
        print(_bfs);
        return ;
    }

    void dfs_rec(int node,List<Boolean>visited){
        visited.set(node,true);
        _dfs.add(node);
        for(Pair<Integer,Integer>edge:adjlist.get(node)){
            if(visited.get(edge.first)==false){
                dfs_rec(edge.first,visited);
            }
        }
    }

    void dfs(){
        _dfs=new ArrayList<>();  
        List<Boolean>visited=new ArrayList<>(Collections.nCopies(nodes,false));// SC - O(V)
        for(int node=0;node<nodes;node++){  // TC - O(V)+O(E)
            if(visited.get(node)==false){
                dfs_rec(node,visited);  // SC - O(V for stack) 
            }
        }
        print(_dfs);
        return ;
    }

    void print(List<Integer>vec){
        for(Integer t:vec){
            System.out.print(t+" ");
        }
        System.out.println();
    }

    Boolean cycle(){
        List<Boolean>visited=new ArrayList<>(Collections.nCopies(nodes,false));// SC - O(V)
        for(int node=0;node<nodes;node++){
            if(!visited.get(node)){
                Queue<Pair<Integer,Integer>>q=new ArrayDeque<>();
                q.offer(new Pair<>(node,-1));
                visited.set(node,true);
                while(!q.isEmpty()){  // O(2E)
                    Pair<Integer,Integer>temp=q.peek();
                    q.poll();
                    int tempNode=temp.first;
                    int parent=temp.second;
                    for(Pair<Integer,Integer>edge:adjlist.get(tempNode)){
                        if(!visited.get(edge.first)){
                            q.offer(new Pair<>(edge.first,tempNode));
                            visited.set(edge.first,true);
                        }else{
                            if(parent != -1 && parent!=edge.first){
                                return true;
                            }
                        }
                    }
                }

            }
        }
        return false;
    }
}

public class Java{
    public static void main(String[] args) throws IOException {
        System.setIn(new FileInputStream("input.txt"));
        System.setOut(new PrintStream("output.txt"));
        Scanner sc=new Scanner(System.in);
        String input_file=sc.nextLine();

        List<List<Integer>>adj=new ArrayList<>();
        adj.add(Arrays.asList(1));
        adj.add(Arrays.asList(0,2));
        adj.add(Arrays.asList(1,3));
        adj.add(Arrays.asList(2,4));
        adj.add(Arrays.asList(3));

        int nodes=adj.size();
        List<List<Integer>>input=new ArrayList<>();
        for(int i=0;i<adj.size();i++){
            for(Integer it:adj.get(i)){
                input.add(Arrays.asList(i,it));
            }
        }

        Graph graph=new Graph(nodes,input,true,false);
        graph.printGraph();
        // graph.bfs();
        // graph.dfs();
        System.out.println(graph.cycle());
        sc.close();
    }
}