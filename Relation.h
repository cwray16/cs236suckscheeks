#pragma once
#include <vector>
#include <set>
#include <sstream>
#include <iostream>
#include <string>
#include "Tuple.h"
#include "Scheme.h"

using namespace std;

class Relation {

 private:

  string name;
  Scheme scheme;
  set<Tuple> tuples;

 public:

  Relation() {}

  Relation(const string& name, const Scheme& scheme)
    : name(name), scheme(scheme) { }

  void addTuple(const Tuple& tuple) {
    tuples.insert(tuple);
  }

  void addScheme(const Scheme& sch) {
    scheme = sch;
  }

  string toString() const {
    stringstream out;
    // add code to print the Tuples, one per line
    for (Tuple i : tuples){
    out << " " << i.toString(scheme); 
    out << '\n';
    }
    string output = out.str();
    if(!output.empty()){
      output.pop_back();
    }
    return output;
  }

  string getName() const {
    return name;
  }

  Scheme getScheme() {
    return scheme;
  }

  Relation select_const(int index, const string& value) const {
    Relation result(name, scheme);
    // add tuples to the result if they meet the condition
    for(Tuple i : tuples){
      //cout << i.at(index) << endl;
    if (i.at(index) == value ){
      //cout << "match" << endl;
      result.addTuple(i);
    }
  }
    return result;
  }

  Relation select_var(int index_1, int index_2){
    Relation result(name, scheme);
    // add tuples to the result if they meet the condition
    for(Tuple i : tuples){
      //cout << i.at(index) << endl;
    if (i.at(index_1) == i.at(index_2) ){
      //cout << "match" << endl;
      result.addTuple(i);
    }
  }
    return result;
  }

  Relation project(vector<int> positions){
    /*The project operation changes the number and order of columns in a relation. 
    The resulting relation may have either the same number or fewer columns.
     Project changes the scheme and all the tuples in the relation.
    The parameter to the project function could be a list of the positions of the 
    columns that should be included in the result.*/
    vector<string> new_schemes;
  
    for(int i = 0; i < int(positions.size()); i++){
      new_schemes.push_back(scheme.at(positions.at(i)));
    }
    
    Scheme new_scheme(new_schemes);
    Relation new_R(name, new_scheme);
    
    for(Tuple i : tuples){
      vector<string> temp_tuple;
      for(int j = 0; j < int(positions.size()); j++){
          temp_tuple.push_back(i.at(positions.at(j)));
          }
          Tuple new_tuple(temp_tuple);
          new_R.addTuple(new_tuple);
  }

    return new_R;
    
  }

  Relation rename(int pos,string newscheme){

    vector<string> new_schemes;
    for(int i = 0; i < int(scheme.size()) ; i++){
      if(i == pos){
        new_schemes.push_back(newscheme);
      }
      else{
      new_schemes.push_back(scheme.at(i));
      }
    }
    
    Scheme new_scheme(new_schemes);
    Relation new_R(name, new_scheme);
    for(Tuple i : tuples){
    new_R.addTuple(i);
    }
    return new_R;
  }

  void changeName(string newname){
    name = newname;
  }

  bool operator<(const Relation r) const {
    return  name < r.name;
  }

  int size(){
    return tuples.size();
  }

  static bool joinable(const Scheme& leftScheme, const Scheme& rightScheme, const Tuple& leftTuple, const Tuple& rightTuple) {
    bool joinable = false;
    for (unsigned leftIndex = 0; leftIndex < leftScheme.size(); leftIndex++) {
      const string& leftName = leftScheme.at(leftIndex);
      const string& leftValue = leftTuple.at(leftIndex);
      //cout << "left name: " << leftName << " value: " << leftValue << endl;
         for (unsigned rightIndex = 0; rightIndex < rightScheme.size(); rightIndex++) {
      const string& rightName = rightScheme.at(rightIndex);
      const string& rightValue = rightTuple.at(rightIndex);
      //cout << "right name: " << rightName << " value: " << rightValue << endl;
      if((leftName == rightName)){
        if((leftValue != rightValue)){
          return false;
        }
        
      }
  }
    }
    return true;

}

Scheme joinSchemes(Scheme left, Scheme right){
  vector<string> sch;
  
  for(int i = 0; i <left.size();i++){
    sch.push_back(left.at(i));
  }
  for(int i = 0; i < right.size(); i++){
    bool found = false;
    for(int j = 0; j < left.size(); j++){
      if(right.at(i) == left.at(j)){
        found = true;
        break;
      }
    }
    if(!found){
    sch.push_back(right.at(i));
    }
  }
  
  Scheme new_scheme(sch);
  return new_scheme;
}


/*Tuple joinTuples(Tuple left, Tuple right){
 vector<string> tup;
  
  for(int i = 0; i <left.size();i++){
    tup.push_back(left.at(i));
  }
  for(int i = 0; i < right.size(); i++){
    bool found = false;
    for(int j = 0; j < left.size(); j++){
      if(right.at(i) == left.at(j)){
        found = true;
        break;
      }
    }
    if(!found){
    tup.push_back(right.at(i));
    }
  }
  
  Tuple new_tup(tup);
  return new_tup;
  
}*/

Tuple joinTuples(Tuple left, Tuple right, Scheme leftScheme, Scheme rightScheme){
    vector<string> tup;
    for(int i = 0; i < left.size(); i++){
        tup.push_back(left.at(i));
    }
    for(int i = 0; i < right.size(); i++){
        bool found = false;
        for(int j = 0; j < leftScheme.size(); j++){
            if(rightScheme.at(i) == leftScheme.at(j)){  // compare names not values
                found = true;
                break;
            }
        }
        if(!found){
            tup.push_back(right.at(i));
        }
    }
    return Tuple(tup);
}

Relation join(const Relation&right){
  const Relation& left = *this;
  Relation result;
  result.addScheme(joinSchemes(left.scheme,right.scheme));

  for(Tuple leftTuple : left.tuples){
    //cout << "left tuple: " << leftTuple.toString(left.scheme) << endl;
     for(Tuple rightTuple : right.tuples){
    //cout << "right tuple: " << rightTuple.toString(right.scheme) << endl;
      if(joinable(left.scheme, right.scheme,leftTuple,rightTuple)){
        //cout << joinTuples(leftTuple,rightTuple).toString(joinSchemes(left.scheme,right.scheme)) << endl;
        
        result.addTuple(joinTuples(leftTuple,rightTuple,left.scheme,right.scheme));
      }
  }
  }
 

  return result;
}
  Relation unionRel(Relation result) {
     Relation& current = *this;
    /*Be consistent about which Relation is which
The one you are inside is the database relation
The one you pass in as an argument is the result from the rule evaluation
When adding a tuple from the rule evaluation to the database, check if it already existed → if(mySet.insert(myTuple).second)
set.insert returns a pair: the second part is a bool saying if the inserted element was new to the set
If it already existed, do nothing more
If it is a new tuple, print it out
*/
  for(Tuple tuple : result.tuples){
  if(tuples.insert(tuple).second){
    cout << tuple.toString(getScheme()) << endl;
  }
  else{
    //current.addTuple(tuple);
    
  }
  }
  return current;
  }

};