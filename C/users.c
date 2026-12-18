#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "errors.h"//check if the file returns any type of error if not remove this include
#include "lists.h"
#include "users.h"

//This file will contain the logic around creating hash, searching the "bucket" array, creating and deleting users

unsigned int hash(const char *s){
    unsigned int h = 5381;
    int c;
    
    while ((c = *s++)){
        h = h * 33 + c;
    }

    return h % BUCKET_COUNT;
}

//could alter the function name for getUsername not sure which is best since this function does return the node 
//though the name would imply that it's getting the username instead of the user itself could just use getUser instead
struct UserLists *getUser(const char *string,unsigned int *hashCode, Users *users){
    //since this doesn't have "errors" that would make it end it won't have ErrorInfo *error as an arg
    *hashCode = hash(string);

    //node != NULL protects in case of the buckets[hashCode] not existing and thus being NULL
    for(struct UserLists *node = users->buckets[*hashCode]; node != NULL; node = node->nextptr){
        if(strcmp(string,node->username) == 0){
            return node;
        }
    }
    
    return NULL;
}

struct UserLists *createUser(const char *string, Users *users, ErrorInfo *error){
    unsigned int hashCode;

    //UserLists *existingUser  = searchUsername(string,&hashCode,users);
    //if this username already exists refuse the request
    if(getUser(string,&hashCode,users) != NULL){
        //TODO: set error ERROR_OPERATION_FAILED
        return NULL;
    }

    struct UserLists *node = malloc(sizeof(struct UserLists));
    if(node == NULL){
        //TODO: set error ERROR_MEMORY_ALLOCATION
        return NULL;
    }

    int length = strlen(string) + 1;
    node->username = malloc(length);
    if(node->username == NULL){
        //TODO: set error ERROR_MEMORY_ALLOCATION
        return NULL;
    }

    //TODO: check this block again i altered the fields in UserLists and need to check if this is still correct
    if(users->buckets[hashCode] == NULL){
        users->buckets[hashCode] = node;
        node->nextptr = NULL;
        node->previousptr = NULL;
    }else{
        struct UserLists *previousNode = users->buckets[hashCode];
        while(previousNode->nextptr != NULL){
            previousNode = previousNode->nextptr;
        }
        previousNode->nextptr = node;
        node->previousptr = previousNode;
    }

    node->nextptr = NULL;
    memmove(node->username,string,length);
    users->userCount++;
    return node;
}

//TODO: fix the description its wrong now that i had to fix the function
//TODO: change descreption "function from list.c" with the actual name of the function
//Receives a node to delete, and attempts to delete it by freeing the char *username and the node itself
//decrements userCount as well as calling a function from list.c to delete the TaskList associated with that username
int deleteUser(const char *string,Users *users,ErrorInfo *error){
    
    //TODO: write logic that frees one single user (node), makes sure that all other nodes are linked correctly
    //and updates the userCount

    unsigned int hashCode;
    struct UserLists *node = getUser(string,&hashCode,users);

    if(node != NULL){
        //this block reconnects the other users that remain to ensure that no memory is left orphan
        if(node->previousptr != NULL || node->nextptr != NULL){
            if(node->previousptr == NULL){//if the node is at the begining of the list
                node->nextptr->previousptr = NULL;//NULL <- c <- n => NULL <- n
            }else{
                node->previousptr->nextptr = node->nextptr;// p -> c -> n => p -> n
            }
        
            if(node->nextptr == NULL){//if the node is at the end of the list
                node->previousptr->nextptr = NULL;
            }else{
                node->nextptr->previousptr = node->previousptr;//p <- c <- n => p <- n
            }
        }else{
            //TODO: write logic in case there is only one node in this index of bucket 
            //i have to make it so the bucket[hashCode] == NULL at the end
            users->buckets[hashCode] = NULL;
        }

        //TODO: call list.c function to delete all TaskList inside of UserLists
        free(node->username);
        free(node);
        users->userCount--;
    }else{
        //TODO: set error for ERROR_OPERATION_FAILED
        //not sure if need to set error in this case i think simply returning the error code would be better
        return ERROR_OPERATION_FAILED;
    }

    return 0;
}