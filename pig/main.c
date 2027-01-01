#include<stdio.h>
#include<stdlib.h>
#define True 1
#define False 0

//type of token
typedef enum {
    TOKEN_NUMBER,
    TOKEN_TYPE,
    TOKEN_IDENTIFIER,
    TOKEN_ASSIGN,
    TOKEN_SEMICOLON,
    TOKEN_SPACE,
    TOKEN_ERROR,
    TOKEN_RETURN,
    TOKEN_EOF
} TokenType;

const char *TokenNames[] = {
    "NUMBER",
    "TYPE",
    "IDENTIFIER",
    "ASSIGN",
    "SEMICOLON",
    "SPACE",
    "ERROR",
    "RETURN",
    "EOF"
};

int Is_digital(char c){
    return(c<='z' && c>='a');
}

int Is_number(char c){
    return(c<='9' && c>='0');
}

int Is_num_continue(char c,TokenType type){
    return(Is_number(c) && type==TOKEN_NUMBER);
}

int Is_ident_continue(char c,TokenType type){
    return((Is_digital(c) || Is_number(c)) && type==TOKEN_IDENTIFIER);
}

struct Token{
    char* name;
    struct Token* next;
};

void Print_tokens(struct Token* head){
    while(head->next!=NULL){
        head=head->next;
        printf("%s\n",head->name);
    }
}

void tokenize(const char *source) {
    int start = 0;
    int current = 0;
    TokenType type = TOKEN_NUMBER;
    int gottoken=False;
    int stop=False;
    while (!stop) {
        if (source[current]=='\0'){
            stop=True;
        }

        char c = source[current];
            
        if(gottoken){
            if(type!=TOKEN_SPACE){
                printf("type:%s    token:'",TokenNames[type]);
                for(int i=start;i<current;i++){
                    printf("%c",source[i]);
                }
                printf("'\n");
            }
            start=current;
            gottoken=False;
        }
        
        if(start==current){
            if (Is_number(c)/* 是数字 */) {
                type=TOKEN_NUMBER;
            }
            else if (Is_digital(c)/* 是小写字母 */) {
                type=TOKEN_IDENTIFIER;
            }
            else if (c=='I' || c=='C'/* 是类型关键字 */) {
                type=TOKEN_TYPE;
                gottoken=True;
            }
            else if (c=='='/* 是等号 */) {
                type=TOKEN_ASSIGN;
                gottoken=True;
            }
            else if (c==';'/* 是分号 */) {
                type=TOKEN_SEMICOLON;
                gottoken=True;
            }
            else if (c==' '/* 是空白字符 */) {
                type=TOKEN_SPACE;
                gottoken=True;
            }
            else if (c=='\n'){
                type=TOKEN_RETURN;
                gottoken=True;
            }
            else {
                type=TOKEN_ERROR;
                gottoken=True;
                // 非法字符
            }
        }

        if(start!=current){
            if (!Is_num_continue(c,type) && !Is_ident_continue(c,type)){
                gottoken=True;
                continue;
            }
        } 
        current++;
    }
}

int main(){
    const char *source="I a12 = 12;";
    tokenize(source);
    return 0;
}
