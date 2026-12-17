//Problem Link : https://www.geeksforgeeks.org/problems/word-ladder-ii/1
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
    static List<List<String>> bfs(String beginWord,String endWord,List<String>wordList){
        int n=wordList.size();
        int level=0;
        Set<String>exist=new HashSet<>(wordList);
        Queue<List<String>>q=new ArrayDeque<>();
        List<String> usedOnLevel=new ArrayList<>(Arrays.asList(beginWord));
        q.offer(new ArrayList<>(Arrays.asList(beginWord)));
        List<List<String>>ans=new ArrayList<>();

        while(!q.isEmpty()){
            List<String> path=q.peek();
            q.poll();

            if(path.size()>level){
                level++;
                for(int i=0;i<usedOnLevel.size();i++){
                    exist.remove(usedOnLevel.get(i));
                }
                usedOnLevel.clear();
            }
            String word=path.get(path.size()-1);
            if(word.equals(endWord)){
                if(ans.size()==0){
                    ans.add(path);
                }else if(ans.get(0).size()==path.size()){
                    ans.add(path);
                }
            }
            for (int i =0; i < word.length(); i++) {
                char backtrack = word.charAt(i);
                StringBuilder sb = new StringBuilder(word);
                for (char ch = 'a'; ch <= 'z'; ch++) {
                    sb.setCharAt(i, ch);
                    String newWord = sb.toString();
                    if (exist.contains(newWord)) {
                        path.add(newWord);
                        q.offer(new ArrayList<>(path));
                        usedOnLevel.add(newWord);
                        path.remove(path.size()-1);
                    }
                }
                sb.setCharAt(i, backtrack);
            }
        }
        return ans;
    }
    public static void main(String[] args) throws IOException {
        System.setIn(new FileInputStream("input.txt"));
        System.setOut(new PrintStream("output.txt"));
        Scanner sc=new Scanner(System.in);
        String input_file=sc.nextLine();

        String beginWord="hit";
        String endWord="cog";
        List<String> wordList=new ArrayList<>(Arrays.asList("hot","dot","dog","lot","log","cog"));
        List<List<String>>ans=bfs(beginWord,endWord,wordList);
        for(int i=0;i<ans.size();i++){
            for(int j=0;j<ans.get(i).size();j++){
                System.out.print(ans.get(i).get(j)+" ");
            }
            System.out.println();
        }
        sc.close();
    }
}