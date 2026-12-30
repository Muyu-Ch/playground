#include<stdio.h>
#include<stdlib.h>
#define True 1
#define False 0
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
    int type = 0;
    //0:number
    //1:数据类型
    //2:变量
    //3:=
    //4:;
    //5:space
    //6.error
    int gottoken=False;
    while (source[current] != '\0') {

        char c = source[current];
            
        if(gottoken){
            //print the token
            printf("type:%d    token:'",type);
            for(int i=start;i<current;i++){
                printf("%c",source[i]);
            }
            printf("'\n");
            start=current;
            gottoken=False;
        }
        
        if(start==current){
            if (c<='9' && c>='0'/* 是数字 */) {
                type=0;
            }
            else if (c>='a' && c<='z'/* 是小写字母 */) {
                type=2;
            }
            else if (c=='I' || c=='C'/* 是类型关键字 */) {
                type=1;
                gottoken=True;
            }
            else if (c=='='/* 是等号 */) {
                type=3;
                gottoken=True;
            }
            else if (c==';'/* 是分号 */) {
                type=4;
                gottoken=True;
            }
            else if (c==' '/* 是空白字符 */) {
                type=5;
                gottoken=True;
            }
            else {
                type=6;
                gottoken=True;
                // 非法字符
            }
        }

        if(start!=current){
            if(!(c<='9' && c>='0' && type==0/* 是数字 */) && !(c>='a' && c<='z' && type==2/* 是小写字母 */)){
                gottoken=True;
                continue;
            }
        } 
        current++;
    }
}

int main(){
    const char *source="I a = 12; ";
    tokenize(source);
    return 0;
}
