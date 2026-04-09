#pragma once
#include <sstream>
#include <iostream>
#include <set>
#include <string>
using namespace std;

class Node {

    private:

        set<int> adjacentNodeIDs;
        bool visited;

    public:

        void addEdge(int adjacentNodeID) {
            adjacentNodeIDs.insert(adjacentNodeID);
        }

        string toString(){
            stringstream out;

            for(int ID : adjacentNodeIDs){
                out << "R" << ID << ",";
            }
            string output = out.str();
            
            if(!output.empty()){
            output.pop_back();
            }
            
            return output;
    }
     int size(){
            return adjacentNodeIDs.size();
     }

     int at(int index){
        return *next(adjacentNodeIDs.begin(),index);
     }

     set<int> get_neighbors(){
        return adjacentNodeIDs;
     }

     bool is_visited(){
        return visited;
     }

     void visit(){
        visited = true;
     }

     void unvisit(){
        visited = false;
     }
};