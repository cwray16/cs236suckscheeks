#pragma once
#include "Token.h"
#include "Predicate.h"
#include <vector>
#include <string>
#include <iostream>
using namespace std;

class Rule {
    private:

    Predicate head;
    vector<Predicate> predicate_list;

    public:

    Rule() = default;
    
    void add_head(Predicate h){
        head = h;
    }

    void add_pred(Predicate pred){
        predicate_list.push_back(pred);
    }
    
    string toString() {
        string output = head.toString() + " :- ";
        for (int i = 0; i < int(predicate_list.size()); i++){
            if (i != int(predicate_list.size()-1)){
            output += predicate_list.at(i).toString() + ","; 
            }
            else {
            output += predicate_list.at(i).toString();
            }
        }
        return output;
    }

    vector<Predicate> getPred(){
        return predicate_list;
    }

    int size(){
        return predicate_list.size();
    }

    Predicate getHead(){
        return head;
    }
};