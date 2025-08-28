/**
 * CSC A48 - Intro to Computer Science II
 * 
 * Assignment 3 - Graffit 
 * 
 * This is the file where you will implement your solution for
 * Assignment 3. Please make sure you read through this file carefully
 * and that you understand what is provided and what you need to complete.
 * 
 * You will also need to read the handout carefully. 
 * 
 * Parts where you have to implement functionality are clearly labeled TODO.
 * 
 * Be sure to test your work thoroughly, our testing will be extensive
 * and will check that your solution is *correct*, not only that it
 * provides functionality.
 * 
 * (c) William Song, Mustafa Quraish
 * (c) Charles Xu
 **/

#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_STR_LEN 1024

#ifndef MAT_SIZE
#define MAT_SIZE 3 // A small graph
#endif

typedef struct user_struct
{
  char name[MAX_STR_LEN];
  struct friend_node_struct *friends;
  struct brand_node_struct *brands;
  bool visited;
} User;

typedef struct friend_node_struct
{
  User *user;
  struct friend_node_struct *next;
} FriendNode;

typedef struct brand_node_struct
{
  char brand_name[MAX_STR_LEN];
  struct brand_node_struct *next;
} BrandNode;

FriendNode *allUsers = NULL;

int brand_adjacency_matrix[MAT_SIZE][MAT_SIZE];
char brand_names[MAT_SIZE][MAX_STR_LEN];

/**
 * Given the head to a FriendNode linked list, returns true if a
 * given user's name exists in the list. Returns false otherwise.
 */
bool in_friend_list(FriendNode *head, User *node)
{
  for (FriendNode *cur = head; cur != NULL; cur = cur->next)
  {
    if (strcmp(cur->user->name, node->name) == 0)
    {
      return true;
    }
  }
  return false;
}

/**
 * Given the head to a BrandNode linked list, returns true if a
 * given brand's name exists in the list. Returns false otherwise.
 */
bool in_brand_list(BrandNode *head, char *name)
{
  for (BrandNode *cur = head; cur != NULL; cur = cur->next)
  {
    if (strcmp(cur->brand_name, name) == 0)
    {
      return true;
    }
  }
  return false;
}

/**
 * Given the head to a FriendNode linked list, inserts a given user
 * into the linked list and returns the head of the new linked list.
 * The insertion is done in alphabetical order. If the user already
 * exists, no modifications are made and the list is returned as is.
 */
FriendNode *insert_into_friend_list(FriendNode *head, User *node)
{
  if (node == NULL)
    return head;

  if (in_friend_list(head, node))
  {
    printf("User already in list\n");
    return head;
  }

  FriendNode *fn = calloc(1, sizeof(FriendNode));
  fn->user = node;
  fn->next = NULL;

  if (head == NULL)
    return fn;

  if (strcmp(head->user->name, node->name) > 0)
  {
    fn->next = head;
    return fn;
  }

  FriendNode *cur;
  for (cur = head; cur->next != NULL && strcmp(cur->next->user->name, node->name) < 0;
       cur = cur->next)
    ;

  fn->next = cur->next;
  cur->next = fn;

  return head;
}

/**
 * Given the head to a BrandNode linked list, inserts a given brand into
 * the linked list and returns the head of the new linked list. The
 * insertion is done in alphabetical order. If the brand already exists,
 * no modifications are made and the list is returned as is.
 */
BrandNode *insert_into_brand_list(BrandNode *head, char *node)
{
  if (node == NULL)
    return head;

  if (in_brand_list(head, node))
  {
    printf("Brand already in list\n");
    return head;
  }

  BrandNode *fn = calloc(1, sizeof(BrandNode));
  strcpy(fn->brand_name, node);
  fn->next = NULL;

  if (head == NULL)
    return fn;

  if (strcmp(head->brand_name, node) > 0)
  {
    fn->next = head;
    return fn;
  }

  BrandNode *cur;
  for (cur = head; cur->next != NULL && strcmp(cur->next->brand_name, node) < 0;
       cur = cur->next)
    ;

  fn->next = cur->next;
  cur->next = fn;

  return head;
}

/**
 * Given the head to a FriendNode linked list, removes a given user from
 * the linked list and returns the head of the new linked list. If the user
 * does not exist, no modifications are made and the list is returned as is.
 */
FriendNode *delete_from_friend_list(FriendNode *head, User *node)
{
  if (node == NULL)
    return head;

  if (!in_friend_list(head, node))
  {
    printf("User not in list\n");
    return head;
  }

  if (strcmp(head->user->name, node->name) == 0)
  {
    FriendNode *temp = head->next;
    free(head);
    return temp;
  }

  FriendNode *cur;
  for (cur = head; cur->next->user != node; cur = cur->next)
    ;

  FriendNode *temp = cur->next;
  cur->next = temp->next;
  free(temp);

  return head;
}

/**
 * Given the head to a BrandNode linked list, removes a given brand from
 * the linked list and returns the head of the new linked list. If the brand
 * does not exist, no modifications are made and the list is returned as is.
 */
BrandNode *delete_from_brand_list(BrandNode *head, char *node)
{
  if (node == NULL)
    return head;

  if (!in_brand_list(head, node))
  {
    printf("Brand not in list\n");
    return head;
  }

  if (strcmp(head->brand_name, node) == 0)
  {
    BrandNode *temp = head->next;
    free(head);
    return temp;
  }

  BrandNode *cur;
  for (cur = head; strcmp(cur->next->brand_name, node) != 0; cur = cur->next)
    ;

  BrandNode *temp = cur->next;
  cur->next = temp->next;
  free(temp);

  return head;
}

/**
 * Given a user, prints their name, friends, and liked brands.
 */
void print_user_data(User *user)
{
  printf("User name: %s\n", user->name);

  printf("Friends:\n");
  for (FriendNode *f = user->friends; f != NULL; f = f->next)
  {
    printf("   %s\n", f->user->name);
  }

  printf("Brands:\n");
  for (BrandNode *b = user->brands; b != NULL; b = b->next)
  {
    printf("   %s\n", b->brand_name);
  }
}

/**
 * Given a brand, returns the index of the brand inside the brand_names array.
 * If it doesn't exist in the array, return -1
 */
int get_brand_index(char *name)
{
  for (int i = 0; i < MAT_SIZE; i++)
  {
    if (strcmp(brand_names[i], name) == 0)
    {
      return i;
    }
  }

  printf("Brand '%s' not found\n", name);
  return -1; // Not found
}

/**
 * Given a brand, prints their name, index (inside the brand_names
 * array), and the names of other similar brands.
 */
void print_brand_data(char *brand_name)
{
  int idx = get_brand_index(brand_name);
  if (idx < 0)
  {
    printf("Brand '%s' not in the list.\n", brand_name);
    return;
  }

  printf("Brand name: %s\n", brand_name);
  printf("Brand idx: %d\n", idx);

  printf("Similar brands:\n");
  for (int i = 0; i < MAT_SIZE; i++)
  {
    if (brand_adjacency_matrix[idx][i] == 1 && strcmp(brand_names[i], "") != 0)
    {
      printf("   %s\n", brand_names[i]);
    }
  }
}

/**
 * Read from a given file and populate a the brand list and brand matrix.
 **/
void populate_brand_matrix(char *file_name)
{
  // Read the file
  char buff[MAX_STR_LEN];
  FILE *f = fopen(file_name, "r");
  fscanf(f, "%s", buff);
  char *line = buff;
  // Load up the brand_names matrix
  for (int i = 0; i < MAT_SIZE; i++)
  {
    if (i == MAT_SIZE - 1)
    {
      strcpy(brand_names[i], line);
      break;
    }
    int index = strchr(line, ',') - line;
    strncpy(brand_names[i], line, index);
    line = strchr(line, ',') + sizeof(char);
  }
  // Load up the brand_adjacency_matrix
  for (int x = 0; x < MAT_SIZE; x++)
  {
    fscanf(f, "%s", buff);
    for (int y = 0; y < MAT_SIZE; y++)
    {
      int value = (int)buff[y * 2];
      if (value == 48)
      {
        value = 0;
      }
      else
      {
        value = 1;
      }
      brand_adjacency_matrix[x][y] = value;
    }
  }
}

/**
 * TODO: Complete this function
 * Creates and returns a user.
 */
User *create_user(char *name)
{
  FriendNode* tmp=allUsers;
  while(tmp!=NULL){
    if(strcmp(tmp->user->name,name)==0){
      return NULL;
    }
    tmp = tmp->next;
  }

  User *new_user = (User*)calloc(1,sizeof(User));
  if(new_user ==NULL){
    return NULL;
  }
  
  strcpy(new_user->name,name);
  new_user->brands = NULL;
  new_user->friends = NULL;
  new_user->visited = false;
  allUsers = insert_into_friend_list(allUsers, new_user);

  return new_user;
}

/**
 * TODO: Complete this function
 * Deletes a given user.
 */
int delete_user(User *user)
{
  if(allUsers==NULL || user == NULL){
    return -1;
  }
  if(in_friend_list(allUsers,user)==false){
    return -1;
  }

  FriendNode* tmp = allUsers;
  while(tmp!=NULL){
    tmp->user->friends = delete_from_friend_list(tmp->user->friends,user);
    tmp=tmp->next;
  }

  allUsers = delete_from_friend_list(allUsers,user);  


  FriendNode* fn = user->friends;
  BrandNode* bn = user->brands;
  while (fn!=NULL){
    FriendNode* tmp1 = fn;
    fn=fn->next;
    free(tmp1);
  }      
  while(bn!=NULL){
    BrandNode* tmp2 = bn;
    bn = bn->next;
    free(tmp2);
  }
  free(user);

  return 0;
}

/**
 * TODO: Complete this function
 * Create a friendship between user and friend.
 */
int add_friend(User *user, User *friend)
{
  if(user == NULL || friend==NULL){
    return -1;
  }

  if(in_friend_list(user->friends,friend)==true){
    return -1;
  }

  user->friends= insert_into_friend_list(user->friends,friend);
  friend->friends= insert_into_friend_list(friend->friends,user);

  return 0;
}

/**
 * TODO: Complete this function
 * Removes a friendship between user and friend.
 */
int remove_friend(User *user, User *friend)
{
  if(user == NULL || friend==NULL){
    return -1;
  }

  if(in_friend_list(user->friends,friend)==false){
    return -1;
  }

  user->friends = delete_from_friend_list(user->friends,friend);
  friend->friends = delete_from_friend_list(friend->friends,user);

  return 0;
}

/**
 * TODO: Complete this function
 * Creates a follow relationship, the user follows the brand.
 */
int follow_brand(User *user, char *brand_name)
{
  if(user == NULL){
    return -1;
  }
  if(get_brand_index(brand_name)<0 || get_brand_index(brand_name)>MAT_SIZE){
    return -1;
  }
  if(in_brand_list(user->brands,brand_name)==true){
    return -1;
  }

  user->brands = insert_into_brand_list(user->brands,brand_name);
  return 0;
}

/**
 * TODO: Complete this function
 * Removes a follow relationship, the user unfollows the brand.
 */
int unfollow_brand(User *user, char *brand_name)
{
  if(user == NULL){
    return -1;
  }
  if(get_brand_index(brand_name)<0 || get_brand_index(brand_name)>MAT_SIZE){
    return -1;
  }
  if(in_brand_list(user->brands,brand_name)==false){
    return -1;
  }

  user->brands = delete_from_brand_list(user->brands,brand_name);
  return 0;
}

/**
 * TODO: Complete this function
 * Return the number of mutual friends between two users.
 */
int get_mutual_friends(User *a, User *b)
{
  if(a==NULL || b==NULL){
    return 0;
  }
  int result = 0;
  FriendNode* a_friend = a->friends;
  FriendNode* b_friend = b->friends;

  while(a_friend!=NULL){
    b_friend = b->friends;         

    while(b_friend!=NULL){
      if(a_friend->user == b_friend->user){
        result++;
        break;
      }
      b_friend = b_friend->next;
    }
    a_friend = a_friend->next;
  }
  return result;
}


/**
 * TODO: Complete this function
 * A degree of connection is the number of steps it takes to get from
 * one user to another. Returns a non-negative integer representing
 * the degrees of connection between two users.
 */
int get_degrees_of_connection(User *a, User *b)
{
  if(a==NULL||b==NULL){
    return -1;
  }
  if(a==b){
    return 0;
  }
  FriendNode *tmp = allUsers;
  int num_users = 0;
  while(tmp!=NULL){
    tmp->user->visited = false;
    num_users++;
    tmp=tmp->next;
  }

  User* queue[num_users];
  int distance[num_users];
  int start = 0;
  int end = 0;
  for (int i = 0; i < num_users; i++){
		distance[i] =0;
  }

  queue[end] = a;
  end++;
  a->visited = true;

  while(start!=end){
    User* tmp = queue[start];
    int dis = distance[start];
    start++;

    for(FriendNode* fn = tmp->friends; fn !=NULL; fn=fn->next){
      if(fn->user->visited == false){
        fn->user->visited = true;
        queue[end] = fn->user;
        distance[end] = dis + 1;
        end++;
      }
      if(fn->user == b){
        return dis +1;
      }
    }
  }
  return -1;
}


/**
 * TODO: Complete this function
 * Marks two brands as similar.
 */
void connect_similar_brands(char *brandNameA, char *brandNameB)
{
  if(get_brand_index(brandNameA)<0 || get_brand_index(brandNameB)<0){
    return;
  }
  brand_adjacency_matrix[get_brand_index(brandNameA)][get_brand_index(brandNameB)] = 1;
  brand_adjacency_matrix[get_brand_index(brandNameB)][get_brand_index(brandNameA)] = 1;

}

int get_mutual_brands(BrandNode* a,BrandNode* b){
  if(a==NULL || b==NULL){
    return 0;
  }
  BrandNode *tmp_a = a;
  BrandNode *tmp_b = b;
  int result = 0;

  while(tmp_a != NULL){
    tmp_b = b;
    while(tmp_b!=NULL){
      if(strcmp(tmp_a->brand_name,tmp_b->brand_name)==0){
        result++;
      }
      tmp_b=tmp_b->next;
    }
    tmp_a=tmp_a->next;
  }
  return result;

}


/**
 * TODO: Complete this function
 * Returns a suggested friend for the given user.
 */
User *get_suggested_friend(User *user)
{
  if(user == NULL){
    return NULL;
  }
  FriendNode* tmp = allUsers;
  int most_mutual_brands = -1;
  User *suggested_friend = NULL;

  while(tmp!=NULL){
    if(tmp->user==user||in_friend_list(user->friends, tmp->user)==true){
      tmp=tmp->next;
      continue;
    }
    int mutual_brands=get_mutual_brands(tmp->user->brands,user->brands);
    if(mutual_brands>most_mutual_brands){
      most_mutual_brands = mutual_brands;
      suggested_friend = tmp->user;
    }
    else if(mutual_brands == most_mutual_brands){
      if(strcmp(tmp->user->name, suggested_friend->name) > 0){
        suggested_friend = tmp->user;
      }
    }
    tmp = tmp->next;
  }
  return suggested_friend;
}

/**
 * TODO: Complete this function
 * Adds n suggested friends for the given user.
 * Returns how many friends were successfully followed.
 */
int add_suggested_friends(User *user, int n)
{
  if(user == NULL || n<=0){
    return 0;
  }
  int result = 0;
  for(int i = 0; i<n; i++){
    User *suggested_friend = get_suggested_friend(user);
    if(suggested_friend == NULL){
      break;
    }
    int check = add_friend(user , suggested_friend);
    if(check == 0){
      result++;
    }    
    else{
      break;
    }
  }
  return result;
}

typedef struct brand_detail 
{
  char name[MAX_STR_LEN];
  int score;
  bool follow;
}Brand_info;

Brand_info* create(char* name, int score){
  Brand_info* new_node = (Brand_info*)calloc(1,sizeof(Brand_info));
  if(!new_node){
    return NULL;
  }
  new_node->follow = false;
  new_node->score = score;
  strcpy(new_node->name,name);
  return new_node;
}

/**
 * TODO: Complete this function
 * Follows n suggested brands for the given user.
 * Returns how many brands were successfully followed.
 */
int follow_suggested_brands(User *user, int n)
{
  if(n <= 0||user == NULL){
    return 0;
  }

  Brand_info* array[MAT_SIZE];
  int num_unfollow = 0;
  
  for(int i =0; i<MAT_SIZE; i++){
    if(in_brand_list(user->brands,brand_names[i])==true){
      continue;
    }

    BrandNode *tmp = user->brands;
    int similarity = 0;

    while(tmp != NULL){ 
      int index_followed_brand = get_brand_index(tmp->brand_name);
      if(brand_adjacency_matrix[index_followed_brand][i]==1){
        similarity+=1;
      }
      tmp= tmp->next;
    }
    Brand_info *brand = create(brand_names[i],similarity);
    array[num_unfollow] = brand;
    num_unfollow++;
  }

  int result = 0;
  for(int a =0; a<n;a++){
    int max_index = -1;
    for(int b=0; b< num_unfollow; b++){
      if(array[b]->follow == false){
        if(max_index==-1 || array[b]->score>array[max_index]->score||(array[b]->score == array[max_index]->score&&strcmp(array[b]->name, array[max_index]->name)>0)){
        max_index = b;
        }
      }
    }
    if(max_index == -1){
      break;
    }

    array[max_index]->follow = true;
    user->brands = insert_into_brand_list(user->brands,array[max_index]->name);
    result++;
  }

  return result;
}
