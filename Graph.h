#pragma once
#include <map>
#include "Node.h"
#include <stack>
#include <vector>

using namespace std;

class Graph {

    private:

    map<int,Node> nodes;
    map<int,Node> graphrev;
    stack<int> post_order; //nodes in their post order order.  Top of the stack will be the largest post order number.  Not necessarily the post order numbers themselves.
    vector<vector<int>> SCCs;
    public:

    Graph(int size){
        for (int nodeID = 0; nodeID < size; nodeID++)
            nodes[nodeID] = Node();
    }

    void addEdge(int fromNodeID, int toNodeID)  {
        nodes[fromNodeID].addEdge(toNodeID);
    }

    string toString(){

        stringstream out;
    
        for (auto& pair: nodes) {
            int nodeID = pair.first;
            Node node = pair.second;

            out << "R" << nodeID << ":" << node.toString() << endl;
            }

        return out.str();

    }

    string RevtoString(){

        stringstream out;
    
        for (auto& pair: graphrev) {
            int nodeID = pair.first;
            Node node = pair.second;

            out << "R" << nodeID << ":" << node.toString() << endl;
            }

        return out.str();

    }

    void reverse(){
       map<int,Node> nodesrev;
       for(auto& pair: nodes){
        int i = pair.first;
        Node node = pair.second;
        nodesrev.emplace(i, Node());
        for(int j = 0; j < node.size(); j++){
            nodesrev[node.at(j)].addEdge(i);
        }
       } 
       graphrev = nodesrev;
    }

    void reset_visits(){
        for(auto& pair : nodes){
            pair.second.unvisit();
        }
    }

    void dfs(int start, map<int,Node>& graph, bool gen_post){
        graph[start].visit();
        for(int node: graph[start].get_neighbors()){
            if(!graph[node].is_visited()){
                dfs(node,graph,gen_post);
            }
            
        }
        if(gen_post){
        post_order.push(start);
        }
       //reverse(post_order.begin(), post_order.end());
    }

    void dfsForest_PO(){
        for(int i = 0; i < graphrev.size(); i++){
            if(!graphrev[i].is_visited()){
                dfs(i,graphrev,1);
            }
        }
        //stack<int> temp = post_order;
        //while(!temp.empty()){
            //cout << temp.top() << endl;
            //temp.pop();
        //}
       
    }    
        
   vector<int> dfs_SCC(int start, map<int,Node>& graph, bool gen_post){
        graph[start].visit();
        vector<int> SCC;
        SCC.push_back(start);
        for(int node: graph[start].get_neighbors()){
            if(!graph[node].is_visited()){
                SCC.push_back(node);
                dfs_SCC(node,graph,gen_post);
                
            }
        }
        if(gen_post){
        post_order.push(start);
        }
       //reverse(post_order.begin(), post_order.end());
       return SCC;
    }

    void dfsForest_SCC(){
        reset_visits();
        while(!post_order.empty()){
            if(!nodes[post_order.top()].is_visited()){
                SCCs.push_back(dfs_SCC(post_order.top(),nodes,0));
                
            }
            post_order.pop();
        }
        for(int i = 0; i < SCCs.size(); i++){
            //cout << "SCC " << i << endl;
            for(int j = 0; j < SCCs.at(i).size(); j++){
                //cout << SCCs.at(i).at(j);
            }
            //cout << endl;
        }
    }

    vector<vector<int>> get_SCCs(){
        return SCCs;
    }

    bool self_edge(int ruleid){
        for(int neighbor : nodes[ruleid].get_neighbors()){
            if(neighbor == ruleid)
            return true;
        }
        return false;
    }

};