#include<stdio.h>
#include<stdlib.h>
//definition of Token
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
    char* token = malloc(sizeof(char)*100);//the max num of a token is 100 chars

    while (source[current] != '\0') {

        char c = source[current];
        
        if (c<='9' && c>='0'/* 是数字 */) {
            printf("%c %s\n",c,"number");
        }
        else if (c>='a' && c<='z'/* 是小写字母 */) {
            printf("%c %s\n",c,"a-z");
        }
        else if (c>='A' && c<='Z'){
            printf("%c %s\n",c,"A-Z");
        }
        else if (c=='I' || c=='C'/* 是类型关键字 */) {
            printf("%c %s\n",c,"type");
        }
        else if (c=='='/* 是等号 */) {
            printf("%c %s\n",c,"=");
        }
        else if (c==';'/* 是分号 */) {
            printf("%c %s\n",c,";");
        }
        else if (c==' '/* 是空白字符 */) {
            printf("%c %s\n",c,"space");
        }
        else {
            printf("uncurrect!!!\n");
            // 非法字符
        }
        current++;
        start = current;
    }
}

int main(){
    const char *source="asdflk2jij 2oij isdahfo 2139u3io4nrtoiuehafo 10983yu";
    tokenize(source);
    
    struct Token* head = malloc(sizeof(struct Token));

    Print_tokens(head);
    return 0;
}
