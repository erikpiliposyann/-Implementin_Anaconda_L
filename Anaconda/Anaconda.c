#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define BUFFSIZE 1024
#define MAX_TOKENS 1000

char buffer[BUFFSIZE];


typedef enum {
    TOKEN_ADD,      // +
    TOKEN_SUB,      // -
    TOKEN_MUL,      // *
    TOKEN_DIV,      // /
    TOKEN_ASSIGN,   // =
    TOKEN_SEMI,     // ;

    TOKEN_LPAREN,   // (
    TOKEN_RPAREN,   // )

    TOKEN_LBRACE,   // {
    TOKEN_RBRACE,   // }

    TOKEN_ID,       // Identifier
    TOKEN_PRINT,    // print
    TOKEN_IF,       // if
    TOKEN_WHILE,    // while
    TOKEN_FOR,      // for

    TOKEN_INT,      // int
    TOKEN_DOUBLE,   // double
    TOKEN_STRING,   // string

    TOKEN_MAGIC,
    TOKEN_UNKNOWN,

    TOKEN_ELSE,     // else
    TOKEN_DCUETON,  // :

    TOKEN_LTHEN,    // <
    TOKEN_GTHEN,    // >

    TOKEN_LSTRING,  // String Literal

    TOKEN_EQ,       // ==
    TOKEN_NEQ,      // !=
    TOKEN_LTE,      // <=
    TOKEN_GTE,      // >=

    TOKEN_COMMA     // ,

} TokenType;

typedef struct Node {
    TokenType token;
    char* name;
} Node;

Node tokens[MAX_TOKENS];
int token_count = 0;

int pos; // Current position of tokens

Node peek() {
    return tokens[pos];
}
Node advance() {
    Node temp = tokens[pos];
    pos++;
    return temp;
}

void scan_line(char* line) {
    int i = 0;
    while (line[i] != '\0') {
        // $
        if(line[i] == '$'){
            Node n;
            n.token = TOKEN_ADD;
            n.name = "$"; 
            tokens[token_count] = n;
            token_count++;
        }
        // ~
        else if(line[i] == '~'){
            Node n;
            n.token = TOKEN_SUB;
            n.name = "~"; 
            tokens[token_count] = n;
            token_count++;
        }
        // #
        else if(line[i] == '#'){
            Node n;
            n.token = TOKEN_MUL;
            n.name = "#"; 
            tokens[token_count] = n;
            token_count++;
        }
        // @
        else if(line[i] == '@'){
            Node n;
            n.token = TOKEN_DIV;
            n.name = "@"; 
            tokens[token_count] = n;
            token_count++;
        }
        // =
        else if(line[i] == '='){
            Node n;
            n.token = TOKEN_ASSIGN;
            n.name = "="; 
            tokens[token_count] = n;
            token_count++;
        }
        // ;
        else if(line[i] == ';'){
            Node n;
            n.token = TOKEN_SEMI;
            n.name = ";"; 
            tokens[token_count] = n;
            token_count++;
        }
        // (
        else if(line[i] == '('){
            Node n;
            n.token = TOKEN_LPAREN;
            n.name = "("; 
            tokens[token_count] = n;
            token_count++;
        }
        // )
        else if(line[i] == ')'){
            Node n;
            n.token = TOKEN_RPAREN;
            n.name = ")"; 
            tokens[token_count] = n;
            token_count++;
        }
        // {
        else if(line[i] == '{'){
            Node n;
            n.token = TOKEN_LBRACE;
            n.name = "{"; 
            tokens[token_count] = n;
            token_count++;
        }
        // }
        else if(line[i] == '}'){
            Node n;
            n.token = TOKEN_RBRACE;
            n.name = "}"; 
            tokens[token_count] = n;
            token_count++;
        }
        // >
        else if(line[i] == '>'){
            Node n;
            n.token = TOKEN_GTHEN;
            n.name = ">";
            tokens[token_count] = n;
            token_count++;
        }
        // < 
        else if(line[i] == '<'){
            Node n;
            n.token = TOKEN_LTHEN;
            n.name = "<";
            tokens[token_count] = n;
            token_count++;
        }
        // ""
        else if(line[i] == '"'){
            int j = i + 1;
            int k = 0;
            char string[64];
            while (line[j] != '"'){
                string[k] = line[j];
                j++;
                k++;
            }
            string[k] = '\0';
            Node n;
            n.token = TOKEN_LSTRING;
            n.name = malloc(strlen(string) + 1);
            strcpy(n.name, string);
            tokens[token_count] = n;
            token_count++;
            
            j++;
            i = j;
            continue;         
        }
        // word
        if(isalpha(line[i])){
            char word[64];
            int j = i;
            int k = 0;
            while(isalpha(line[j])){
                if(line[j] == ' ' || line[j] == ';' || line[j] == '('){
                    break;
                }
                word[k] = line[j];
                j++;
                k++;
            }
            word[k] = '\0';

            Node n;
            if (strcmp(word, "print") == 0) {
                n.token = TOKEN_PRINT;
            } 
            else if(strcmp(word, "if") == 0){
                n.token = TOKEN_IF;
            }
            else if(strcmp(word, "else") == 0){
                n.token = TOKEN_ELSE;
            }
            else if(strcmp(word, "for") == 0){
                n.token = TOKEN_FOR;
            }
            else if(strcmp(word, "while") == 0){
                n.token = TOKEN_WHILE;
            }
            else{
                n.token = TOKEN_ID;  
            }
            n.name = malloc(strlen(word) + 1);
            strcpy(n.name, word);

            tokens[token_count] = n;
            token_count++;

            i = j;
            continue;
        }
        // number
        if(isdigit(line[i])){
            char num[64];

            int j = i;
            int k = 0;

            while (isdigit(line[j])){
                num[k] = line[j];
                j++;
                k++;
            }
            num[k] = '\0';

            Node n;
            n.token = TOKEN_INT;
            n.name = malloc(strlen(num) + 1);
            strcpy(n.name, num);

            tokens[token_count] = n;
            token_count++;

            i = j;
            continue; 
        }


        i++;
    }
}

void File_Buffer(){
    FILE* stream = fopen("anaconda.an", "r");
	
	if (stream == NULL) {
        printf("File doesn't open\n");
        exit(1);
    }

	while(fgets(buffer,BUFFSIZE,stream)){
		scan_line(buffer);
	}

	fclose(stream);
}

int main() {
    File_Buffer();



    return 0;
}
