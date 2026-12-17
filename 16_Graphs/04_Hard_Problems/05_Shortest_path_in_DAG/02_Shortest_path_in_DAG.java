//Problem Link : https://www.geeksforgeeks.org/problems/shortest-path-in-directed-acyclic-graph/1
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

    void dfs(int node,ArrayList<Integer>ans,List<Boolean>visited){
        visited.set(node,true);
        for(Pair<Integer,Integer>edge:adjlist.get(node)){
            int adjNode=edge.first;
            if(!visited.get(adjNode)){
                dfs(adjNode,ans,visited);
            }
        }
        ans.add(node);
        return;
    }

    ArrayList<Integer> toposortdfs(){
        ArrayList<Integer>ans=new ArrayList<>();
        List<Boolean>visited=new ArrayList<>(Collections.nCopies(nodes,false));// SC - O(V)
        ArrayList<Integer>dist=new ArrayList<>(Collections.nCopies(nodes,Integer.MAX_VALUE));// SC - O(V)

        for(int node=0;node<nodes;node++){
            if(!visited.get(node))
                dfs(node,ans,visited);
        }
        Collections.reverse(ans);
        dist.set(0,0);
        for(int i=0;i<ans.size();i++){
            int node=ans.get(i);
            int weight_node=dist.get(node);
            if(weight_node==Integer.MAX_VALUE)
                continue;
            for(Pair<Integer,Integer>edge:adjlist.get(node)){
                dist.set(edge.first,Math.min(dist.get(edge.first),edge.second+weight_node));
            }
        }
        for(int node=0;node<nodes;node++){
            if(dist.get(node)==Integer.MAX_VALUE)
                dist.set(node,-1);
        }
        return dist;
    }

    ArrayList<Integer> toposortbfs(){
        ArrayList<Integer>ans=new ArrayList<>();
        List<Boolean>visited=new ArrayList<>(Collections.nCopies(nodes,false));// SC - O(V)
        List<Integer>indegree=new ArrayList<>(Collections.nCopies(nodes,0));// SC - O(V)
        Queue<Integer>q=new ArrayDeque<>();

        for(int node=0;node<nodes;node++){
            for(Pair<Integer,Integer>edge:adjlist.get(node)){
                int adjNode=edge.first;
                indegree.set(adjNode,indegree.get(adjNode)+1);
            }
        }

        for(int node=0;node<nodes;node++){
            if(indegree.get(node)==0)
                q.offer(node);
        }

        while(!q.isEmpty()){
            int tempNode=q.peek();
            q.poll();
            ans.add(tempNode);
            for(Pair<Integer,Integer>edge:adjlist.get(tempNode)){
                int adjNode=edge.first;
                indegree.set(adjNode,indegree.get(adjNode)-1);
                if(indegree.get(adjNode)==0)
                    q.offer(adjNode);
            }
        }

        return ans;
    }
}

public class Java{
    public static void main(String[] args) throws IOException {
        System.setIn(new FileInputStream("input.txt"));
        System.setOut(new PrintStream("output.txt"));
        Scanner sc=new Scanner(System.in);
        String input_file=sc.nextLine();

        List<List<Integer>>input=new ArrayList<>();
        input.add(Arrays.asList(0,1,2));
        input.add(Arrays.asList(0,2,1));

        int nodes=4;

        Graph newGraph=new Graph(nodes,input,true,true);
        newGraph.printGraph();

        ArrayList<Integer>ansbfs=newGraph.toposortbfs();
        ArrayList<Integer>ansdfs=newGraph.toposortdfs();

        for(int i=0;i<ansbfs.size();i++){
            System.out.print(ansbfs.get(i)+" ");
        }
        System.out.println();

        for(int i=0;i<ansdfs.size();i++){
            System.out.print(ansdfs.get(i)+" ");
        }
        System.out.println();

        // graph.bfs();
        // graph.dfs();
        sc.close();
    }
}