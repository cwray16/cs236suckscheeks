#pragma once
#include <vector>
#include "Token.h"
#include <iostream>
#include "Datalogprog.h"
#include "Rule.h"
#include "Predicate.h"
#include "Parameter.h"
#include <set>
using namespace std;


  

class Parser {
 private:
  vector<Token> tokens;
  int scheme_list_count = 0;
  int query_list_count = 0;
  Datalog l;
 public:
  Parser(const vector<Token>& tokens) : tokens(tokens) { }

  

  TokenType tokenType() const {
    return tokens.at(0).getType();
  }
  void advanceToken() {
    tokens.erase(tokens.begin());
  }
  void throwError() {
    
    throw "Failure!";
  }
  void match(TokenType t) {
    //cout << "match: " << t << endl;
    if (tokenType() == t) {
        //cout << "im matchin: " << tokens.at(0).toString() << endl;
        advanceToken();
    } 
    else{
        throwError();
    }
  }
  void idList(Predicate& d) {
    if (tokenType() == COMMA) {
      match(COMMA);
      Parameter p;
      p.makeParam(tokens.at(0));
      //cout << "idList adding: '" << p.toString() << "'" << endl;
      d.add_param(p);
      //cout << p.toString() << endl;
      match(ID);
      idList(d);
    } else {
       // lambda 
    }
  }
  void stringList(Predicate& d) {
    if (tokenType() == COMMA){
      match(COMMA);
      Parameter p;
      p.makeParam(tokens.at(0));
      d.add_param(p);
      l.add_domain(tokens.at(0).getVal());
      match(STRING);
      stringList(d);
    }
    else{
      // lambda
    }
    }
  void parameter(Predicate& d){
    if (tokenType() == STRING){
      Parameter p;
      p.makeParam(tokens.at(0));
      d.add_param(p);
      match(STRING);
      
    }
    else if (tokenType() == ID){
      Parameter p;
      p.makeParam(tokens.at(0));
      d.add_param(p);
      match(ID);
      

    }
  }
  void parameterList(Predicate& d){
    if(tokenType() == COMMA){
      match(COMMA);
      parameter(d);
      parameterList(d);
    }
    else{
      // lambda
    }
  }
  void predicate(Rule* r = nullptr){
    if(tokenType() == ID){
      Predicate d;
      d.add_name(tokens.at(0).getVal());
      match(ID);
      match(LEFT_PAREN);
      parameter(d);
      parameterList(d);
      match(RIGHT_PAREN);
      if (r != nullptr){
      r->add_pred(d);
      }
      else{
        l.add_queries(d);
      }
    }
  }
  void predicateList(Rule& r){
    if(tokenType() == COMMA){
      match(COMMA);
      predicate(&r);
      predicateList(r);
    }
  }
  void headPredicate(Rule& r){
    if (tokenType() == ID){
      Predicate d;
      d.add_name(tokens.at(0).getVal());
      match(ID);
      match(LEFT_PAREN);
      Parameter p;
      p.makeParam(tokens.at(0));
      d.add_param(p);
      match(ID);
      idList(d);
      match(RIGHT_PAREN);
      r.add_head(d);
    }
  }
  void query() {
    predicate();
    match(Q_MARK);
    query_list_count ++;
  }
  void rule() {
    Rule r;
    headPredicate(r);
    match(COLON_DASH);
    predicate(&r);
    predicateList(r);
    match(PERIOD);
    l.add_rules(r);
    
  }
  void fact(){
    if(tokenType() == ID){
    Predicate d;
    d.add_name(tokens.at(0).getVal());
    match(ID);
    match(LEFT_PAREN);
    Parameter p;
    p.makeParam(tokens.at(0));
    d.add_param(p);
    l.add_domain(tokens.at(0).getVal());
    match(STRING);
    stringList(d);
    match(RIGHT_PAREN);
    match(PERIOD);
    l.add_facts(d);
    }
  }
  void scheme(Datalog& l) {
    if (tokenType() == ID) {
      Predicate d;
      d.add_name(tokens.at(0).getVal());
      match(ID);
      match(LEFT_PAREN);

      Parameter p;
      p.makeParam(tokens.at(0));
      //cout << tokens.at(0).getVal() << endl;
     // cout << "FIRST PARAM: '" << p.toString() << "'" << endl;
      d.add_param(p);
      //d.toString();
      match(ID);
      idList(d);
      //cout << "AFTER idList, param count: " << d.getParamsStr().size() << endl;
      //for(string s : d.getParamsStr()) cout << "  param: '" << s << "'" << endl;
      match(RIGHT_PAREN);

       //cout << "SCHEME PARAMS: '";
      //for(string s : d.getParamsStr()) cout << s << "' '";
      //cout << "'" << endl;

      l.add_scheme(d);
      scheme_list_count ++;
      }
  }
  void schemeList(){
    if (tokenType() == ID){
    //d.toString();
    scheme(l);
    schemeList();
    }
  }
  void ruleList(){
    if (tokenType() == ID){
    rule();
    ruleList();
    }
  }
  void factList(){
    if (tokenType() == ID){
    fact();
    factList();
    }
  }
  void queryList(){
    if (tokenType() == ID){
    query();
    queryList();
    }
  }
  void datalogProgram(){
    match(SCHEMES);
    match(COLON);
    scheme(l);
    schemeList();
    //cout << scheme_list_count << endl;
    if (!scheme_list_count){
      throwError();
    }
    match(FACTS);
    match(COLON);
    factList();
    match(RULES);
    match(COLON);
    ruleList();
    match(QUERIES);
    match(COLON);
    query();
    queryList();
    match(END);
    //cout << "success!" << endl;
    //cout << l.toString();
  }
  void parse(){
    try{
    datalogProgram();
    
    } catch(const char* error){
      //cout << error << endl;
      //cout << " " << tokens.at(0).toString() << endl;
      //cout << "PARSE ERROR at token: " << tokens.at(0).toString() << endl;
    }
  }
  Datalog getDatalog(){
    return l;
  }
};