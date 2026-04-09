#pragma once
#include "Relation.h"
#include <set>
#include <string>


using namespace std;

class Database {

    private:

        set<Relation> database;

    public:

    void addRelation(const Relation& relation) {
        database.insert(relation);
    }

    string toString(){
        stringstream out;
        for(Relation i : database){
            out << i.getName();
            out << "\n";
            out << i.toString();
            out << "\n";  
        }
        return out.str();
    }

    Relation getRelation(string name) {
        for(Relation i : database){
            if(name == i.getName()){
                return i;
            }
        }
    }

    void remove(Relation r){
        database.erase(r);
    }

    int countTuples(){
        int count = 0;
        for(Relation r : database){
            count = count + r.size();
        }
        return count;
    }
};