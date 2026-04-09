#include "Parser.h"
#include "Token.h"
#include "Scanner.h"
#include "Parameter.h"
#include "Predicate.h"
#include "Relation.h"
#include "Rule.h"
#include "Scheme.h"
#include "Tuple.h"
#include "Database.h"
#include "Interpreter.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include "Graph.h"
#include "Node.h"
using namespace std;

int main(int argc, char* argv[]) {

	ifstream in;
  	in.open(argv[1]);
  	stringstream ss;
  	ss << in.rdbuf();
  	string input = ss.str();
    in.close();

	
  Scanner s = Scanner(input);
  vector t = s.scanToken();
  Parser p = Parser(t);
  p.parse();
  Interpreter i(p.getDatalog());
  i.build_database();
  //cout << "DEBUG db after build: " << i.countTuples() << endl;
  Graph graph = i.makeGraph();
  cout << "Dependency Graph" << endl;
  cout << graph.toString();
  cout << endl;
  i.SCCsi(graph);
  i.eval_rules(graph);
  cout << endl;
  i.eval_queries();
 
  
  

}