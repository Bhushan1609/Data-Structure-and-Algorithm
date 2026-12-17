//Problem Link : https://leetcode.com/problems/word-ladder/description/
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
    static int bfs(String beginWord,String endWord,List<String>wordList){
        int n=wordList.size();
        Set<String>exist=new HashSet<>(wordList);
        Queue<Pair<String,Integer>>q=new ArrayDeque<>();
        q.offer(new Pair<>(beginWord,1));

        while(!q.isEmpty()){
            Pair<String,Integer>temp=q.peek();
            q.poll();
            String word=temp.first;
            int dist=temp.second;
            if(word.equals(endWord)){
                return dist;
            }
            char[] arr = word.toCharArray();
            for(int i=0;i<word.length();i++){
                char backtrack = arr[i];
                for(Character ch='a';ch<='z';ch++){
                    arr[i]=ch;
                    String newWord=new String(arr);
                    if(exist.contains(newWord)) {
                        exist.remove(newWord);
                        q.offer(new Pair<>(newWord,dist+1));
                    }
                }
                arr[i]=backtrack;
            }
        }
        return 0;
    }
    public static void main(String[] args) throws IOException {
        System.setIn(new FileInputStream("input.txt"));
        System.setOut(new PrintStream("output.txt"));
        Scanner sc=new Scanner(System.in);
        String input_file=sc.nextLine();

        String beginWord="hit";
        String endWord="cog";
        List<String> wordList=new ArrayList<>(Arrays.asList("hot","dot","dog","lot","log","cog"));
        System.out.print(bfs(beginWord,endWord,wordList));
        sc.close();
    }
}