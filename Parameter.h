#pragma once
#include "Token.h"
#include <string>
#include <iostream>
using namespace std;

class Parameter {
    private:

    string parameter;
    bool isConst;

    public:

    Parameter() = default;

    string toString() const {
        return parameter;
    }

    void makeParam(Token param){
        parameter = param.getVal();
        if (param.getType() == STRING){
            isConst = 1;
        }
        else{
            isConst = 0;
        }
    }

    bool is_const(){
        return isConst;
    }
};