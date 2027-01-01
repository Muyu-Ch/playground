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

typedef struct Token {
    TokenType type;
    const char *start;
    size_t length;
    struct Token *next;
} Token;

void Free_tokens(Token* head){
    while(head != NULL){
        Token* next = head->next;
        free(head);
        head = next;
    }
}

void Print_tokens(Token* head){
    while(head->next!=NULL){
        head=head->next;
        printf("type:%s    token:'",TokenNames[head->type]);
        for (size_t i=0;i<head->length;i++){
            printf("%c",head->start[i]);
        }
        printf("'\n");
    }
}

Token* tokenize(const char *source) {
    Token* head = malloc(sizeof(Token));
    Token* now = head;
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
                Token* newtoken = malloc(sizeof(Token));
                newtoken->type=type;
                newtoken->start=source+start;
                newtoken->length=current-start;
                newtoken->next=NULL;
                now->next=newtoken;
                now=newtoken;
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
            else if (c=='R'){
                type=TOKEN_RETURN;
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
            else if (c==' ' || c=='\n'/* 是空白字符 */) {
                type=TOKEN_SPACE;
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
    return head; 
}

Token* current;

void Expect(TokenType type){
    if (current->type != type){
        printf("Expected %s, but got %s\n",
        TokenNames[type],
        TokenNames[current->type]);
        exit(1);
    }
    current=current->next;
}
int main(){
    const char *source="Ia12=12;\nRa";
    Token* head = tokenize(source);
    Print_tokens(head);
    Free_tokens(head);
    return 0;
}
