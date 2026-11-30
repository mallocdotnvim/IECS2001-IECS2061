#include <iostream>
#include <cstdlib>

using namespace std;

typedef struct node {
  int value;
  struct node *next;
} node;


typedef struct linked_list {
  node *head;
  size_t size;
} linked_list;


node *nodegen(int value)
{
  node *newnode = (node *)malloc(sizeof(node));
  newnode->value = value, newnode->next = NULL;
  return newnode;
}

node *add(linked_list *ll, int value)
{
  node *newnode = nodegen(value);
  if (ll->head == NULL) ll->head = newnode;
  else {
    node *curr = ll->head;
    while (curr->next) {
      curr = curr->next;
    }
    curr->next = newnode;
  }

  ll->size++;
  return ll->head;
}

node *del(linked_list *ll, size_t pos)
{
  if (ll->head == NULL || pos < 1) return ll->head;
  if (pos == 1) {
    node *temp = ll->head;
    ll->head = ll->head->next;
    free(temp);
    ll->size--;
    return ll->head;
  }

  node *curr = ll->head;

  for (size_t i = 1; i < pos - 1; i++) {
    if (curr->next == NULL) return ll->head;
    curr = curr->next;
  }
  
  if (curr->next == NULL) return ll->head;
  node *temp = curr->next;
  curr->next = temp->next;
  free(temp);

  ll->size--;
  return ll->head;
}

node *insert(linked_list *ll, int value, size_t pos)
{
  if (pos < 1) return ll->head;

  node *newnode = nodegen(value);

  if (pos == 1) {
    newnode->next = ll->head;
    ll->head = newnode;
    ll->size++;
    return newnode;
  }

  node *curr = ll->head;
  for (size_t i = 1; i < pos - 1; i++) {
    if (curr == NULL) {
      free(newnode);
      return ll->head;
    }
    curr = curr->next;
  }
  if (curr == NULL) {
    free(newnode);
    return ll->head;
  }

  newnode->next = curr->next;
  curr->next = newnode;
  ll->size++;
  return ll->head;
}


void edit(linked_list *ll, int value, size_t pos)
{
  if (pos < 1) return;

  node *curr = ll->head;
  for (size_t i = 1; i < pos; i++) {
    if (curr == NULL) return;
    curr = curr->next;
  }

  if (curr != NULL) {
    curr->value = value;
  }
}

node *reverse(linked_list *ll)
{
  node *prev = NULL, *curr = ll->head;

  while (curr) {
    node *temp = curr->next;
    curr->next = prev;
    prev = curr;
    curr = temp;
  }
  ll->head = prev;
  return ll->head;
}

node *concat(linked_list *a, linked_list *b)
{
  if (b->head == NULL) return a->head;

  if (a->head == NULL) {
    a->head = b->head;
    a->size = b->size;
    return a->head;
  }

  node *curr = a->head;
  while (curr->next != NULL) {
    curr = curr->next;
  }

  curr->next = b->head;
  a->size += b->size;
  return a->head;
}

void show(linked_list *ll) {
  node *curr = ll->head;
  while (curr != NULL) {
    cout << curr->value << "->";
    curr = curr->next;
  }
  cout << "\n";
  return;
}

int main(void)
{
  linked_list ll = {NULL, 0};
  linked_list ll2 = {NULL, 0};

  int choice, value;
  size_t pos;

  do {
    cout << "\n===== Linked List =====\n";
    cout << "1. Add\n";
    cout << "2. Delete\n";
    cout << "3. Insert\n";
    cout << "4. Edit\n";
    cout << "5. Reverse\n";
    cout << "6. Length\n";
    cout << "7. Concatenate\n";
    cout << "8. Show\n";
    cout << "0. Exit\n";
    cout << "Choice: ";

    cin >> choice;

    switch (choice) {
      case 1:
        cout << "Value: ";
        cin >> value;
        add(&ll, value);
        break;

      case 2:
        cout << "Position: ";
        cin >> pos;
        del(&ll, pos);
        break;

      case 3:
        cout << "Value: ";
        cin >> value;
        cout << "Position: ";
        cin >> pos;
        insert(&ll, value, pos);
        break;

      case 4:
        cout << "New value: ";
        cin >> value;
        cout << "Position: ";
        cin >> pos;
        edit(&ll, value, pos);
        break;

      case 5:
        reverse(&ll);
        cout << "List reversed.\n";
        break;

      case 6:
        cout << "Length: " << ll.size << '\n';
        break;

      case 7:
        cout << "Enter values for the second list (-1 to stop):\n";

        while (true) {
          cin >> value;

          if (value == -1)
            break;

          add(&ll2, value);
        }

        concat(&ll, &ll2);

        ll2.head = NULL;
        ll2.size = 0;

        break;

      case 8:
        show(&ll);
        break;

      case 0:
        cout << "Exiting...\n";
        break;

      default:
        cout << "Invalid choice.\n";
    }

  } while (choice != 0);


  node *curr = ll.head;

  while (curr != NULL) {
    node *temp = curr;
    curr = curr->next;
    free(temp);
  }

  return 0;
}