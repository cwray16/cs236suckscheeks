#include "Database.h"
#include "Datalogprog.h"
#include <map>
#include "Graph.h"

using namespace std;

class Interpreter {
    private:

        Datalog datalog;
        Database database;
        vector<vector<int>> StrongCC;

    public:

        Interpreter(const Datalog& datalog)
    : datalog(datalog) { }

        void build_database(){
            
            for(Predicate i : datalog.getSchemes()){
                  // cout << "SCHEME: '";
    //for(string s : i.getParamsStr()) cout << s << "' '";
    //cout << "'" << endl;
                string name = i.getName();
                Scheme scheme(i.getParamsStr());
                Relation r(name, scheme);
                for(Predicate j : datalog.getFacts()){
                    string fname = j.getName();
                    if(fname == name){
                        Tuple tup(j.getParamsStr());
                        r.addTuple(tup);
                    }
                }
                database.addRelation(r);
                
            }
            

            //cout << database.toString();
            
        }

        Relation eval_query(Predicate query){
            //vector<Predicate> queries = datalog.getQueries();
           // Predicate query = queries.at(0);
            map<string, int> noted;
            Relation r = database.getRelation(query.getName());

            vector<string> vars;
                int indexj = 0;
                for(Parameter j : query.getParamsRaw()){
                   //cout << "this is j" <<j << endl;
                   if(j.is_const()){
                    //type 1
                        
                        r = r.select_const(indexj, j.toString());
                        
                        
                        
                   }
                   else{
                        
                           if(noted.count(j.toString())){
                            r = r.select_var(indexj, noted[j.toString()]);
                           }
                           else{
                                    noted[j.toString()] = indexj;
                                    vars.push_back(j.toString());
                                   
                                }
                            }
                        
                         indexj++;
                        
                        }
                        vector<int> columns;
                        for(string var : vars){
                            columns.push_back(noted[var]);
                        }
                        r = r.project(columns);

                        for(int i = 0; i < vars.size(); i++){
                            r = r.rename(i, vars.at(i));
                        }
                        return r;
                    }
                    
                    
        

    void eval_queries(){
       // cout << "DEBUG tuple count: " << database.countTuples() << endl;
    //cout << "DEBUG relation a size: " << database.getRelation("a").size() << endl;
        cout << "Query Evaluation" << endl;
        for(Predicate i : datalog.getQueries()){
            if(eval_query(i).size()){
            cout << i.toString() << "? Yes(" << eval_query(i).size() << ")" << endl;
            cout << eval_query(i).toString() << endl;
        }
        else{
            cout << i.toString() << "? No" << endl;
        }
    }
    }

    Relation eval_rule(Predicate rule){
            //vector<Predicate> queries = datalog.getQueries();
           // Predicate query = queries.at(0);
            map<string, int> noted;
            Relation r = database.getRelation(rule.getName());

            vector<string> vars;
                int indexj = 0;
                for(Parameter j : rule.getParamsRaw()){
                   //cout << "this is j" <<j << endl;
                   if(j.is_const()){
                    //type 1
                        
                        r = r.select_const(indexj, j.toString());
                        
                        
                        
                   }
                   else{
                        
                           if(noted.count(j.toString())){
                            r = r.select_var(indexj, noted[j.toString()]);
                           }
                           else{
                                    noted[j.toString()] = indexj;
                                    vars.push_back(j.toString());
                                   
                                }
                            }
                        
                         indexj++;
                        
                        }
                        vector<int> columns;
                        for(string var : vars){
                            columns.push_back(noted[var]);
                        }
                        r = r.project(columns);

                        for(int i = 0; i < vars.size(); i++){
                            r = r.rename(i, vars.at(i));
                        }
                        
                        return r;

                    }
                    
    void eval_rules(Graph graph){
       // cout << "DEBUG eval_rules called, db count: " << database.countTuples() << endl;
    //cout << "DEBUG rules size: " << datalog.getRules().size() << endl;
    cout << "Rule Evaluation" << endl;
    for(int SC = 0; SC < StrongCC.size(); SC++){
        int iterations = 0;
        
        //cout << "count beg" << database.countTuples() << endl;
        Relation r;
        bool newtup = true;
        stringstream out;
            out << "SCC: ";
            for(int r = 0; r < StrongCC.at(SC).size(); r++ ){
                out << "R" << StrongCC.at(SC).at(r) << ",";
            }
            string s = out.str();
            s.pop_back();
            cout << s << endl;
    bool selfdep = 0;
    if(StrongCC.at(SC).size() == 1){
        selfdep = graph.self_edge(StrongCC.at(SC).at(0));
    }
    if(StrongCC.at(SC).size() == 1 && !selfdep){
        iterations++;
        Rule i = datalog.getRules().at(StrongCC.at(SC).at(0));
        cout << i.toString() << "." << endl;
            vector<Relation> temp;
        if(i.size() > 1){
            for(Predicate j : i.getPred()){
               r = eval_rule(j);
               //cout << database.getRelation("b").toString() << endl;
               temp.push_back(r);
               //cout << r.toString() << endl;
            }
            for(int k = 1; k < temp.size(); k++){
                
                
   // cout << "BEFORE JOIN scheme: '";
    //for(string s : temp.at(0).getScheme().getNames()) cout << s << "' '";
    //cout << "'" << endl;
    
    temp.at(0) = temp.at(0).join(temp.at(k));
    
    //cout << "AFTER JOIN scheme: '";
    //for(string s : temp.at(0).getScheme().getNames()) cout << s << "' '";
    //cout << "'" << endl;

                //cout << temp.at(0).toString() << endl;
            }
            r = temp.at(0);
            //cout << "after join: " << r.toString() << endl;
            }
            else {
                //cout << "here" << endl;
                //cout << i.getPred().at(0).toString() << endl;
                r = eval_rule(i.getPred().at(0));
                //cout << r.toString() << endl;
            }

            //project
            vector<int> positions;
            for(string p : i.getHead().getParamsStr()){
                for(int j = 0; j < r.getScheme().size(); j++){
                    if(p == r.getScheme().at(j)){
                        positions.push_back(j);
                        break;
                    }
                }
            }
            
            r = r.project(positions);
            //cout << "after project: " << r.toString() << endl;
            //cout << r.toString() << endl;
            
            //rename
            Relation x = database.getRelation(i.getHead().getName());
            //cout << "head" << i.getHead().getName() << endl;
            //cout << "x scheme:" << x.getScheme().at(0) << x.getScheme().at(1) << endl;
            for(int j = 0; j < r.getScheme().size(); j++){
                for(int k = 0; k <i.getHead().getParamsStr().size(); k++){
                if(r.getScheme().getNames().at(j) == i.getHead().getParamsStr().at(k)){
                r = r.rename(j,i.getHead().getParamsStr().at(k));
                }
            }
        }
            r.changeName(x.getName());
            //cout << r.toString() << endl;
            
            //cout << i.toString() << endl;
            
            //cout << "x name:" << x.getName() << endl;
            //cout << "r name:" << r.getName() << endl;
            x = x.unionRel(r);
            database.remove(x);
            database.addRelation(x);
            //cout << "count end" << database.countTuples() << endl;
            //cout << database.getRelation("c").toString() << endl;
            
    }
    else{
        while(newtup) {
            newtup = false;
            iterations++;
        int countbeg = database.countTuples();
        //cout << datalog.getRules().size() << endl;
        
            
        for(int R = 0; R < StrongCC.at(SC).size(); R++){
            Rule i = datalog.getRules().at(StrongCC.at(SC).at(R));
            cout << i.toString() << "." << endl;
            vector<Relation> temp;
            //cout << "here" << endl;
           // cout << i.size() << endl;
            if(i.size() > 1){
            for(Predicate j : i.getPred()){
               r = eval_rule(j);
               temp.push_back(r);
               //cout << r.toString() << endl;
            }
            for(int k = 1; k < temp.size(); k++){
                
                
   // cout << "BEFORE JOIN scheme: '";
    //for(string s : temp.at(0).getScheme().getNames()) cout << s << "' '";
    //cout << "'" << endl;
    
    temp.at(0) = temp.at(0).join(temp.at(k));
    
    //cout << "AFTER JOIN scheme: '";
    //for(string s : temp.at(0).getScheme().getNames()) cout << s << "' '";
    //cout << "'" << endl;

                //cout << temp.at(0).toString() << endl;
            }
            r = temp.at(0);
            //cout << "after join: " << r.toString() << endl;
            }
            else {
                //cout << "here" << endl;
                //cout << i.getPred().at(0).toString() << endl;
                r = eval_rule(i.getPred().at(0));
                //cout << r.toString() << endl;
            }

            //project
            vector<int> positions;
            for(string p : i.getHead().getParamsStr()){
                for(int j = 0; j < r.getScheme().size(); j++){
                    if(p == r.getScheme().at(j)){
                        positions.push_back(j);
                        break;
                    }
                }
            }
            
            r = r.project(positions);
            //cout << "after project: " << r.toString() << endl;
            //cout << r.toString() << endl;
            
            //rename
            Relation x = database.getRelation(i.getHead().getName());
            //cout << "head" << i.getHead().getName() << endl;
            //cout << "x scheme:" << x.getScheme().at(0) << x.getScheme().at(1) << endl;
            for(int j = 0; j < r.getScheme().size(); j++){
                for(int k = 0; k <i.getHead().getParamsStr().size(); k++){
                if(r.getScheme().getNames().at(j) == i.getHead().getParamsStr().at(k)){
                r = r.rename(j,i.getHead().getParamsStr().at(k));
                }
            }
        }
            r.changeName(x.getName());
            //cout << r.toString() << endl;
            
            //cout << i.toString() << endl;
            
            //cout << "x name:" << x.getName() << endl;
            //cout << "r name:" << r.getName() << endl;
            x = x.unionRel(r);
            database.remove(x);
            database.addRelation(x);
            //cout << "count end" << database.countTuples() << endl;
            //cout << database.getRelation("c").toString() << endl;
            

        
        
            
        }
        int countend = database.countTuples();
        //cout << "countbeg: " << countbeg << " countend: " << countend << endl;
        if(countend > countbeg){
            newtup = true;
 
        }
        //countbeg = countend;
    
     } //end rule for loop
    }
    
   stringstream outt;
    outt << iterations <<" passes: ";
    for(int m = 0; m < StrongCC.at(SC).size(); m++ ){
                outt << "R" << StrongCC.at(SC).at(m) << ",";
            }
            string q = outt.str();
            q.pop_back();
            cout << q << endl;;
    }       
} 
            
            


int countTuples(){ return database.countTuples(); }


Graph makeGraph() {
    vector<Rule> rules = datalog.getRules();
    Graph graph(rules.size());
    for(int i = 0; i < rules.size(); i++){
        //cout << "from rule R" << i << ": " << rules.at(i).toString() << endl;
        for(int j = 0; j < rules.at(i).size(); j++){
            //cout << "from body predicate: " << rules.at(i).getPred().at(j).toString() << endl;
            for(int k = 0; k < rules.size(); k++){
                //cout << "to rule R" << k << ": " << rules.at(k).toString() << endl;
                if(rules.at(i).getPred().at(j).getName() == rules.at(k).getHead().getName()) {
                    graph.addEdge(i,k);
                    //cout << "dependency found: (R" << i << ",R" << k << ")" << endl; 
                }
            }
        } 
    }
    return graph;
}

void SCCsi(Graph graph){
    graph.reverse();
    graph.dfsForest_PO();
    graph.dfsForest_SCC();
    StrongCC = graph.get_SCCs();

}



            
};