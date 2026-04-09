#pragma once

#include <string>
#include "Token.h"
#include <cctype>
#include <iostream>
#include <vector>

using namespace std;

class Scanner {
	private:
		string input;
		int token_count;
		int line_num = 1;
		

	public:
		Scanner(const string& input) : input(input) {}

		vector<Token> scanToken() {
		
			vector<Token> tokens;

			string str = input;
			while (!str.empty()){
				//cout << str << endl;
			//remove whitespace from the beginning of input
			while (isspace(str.at(0))) {
				if (str.size() > 0){
					if (str.at(0) == '\n'){
						line_num++;
						
					}
				str = str.substr(1);
				}
				/*else{
					if (str.at(0) == '\n'){
						line_num++;
					}
					
					break;
				}*/
				
			if (int(str.size()) == 0){
				//cout << "here" << endl;
				break;
			}
	
			}
			if (int(str.size()) == 0){
				//cout << "no here" << endl;
				break;
			}
			

			 //comma
                if (str.at(0) == ',') {
					if (str.size() > 1){
					TokenType type = COMMA;
					string value = ",";
					int line = line_num;
					str = str.substr(1);
					tokens.push_back(Token(type, value, line));
					}
					else{
					TokenType type = COMMA;
					string value = ",";
					int line = line_num;
					tokens.push_back(Token(type, value, line));
					break;
					}
				}


			//period
				if (str.at(0) == '.') {
				if (str.size() > 1) {
				TokenType type = PERIOD;
				string value = ".";
				int line = line_num;
				str = str.substr(1);
				tokens.push_back(Token(type, value, line));
				}
				else{
				TokenType type = PERIOD;
				string value = ".";
				int line = line_num;
				tokens.push_back(Token(type, value, line));	
				break;
				}


			}
			
			//qmark

				if (str.at(0) == '?') {
				if (str.size() > 1) {
				TokenType type = Q_MARK;
				string value = "?";
				int line = line_num;
				str = str.substr(1);
				tokens.push_back(Token(type, value, line));
				}
				else{
				TokenType type = Q_MARK;
				string value = "?";
				int line = line_num;
				tokens.push_back(Token(type, value, line));
				break;
				}
			}

			//left paren

				if (str.at(0) == '(') {
				if (str.size() > 1) {
				TokenType type = LEFT_PAREN;
				string value = "(";
				int line = line_num;
				str = str.substr(1);
				tokens.push_back(Token(type, value, line));
				}
				else{
				TokenType type = LEFT_PAREN;
				string value = "(";
				int line = line_num;
				tokens.push_back(Token(type, value, line));	
				break;
				}
				}

			//right paren
			

				if (str.at(0) == ')') {
				if (str.size() > 1) {
				TokenType type = RIGHT_PAREN;
				string value = ")";
				int line = line_num;
				str = str.substr(1);
				tokens.push_back(Token(type, value, line));
				}
				else{
				TokenType type = RIGHT_PAREN;
				string value = ")";
				int line = line_num;
				tokens.push_back(Token(type, value, line));
				break;
				}

				}

			//colon and colon dash
			
				if (str.at(0) == ':') {
					
				 if (str.size() > 1){
					
					if ((str.at(1) == '-') && str.size() > 2) {
						TokenType type = COLON_DASH;
						string value = ":-";
						int line = line_num;
						str = str.substr(2);
						tokens.push_back(Token(type, value, line));
					}
					else if ((str.at(1) == '-') && str.size() <= 2) {
						TokenType type = COLON_DASH;
						string value = ":-";
						int line = line_num;
						tokens.push_back(Token(type, value, line));
						break;
					}

					else{
						
						TokenType type = COLON;
						string value = ":";
						int line = line_num;
						str = str.substr(1);
						tokens.push_back(Token(type, value, line));
					}
				}
						else{
						TokenType type = COLON;
						string value = ":";
						int line = line_num;
						tokens.push_back(Token(type, value, line));	
						break;
						}
					
			   	
					
			}

			// multiply
				
				 if (str.at(0) == '*') {
					if(str.size() > 1){
					 TokenType type = MULTIPLY;
					 string value = "*";
					 int line = line_num;
					 str = str.substr(1);
					 tokens.push_back(Token(type, value, line));
					}
					else{
					 TokenType type = MULTIPLY;
					 string value = "*";
					 int line = line_num;
					 tokens.push_back(Token(type, value, line));
					 break;
					}
				 }

				 //add
				  if (str.at(0) == '+') {
					if(str.size() > 1){
					 TokenType type = ADD;
					 string value = "+";
					 int line = line_num;
					 str = str.substr(1);
					 tokens.push_back(Token(type, value, line));
					}
					else{
					 TokenType type = ADD;
					 string value = "+";
					 int line = line_num;
					 tokens.push_back(Token(type, value, line));
					 break;
					}
				 }

			
				

				//ID
				if (isdigit(str.at(0))){
					
					if (str.size() > 1){
					TokenType type = UNDEFINED;
					string value(1,str.at(0));
					int line = line_num;
					str = str.substr(1);
					tokens.push_back(Token(type,value,line));
					}
					else{
					TokenType type = UNDEFINED;
					string value(1, str.at(0));
					int line = line_num;
					tokens.push_back(Token(type,value,line));
					break;
					}
				}
				if (isalpha(str.at(0))){
					char id[100];
					int i = 0;

					while ((i < int(str.size())) && isalnum(str.at(i))){
						id[i] = str.at(i);
						i++;

					}
					id[i] = '\0';
					string iden(id);
					
					if (!(iden == "Queries" || iden == "Schemes" || iden == "Rules" || iden == "Facts")){
						
						
					
					if (str.size() > iden.size()){
					TokenType type = ID;
					string value = iden;
					int line = line_num;
					str = str.substr(i);
					tokens.push_back(Token(type,value,line));
											

					}
					else{
					TokenType type = ID;
					string value = iden;
					int line = line_num;
					tokens.push_back(Token(type,value,line));

					break;
					}
				}

					 //schemes
				if (str.at(0) == 'S') {
					
					char schemes[8] = "Schemes";
					char buffer[8];
					str.copy(buffer,7,0);
					buffer[7] = '\0';
					string scheme(schemes);
					string buf(buffer);
					if (buf == scheme){
					
					if(str.size() > 7){
					 TokenType type = SCHEMES;
					 string value = "Schemes";
					 int line = line_num;
					 str = str.substr(7);
					 tokens.push_back(Token(type, value, line));
					}
					else{
					 TokenType type = SCHEMES;
					 string value = "Schemes";
					 int line = line_num;
					 tokens.push_back(Token(type, value, line));
					 break;
					}
				 
						
					}
					
					
				}

				//facts
				if (str.at(0) == 'F') {
					char facts[6] = "Facts";
					char buffer[6];
					str.copy(buffer,5,0);
					buffer[5] = '\0';
					string fact(facts);
					string buf(buffer);
					if (buf == fact){
					
					if(str.size() > 5){
					 TokenType type = FACTS;
					 string value = "Facts";
					 int line = line_num;
					 str = str.substr(5);
					 tokens.push_back(Token(type, value, line));
					}
					else{
					 TokenType type = FACTS;
					 string value = "Facts";
					 int line = line_num;
					 tokens.push_back(Token(type, value, line));
					 break;
					}
				 
						
					}
		
				}

				//rules
				if (str.at(0) == 'R') {
					char rules[6] = "Rules";
					char buffer[6];
					str.copy(buffer,5,0);
					buffer[5] = '\0';
					string rule(rules);
					string buf(buffer);
					if (buf == rule){
					
					if(str.size() > 5){
					 TokenType type = RULES;
					 string value = "Rules";
					 int line = line_num;
					 str = str.substr(5);
					 tokens.push_back(Token(type, value, line));
					}
					else{
					 TokenType type = RULES;
					 string value = "Rules";
					 int line = line_num;
					 tokens.push_back(Token(type, value, line));
					 break;
					}
				 
						
					}
					
					
				}
				
				//queries
				if (str.at(0) == 'Q') {
					char queries[8] = "Queries";
					char buffer[8];
					str.copy(buffer,7,0);
					buffer[7] = '\0';
					string querie(queries);
					string buf(buffer);
					if (buf == querie){
					
					if(str.size() > 7){
					 TokenType type = QUERIES;
					 string value = "Queries";
					 int line = line_num;
					 str = str.substr(7);
					 tokens.push_back(Token(type, value, line));
					}
					else{
					 TokenType type = QUERIES;
					 string value = "Queries";
					 int line = line_num;
					 tokens.push_back(Token(type, value, line));
					 break;
					}
				 
						
					}
				
					
				}
					
				}
				//string
				if (str.at(0) == '\''){
					char id[500];
					int i = 1;
					id[0] = '\'';
					int closed = 0;
					int start_line = line_num;
					while ((i < int(str.size()))){
						
						if(str.at(i) == '\''){
							if(i + 1 < int(str.size()) && str.at(i+1) == '\''){
								id[i]='\'';
								id[i+1]='\'';
								i+=2;
							}
							else{
								closed = 1;
								id[i] = '\'';
								i++;
								id[i] = '\0';
								string iden(id);
								TokenType type = STRING;
								string value = iden;
								int line = start_line;
						 		str=str.substr(i);
								tokens.push_back(Token(type,value,line));
								break;
							}
						}
						else{

							id[i] = str.at(i);
							
							if (str.at(i) == '\n'){
								line_num ++;
							}
							i++;

						}
						
					}
					if (!closed) {
					id[i] = '\0';
					string iden(id);
					TokenType type = UNDEFINED;
					string value = iden;
					int line = start_line;
					str = str.substr(i);
					
					tokens.push_back(Token(type,value,line));
					break;
					}
					
					
					
					
				}
//comment
				if (str.at(0) == '#'){
					char id[500];
					int i = 1;
					id[0] = '#';
					int closed = 0;
					int multi = 0;
					while ((i < int(str.size()))){
						
						if (i + 2 < int(str.size()) && (str.at(i-1) == '#' && str.at(i) == '|')){
							id[i] = '|';
							i++;
							multi = 1;
						}
						if(int(str.size()) > i + 1 && (str.at(i) == '|' && str.at(i+1) == '#' )){
								closed = 1;
								id[i] = '|';
								id[i + 1] = '#';
								i+=2;
								id[i] = '\0';
								string iden(id);
								TokenType type = COMMENT;
								string value = iden;
								int line = line_num;
						 		str=str.substr(i);
								//tokens.push_back(Token(type,value,line));
								break;
							}
							
						else{
							if (multi){
							id[i] = str.at(i);
							i++;
							}
							else{
								id[i] = str.at(i);
								
								if (str.at(i) == '\n' ) {
			
									closed = 1;
									
									id[i] = '\0';
									string iden(id);
									TokenType type = COMMENT;
									string value = iden;
									int line = line_num;
						 			str=str.substr(i);
									
									//tokens.push_back(Token(type,value,line));
									//cout << "break here";
									//cout << line_num << endl;
									break;
								}
								
								i++;
							}
							}

			}
			if (!closed && multi) {
					id[i] = '\0';
					string iden(id);
					TokenType type = UNDEFINED;
					string value = iden;
					int line = line_num;
					str = str.substr(i);
					//tokens.push_back(Token(type,value,line));
					//cout << "break multi line" << endl;
					break;
					}
			else if (!closed){					
			id[i] = '\0';
			string iden(id);
			TokenType type = COMMENT;
		    string value = iden;
		    int line = line_num;
			str=str.substr(i);
			//tokens.push_back(Token(type,value,line));
			//cout << "break single line" << endl;
			break;
			}
			
		}

		
		else{
			char ne[10] = {'~','!','@','$','%','^','=','-','"','&'};
			for (int i = 0; i < 10; i++){
				if (ne[i] == str.at(0)){
			
			string iden(1,str.at(0));
			TokenType type = UNDEFINED;
			string value = iden;
			int line = line_num;
			str = str.substr(1);
			tokens.push_back(Token(type,value,line));
			break;
				}
		}
	}
			}
			TokenType type = END;
			string value = "";
			int line = line_num;
			tokens.push_back(Token(type,value,line));
			return tokens;
		}
};
