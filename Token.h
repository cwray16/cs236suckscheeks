#pragma once

#include <string>
#include <sstream>
#include <array>
using namespace std;

array<string,18> names = {"COMMA","PERIOD","Q_MARK","LEFT_PAREN","RIGHT_PAREN","COLON","COLON_DASH","MULTIPLY","ADD","SCHEMES","FACTS","RULES","QUERIES","ID","STRING","COMMENT","UNDEFINED","END"
};

enum TokenType {
	COMMA,
	PERIOD,
	Q_MARK,
	LEFT_PAREN,
	RIGHT_PAREN,
	COLON,
	COLON_DASH,
	MULTIPLY,
	ADD,
	SCHEMES,
	FACTS,
	RULES,
	QUERIES,
	ID,
	STRING,
	COMMENT,
	UNDEFINED,
	END,
};

class Token {
	private:
		TokenType type;
		string value;
		int line;
	
	public:
		Token(TokenType type, string value, int line) : type(type), value(value), line(line){}


		string toString() const {
			stringstream out;
			out << "(" << typeName(type) << "," << "\"" << value << "\"" << "," << line << ")";
			return out.str();
			}

		string typeName(TokenType type) const {
			return names[type];
		}
		
		TokenType getType() const {
			return type;
		}

		string getVal() const {
			return value;
		}

};
