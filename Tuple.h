#pragma once

#include "Scheme.h"
#include <iostream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

class Tuple {

private:

  vector<string> values;

public:

  Tuple(vector<string> values) : values(values) { }

  unsigned size() const {
    return values.size();
  }

  const string& at(int index) const {
    return values.at(index);
  }

  bool operator<(const Tuple t) const {
    return values < t.values;
  }

  string toString(const Scheme& scheme) const {
    const Tuple& tuple = values;
    stringstream out;
    int c = 0;
    for(int i=0; i < int(scheme.size()); i++){
    out << scheme.at(i);
    out << '=';
    out << tuple.at(i);
    c++;
    if(i != scheme.size()-1){
      out << ", ";
    }

    }
    return out.str();
  }
  // TODO: add more delegation functions as needed

};