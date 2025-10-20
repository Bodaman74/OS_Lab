#include "tokenizer.h"
#include <sstream>
#include <cctype>

using namespace std;

// Function implementation - this defines the tokenize function
vector<string> tokenize(const string& input) {
    vector<string> tokens;
    string token;
    bool inQuotes = false;
    char quoteChar = 0;
    
    for (size_t i = 0; i < input.length(); i++) {
        char c = input[i];
        
        if (inQuotes) {
            if (c == quoteChar) {
                inQuotes = false;
                if (!token.empty()) {
                    tokens.push_back(token);
                    token.clear();
                }
            } else {
                token += c;
            }
        } else {
            if (c == '"' || c == '\'') {
                inQuotes = true;
                quoteChar = c;
                if (!token.empty()) {
                    tokens.push_back(token);
                    token.clear();
                }
            } else if (isspace(c)) {
                if (!token.empty()) {
                    tokens.push_back(token);
                    token.clear();
                }
            } else if (c == '|' || c == '>' || c == '<' || c == '&') {
                if (!token.empty()) {
                    tokens.push_back(token);
                    token.clear();
                }
                
                // Handle multi-character operators
                if (c == '>' && i + 1 < input.length() && input[i+1] == '>') {
                    tokens.push_back(">>");
                    i++; // Skip the next character
                } else if (c == '2' && i + 1 < input.length() && input[i+1] == '>') {
                    tokens.push_back("2>");
                    i++;
                } else {
                    // Single character operator
                    tokens.push_back(string(1, c));
                }
            } else {
                token += c;
            }
        }
    }
    
    // Don't forget the last token
    if (!token.empty()) {
        tokens.push_back(token);
    }
    
    return tokens;
}
