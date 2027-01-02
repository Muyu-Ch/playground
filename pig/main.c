#include<stdio.h>
#include<stdlib.h>
#define True 1
#define False 0

//TOKEN定义-----------------------------------------------------------------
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

//词法分析---------------------------------------------------------------------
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
    struct Token* next;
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
    Token* eof = malloc(sizeof(Token));
    eof->type=TOKEN_EOF;
    eof->start=source+start;
    eof->next=NULL;
    eof->length=current-start;
    now->next=eof;
    return head; 

}

//语法分析----------------------------------------------------------------------------
Token* current;

void Syntax_error(void){
    printf("Syntax error!\n");
    exit(1);
}

void Expect(TokenType type){
    printf("Expect: %-12s Current: %-12s Value: '%.*s'\n",
        TokenNames[type],
        TokenNames[current->type],
        (int)current->length,
        current->start);

    if (current->type != type){
        printf("Expected %s, but got %s\n",
        TokenNames[type],
        TokenNames[current->type]);
        exit(1);
    }
    current=current->next;
}

void Parse_expression(void){
    if(current->type==TOKEN_NUMBER){
        Expect(TOKEN_NUMBER);
    }
    else if (current->type==TOKEN_IDENTIFIER){
        Expect(TOKEN_IDENTIFIER);
    }
    else {
        Syntax_error();
    }
}

void Parse_declaration(void){
    Expect(TOKEN_TYPE);
    Expect(TOKEN_IDENTIFIER);
    Expect(TOKEN_ASSIGN);
    Parse_expression();
    Expect(TOKEN_SEMICOLON);
}

void Parse_assignment(void){
    Expect(TOKEN_IDENTIFIER);
    Expect(TOKEN_ASSIGN);
    Parse_expression();
    Expect(TOKEN_SEMICOLON);
}

void Parse_return(void){
    Expect(TOKEN_RETURN);
    Parse_expression();
    Expect(TOKEN_SEMICOLON);
}

void Parse_statement(void){
    if(current->type==TOKEN_TYPE){
        Parse_declaration();
    }
    else if (current->type==TOKEN_IDENTIFIER){
        Parse_assignment();
    }
    else if (current->type==TOKEN_RETURN){
        Parse_return();
    }
    else{
        Syntax_error();
    }
}

void Parse_program(){
    while(current->type!=TOKEN_EOF){
        Parse_statement();
    }
    Expect(TOKEN_EOF);
    printf("program correct!\n");
}

//语义分析---------------------------------------------------------

//符号串
typedef struct Symbol {
    const char* start;
    size_t length;
    char type;
    int initialized;
    struct Symbol* next;
} Symbol;

Symbol* Find_symbol(Symbol* head,Token *identifier){
     while(head!=NULL){
         int correct=True;
         if(head->start==identifier->start && head->length==identifier->length){
             return head;
         }
         head=head->next;
     }
     printf("no such Symbol found!");
     exit(1);
}

Symbol* current;

void Add_symbol(Token* identifier, char type){
    Symbol* new = malloc(sizeof(Symbol));
    new->name = identifier->start;
    new->length = identifier->length;
    new->type = type;
    new->initialized= False;
    new->next = NULL;
    current->next = new;
    new = current;
}

//main----------------------------------------------------------------
int main(){
    const char *source="Ia12=12;b=a12;Rb;";
    Token* head = tokenize(source);
    current=head->next;
    Parse_program();
    Free_tokens(head);
    return 0;
}
