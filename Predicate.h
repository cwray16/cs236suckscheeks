#pragma once
#include "Token.h"
#include <string>
#include <vector>
#include "Parameter.h"
#include <iostream>
using namespace std;

class Predicate {
    private:

    string name;
    vector<Parameter> params;

    public:

    Predicate() = default;
    
    void add_param(const Parameter& param) {
        params.push_back(param);
    }
    void add_name(string val){
        name = val;
    }
    
    string toString() {
        string output = name + "(";
        for (int i=0; i < int(params.size()); i++){
            if (i != int((params.size()-1))){
            output += params.at(i).toString() + ",";
            }
            else {
            output += params.at(i).toString();
            }
        }
        output += ")";
        return output;
    }

    string getName() {
        return name;
    }

    vector<string> getParamsStr(){
       vector<string> ret_vect;
       for(Parameter i : params) {
        ret_vect.push_back(i.toString());
       }
       return ret_vect;
    }

    vector<Parameter> getParamsRaw(){
       return params;
    }


};