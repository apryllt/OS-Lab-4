// list/list.c
// 
// Implementation for linked list.
//
// <Aprille Thomas>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

list_t *list_alloc() { 
  list_t* mylist =  (list_t *) malloc(sizeof(list_t)); 
  if (mylist == NULL){
    return NULL;
  }
  mylist->head = NULL;
  return mylist;
}

void list_free(list_t *l) {
  node_t* current = l->head;
  node_t* temp;
  while (current != NULL){
    temp = current->next;
    free(current);
    current = temp;
  }
  l->head = NULL;
}

void list_print(list_t *l) {
  node_t* current = l->head;
  while (current != NULL){
    printf("%d\n", current->value);
    current = current->next;
  }
}

char * listToString(list_t *l) {
  char* buf = (char *) malloc(sizeof(char) * 10024);
  char tbuf[20];

	node_t* curr = l->head;
  while (curr != NULL) {
    sprintf(tbuf, "%d->", curr->value);
    curr = curr->next;
    strcat(buf, tbuf);
  }
  strcat(buf, "NULL");
  return buf;
}

int list_length(list_t *l) { 
  node_t* current = l->head;
  int count = 0;
  while (current != NULL){
    count += 1;
    current = current->next;
  }
  return count; 
  }

void list_add_to_back(list_t *l, elem value) {
  node_t* new = (node_t*) malloc(sizeof(node_t));
  if (new == NULL){
    return;
  }
  new->value = value;
  new->next = NULL;
  if (l->head == NULL){
    l->head = new;
    return;
  }
  node_t* current = l->head;
  while (current->next != NULL){
    current = current->next;
  }
  current->next = new;
}

void list_add_to_front(list_t *l, elem value) {
     node_t *cur_node = (node_t *) getNode(value);

     /* Insert to front */
     node_t *head = l->head;  // get head of list

     cur_node->next = head;
     l->head = cur_node;
}

node_t * getNode(elem value) {
  node_t *mynode;

  mynode = (node_t *) malloc(sizeof(node_t));
  mynode->value = value;
  mynode->next = NULL;

  return mynode;
}

void list_add_at_index(list_t *l, elem value, int index) {
  if (l->head == NULL && index > 0) {
    printf("Cannot insert at index %d, list empty\n", index);
    //free(new);
    return;
  }
  if (index == 0){
    list_add_to_front(l, value);
    return;
  }
  node_t* new = (node_t*) malloc(sizeof(node_t));
  new->value = value;
  new->next = NULL;
  node_t* current = l->head;
  node_t* prev = NULL;
  int count = 0;
  while (current != NULL){
    
    if (count == index){
      prev->next = new;
      new->next = current;
      return;
    }
    prev = current;
    current = current->next;
    count += 1;
  }
  if (count == index){
    prev->next = new;
  }
  return; 
}

elem list_remove_from_back(list_t *l) { 
  if (l->head == NULL){
    printf("List is empty");
    return -1;
  }
  if (l->head->next == NULL){
    elem val = l->head->value;
    free(l->head);
    l->head = NULL;
    return val;
  }
  node_t* current = l->head;
  node_t* prev = NULL;

  while (current->next != NULL){
    prev = current;
    current = current->next;
  }
  elem val = current->value;
  free(current);
  prev->next = NULL;
  return val;
}

elem list_remove_from_front(list_t *l) { 
  if (l->head == NULL){
    printf("List is empty");
    return -1;
  }
  if (l->head->next == NULL){
    elem val = l->head->value;
    free(l->head);
    l->head = NULL;
    return val;
  }
  elem val = l->head->value;
  node_t* temp = l->head;
  l->head = l->head->next;
  free(temp);
  return val; 
}

elem list_remove_at_index(list_t *l, int index) { 
  if (l->head == NULL){
    printf("List is empty");
    return -1;
  }
  if (index == 0){
    return list_remove_from_front(l);
  }
  int count = 1;
  node_t* current = l->head->next;
  node_t* prev = l->head;
  while (current != NULL){
    if (count == index){
      elem val = current->value;
      prev->next = current->next;
      free(current);
      return val;
    }
    prev = current;
    current = current->next;
    count++;
  }
  printf("%d exceeds list size", index);
  return -1;
}

bool list_is_in(list_t *l, elem value) { 
  node_t* current = l->head;
  while (current != NULL){
    if (current->value == value){
      return true;
    }
    current = current->next;
  }
  return false; 
}
elem list_get_elem_at(list_t *l, int index) { 
  node_t* current = l->head;
  int count = 1;
  while (current != NULL){
    if (count == index){
      return current->value;
    }
    count++;
    current = current->next;
  }
  printf("%d, exceeds list size", index);
  return -1; 
}

int list_get_index_of(list_t *l, elem value) { 
  node_t* current = l->head;
  int count = 0;
  while(current != NULL){
    if (current->value == value){
      return count;
    }
    count++;
    current = current->next;
  }
  printf("Value %d not found", value);
  return -1; 
}

