#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fnmatch.h>

#define BLUE   "\033[1;34m"
#define GREEN  "\033[1;32m"
#define CYAN   "\033[1;36m"
#define RESET  "\033[0m"
#define RED    "\033[31m"
#define YELLOW "\033[33m"
#define PINK   "\033[38;5;175m"
#define GRAY   "\033[38;5;248m"

#define BRANCH "├─ "
#define LAST   "└─ "
#define PIPE   "│  "
#define SPACE  "   "

typedef enum {
    NORMAL,
    SHOW_HIDDEN,
    RECURSE_HIDDEN
} TreeMode;

typedef struct Node {
    char *name;
    int is_dir;
    struct Node **children;
    int child_count;
    int capacity;
} Node;

Node *new_node(const char *name, int is_dir) {
    Node *node = malloc(sizeof(Node));

    if (node == NULL) {
        return NULL;
    }

    node->name = strdup(name);

    if (node->name == NULL) {
        free(node);
        return NULL;
    }

    node->is_dir = is_dir;
    node->children = NULL;
    node->child_count = 0;
    node->capacity=0;
    return node;
}

int add_child(Node *father, Node *child) {
    if (father == NULL || child == NULL || !father->is_dir) {
        return 0;
    }

    if(father->capacity==father->child_count){
      int new_capacity = father->capacity == 0
                         ? 1
                         : father->capacity * 2;

      Node **tmp = realloc(
        father->children,
        new_capacity* sizeof(Node *)
      );

      if (tmp == NULL) {
        return 0;
      }

      father->capacity=new_capacity;
      father->children = tmp;
    }  

    father->children[father->child_count] = child;
    father->child_count++;

    return 1;
}

void tree(const char *path,Node* father,TreeMode mode){
  DIR* dir = opendir(path);

  if (dir == NULL) {
    perror("opendir");
    return;
  }
  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL) {
    if (strcmp(entry->d_name, ".") == 0 ||
      strcmp(entry->d_name, "..") == 0) {
      continue;
    }
        
    if (mode==NORMAL && entry->d_name[0]=='.') {
      continue;
    }

    Node* newnode = new_node(
      entry->d_name,
      entry->d_type==DT_DIR
    );

    if (newnode == NULL) {
      fprintf(stderr, "Failed to allocate node\n");
      break;
    }

    if(!add_child(father,newnode)){
      free(newnode->name);
      free(newnode);
      continue;
    }

    if (entry->d_type == DT_DIR){  
      char subpath[4096];

      snprintf(subpath, sizeof(subpath), "%s/%s",
        path, entry->d_name);

      if (newnode->name[0] != '.' ||
        mode == RECURSE_HIDDEN) {
        tree(subpath, newnode, mode);
      }  
    } 
  }
  closedir(dir);
}

void get_color(Node* node, const char* colors,char* result, size_t size){
  if(node->is_dir){
    snprintf(result,size,"1;34");
    return;
  } 

  if(!colors) return;

  char* copy = strdup(colors); 
  if(!copy){return;}
  
  char* rule = strtok(copy,":");
  char* color=NULL;
  
  while(rule){
    char* eq = strchr(rule,'=');

    if(eq){
      *eq='\0';
      if(fnmatch(rule,node->name,0)==0){
        color=eq+1;
      }
    }

    rule=strtok(NULL,":");
  }

  snprintf(result,size,"%s",color ? color : "");
  free(copy);
}

void draw(Node* root,const char* prefix,int is_last,const char* colors){
  char result[64]="";
  get_color(root,colors,result,sizeof(result));

  printf(
    "%s%s\033[%sm%s%s\n",
    prefix,
    is_last ? LAST : BRANCH,
    result,
    root->name,
    RESET
  ); 

  const char *extension = is_last ? SPACE : PIPE;

  char *nexttext = malloc(
    strlen(prefix) + strlen(extension) + 1
  );

  if (nexttext == NULL) {
    return;
  }

strcpy(nexttext, prefix);
strcat(nexttext, extension);

for (int i = 0; i < root->child_count; i++) {
  draw(
    root->children[i],
    nexttext,
    i == root->child_count - 1,
    colors
  );
}

free(nexttext);
  return;
}

void draw_tree(Node* root,const char* colors){
  printf(BLUE "%s" RESET "\n", root->name);

  const char* begin="  ";

  if(root->child_count==0){
    return;
  }
  for(int i=0;i<root->child_count-1;i++){
    draw(root->children[i],begin,0,colors);
  }
  draw(root->children[root->child_count-1],begin,1,colors);
  return;
}

void free_tree(Node *root) {
    if (root == NULL) {
        return;
    }

    for (int i = 0; i < root->child_count; i++) {
        free_tree(root->children[i]);
    }

    free(root->children);
    free(root->name);
    free(root);
}

int main(int argc, char *argv[]) {
  char cwd[4096];
  const char *path;

  if (argc > 1) {
    path = argv[1];
  } else {
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
      perror("getcwd");
      return EXIT_FAILURE;
    }

    path = cwd;
  }
  Node *root = new_node(path, 1);

  if (root == NULL) {
    return EXIT_FAILURE;
  }

  if (argc == 3) {
    if (strcmp(argv[2],"-a") == 0){
      tree(argv[1],root,SHOW_HIDDEN);
    }

    if (strcmp(argv[2],"-aa")==0){
      tree(argv[1],root,RECURSE_HIDDEN);
    }
  } 

  else if(argc==2) {
    tree(argv[1],root,NORMAL);          
  }

  else{
    tree(path, root,NORMAL); 
  }

  char* colors = getenv("EZA_COLORS");
  draw_tree(root,colors);
  free_tree(root);
  return 0;
}
