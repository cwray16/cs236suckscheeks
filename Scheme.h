#pragma once
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Scheme {

private:

  vector<string> names;

public:

  Scheme() {}
  
  Scheme(vector<string> names) : names(names) { }

  unsigned size() const {
    return names.size();
  }

  const string& at(int index) const {
    return names.at(index);
  }

  vector<string> getNames(){
    return names;
  }

  // TODO: add more delegation functions as needed

};