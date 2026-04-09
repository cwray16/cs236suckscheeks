#pragma once
#include "Token.h"
#include "Rule.h"
#include "Predicate.h"
#include "Parameter.h"
#include <iostream>
#include <set>
using namespace std;

class Datalog {
    private:

        vector<Predicate> schemes;
        vector<Predicate> facts;
        vector<Rule> rules;
        vector<Predicate> queries;
        set<string> domain;

    public:

      Datalog() = default;
      
      void add_domain(string str) {
        domain.insert(str);
      }
      void add_scheme(Predicate pred){
        schemes.push_back(pred);
      }
      
      void add_facts(Predicate pred){
        facts.push_back(pred);
      }

      void add_rules(Rule rule){
        rules.push_back(rule);
      }

      void add_queries(Predicate pred){
        queries.push_back(pred);
      }

      string toString() {
        string output = "SCHEMES(" + to_string(schemes.size()) + "):\n";
        for (int i=0; i < int(schemes.size()); i++){
          output += "  " + schemes.at(i).toString() + "\n";
        }
        output += "FACTS(" + to_string(facts.size()) + "):\n";
        for (int i=0; i < int(facts.size()); i++){
          output += "  " + facts.at(i).toString() + "." + "\n";
        }
        output += "RULES(" + to_string(rules.size()) + "):\n";
        for (int i=0; i < int(rules.size()); i++){
          output += "  " + rules.at(i).toString() + "." + "\n";
        }
        output += "QUERIES(" + to_string(queries.size()) + "):\n";
        for (int i=0; i < int(queries.size()); i++){
          output += "  " + queries.at(i).toString() + "?" + "\n";
        }
        output += "Domain(" + to_string(domain.size()) + "):\n";
        auto it = domain.begin();
        for (int i=0; i < int(domain.size()); i++){
          output += "  " + *it + "\n";
          advance(it,1);
        }
        return output;
      }

      vector<Predicate> getSchemes(){
        return schemes;
      }

      vector<Predicate> getFacts(){
        return facts;
      }

      vector<Predicate> getQueries(){
        return queries;
      }
      
       vector<Rule> getRules(){
        return rules;
      }
      
};