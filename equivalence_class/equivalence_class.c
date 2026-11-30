#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 12

typedef struct node {
  int data;
  struct node *next;
} node;
typedef struct equivalence {
  node *seq[MAX_SIZE];
  
} equivalence;

void equivalence_init(equivalence *eq)
{
  for (int i = 0; i < MAX_SIZE; i++) {
    eq->seq[i] = NULL;
  }
}

int find(equivalence *eq, int x)
{
  for (int i = 0; i < MAX_SIZE; i++) {
    node *curr = eq->seq[i];

    while (curr != NULL) {
      if (curr->data == x) {
        return i;
      }
      curr = curr->next;
    }
  }

  return -1;
}

void add(equivalence *eq, int x, int y)
{
  node *first = malloc(sizeof(node));
  node *second = malloc(sizeof(node));

  if (first == NULL || second == NULL) {
    free(first);
    free(second);
    return;
  }

  first->data = y;
  first->next = eq->seq[x];
  eq->seq[x] = first;
  second ->data = x;
  second->next = eq->seq[y];
  eq->seq[y] = second;
}

void read_equiv(equivalence *eq, char *filename)
{
  FILE *fpin = fopen(filename, "r");
  int x, y;
  while (fscanf(fpin, "%d %d", &x, &y) == 2) {
    add(eq, x, y);
  }

  fclose(fpin);
}

void show(equivalence *eq) 
{
  for (int i = 0; i < MAX_SIZE; i++) {
    printf("seq[%d]-> ", i);
    
    node *curr = eq->seq[i];
    
    while (curr != NULL) {
      printf("%d", curr->data);
    
      if (curr->next != NULL)
        printf("->");
  
        curr = curr->next;
      }
  
      printf("\n");
  }
}

void dfs(equivalence *eq, int x, int visited[])
{
  visited[x] = 1;
  printf("%d ", x);

  node *curr = eq->seq[x];

  while (curr != NULL) {
    if (!visited[curr->data]) {
      dfs(eq, curr->data, visited);
    }
    curr = curr->next;
  }
}

void class(equivalence *eq) 
{
  int visited[MAX_SIZE] = {0};
  for (int i = 0; i < MAX_SIZE; i++) {
    if (!visited[i]) {
      printf("{ ");
      dfs(eq, i, visited);
      printf("}\n");
    }
  }
}
int main(void)
{
  equivalence eq;
  equivalence_init(&eq);
  read_equiv(&eq, "input.txt");
  show(&eq);
  class(&eq);
}