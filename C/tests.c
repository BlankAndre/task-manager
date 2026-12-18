#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "errors.h"
#include "lists.h"
#include "storage.h"
#include "testData.h"
#include "types.h"
#include "users.h"

//tests
int testUsers(Users *users, ErrorInfo *error);
int testLists();
int testStorage();

//test helpers
void findHashCollisionsHelper();

//Wil contain the functions related to testing the program 

int main(){
    int errorCode = 0;//could switch this with error->code since most functions will need ErrorInfo
    int errorFinal = 0;
    char testName[64];
    Users users = {0};
    ErrorInfo error = {0};

    //findHashCollisionsHelper();
    errorCode = testUsers(&users,&error);
    memmove(testName,"testUsers",strlen("testUsers") + 1);

    errorCode = testLists(&users,&error);
    memmove(testName,"testLists",strlen("testLists") + 1);

    errorCode = testStorage(&users,&error);
    memmove(testName,"testStorage",strlen("testStorage") + 1);

    if(errorCode != 0){
        printf("\nFAIL: the test \"%s\" ended with error \"%d\"",testName,errorCode);
    }

    return errorFinal;
}

//return 0 : passed
//return 1 test 1: hash
//return 2,3 test 2: getUser
//return 4,5,6 test 3: createUser, getUser
//return 7 test 4: createUser
//return 8,9,10 test 5: deleteUser
//return 11 test 6: getUser
//return 12,13,14 test 7: createUser, getUser, deleteUser
//return 15,16,17 test 8.1: createUser
//return 18,19,20 test 8.2: getUser
//return 21,22,23,24,25,26,27,28,29,30 test 8.3: deleteUser, getUser
//return 31 test 9: deleteUser
int testUsers(Users *users, ErrorInfo *error){

    char *string = "testing";
    //string2,3,4 have the same hashCode == 47
    char *string2 = "ai";
    char *string3 = "cg";
    char *string4 = "ee";
    int length = strlen(string) + 1;
    
    //1 test: is the return value of hash valid
    unsigned int hashValue = hash(string);
    //This will test the if the hash value is less than the value used for the size of the array (0 > n < 64), etc...
    if( !(hashValue > 0 && hashValue < BUCKET_COUNT)) return 1;

    //2 test: is the return value of getUser valid 
    unsigned int secondHash;
    struct UserLists *searchTest = malloc(sizeof(struct UserLists));
    searchTest->username = malloc(length);
    memmove(searchTest->username,string,length);
    users->userCount++;
    users->buckets[hashValue] = searchTest;

    struct UserLists *searchResult = getUser(string,&secondHash,users);
    if(searchResult == NULL){
        free(searchTest->username);
        free(searchTest);
        return 2;
    }
    if(strcmp(searchResult->username,string) != 0){
        free(searchTest->username);
        free(searchTest);
        return 3;
    }
    if(hashValue != secondHash){
        free(searchTest->username);
        free(searchTest);
        return 3;
    }

    free(searchTest->username);
    free(searchTest);
    users->userCount--;
    users->buckets[hashValue] = NULL;

    //3 test: needs to test creating Usernames
    struct UserLists *createResult = createUser(string,users,error);
    int previousUserCount = users->userCount;
    //if it fails this that means either memory allocation error or the username already existed 
    if(createResult == NULL) return 4;


    //if searchUsername returns null then it means it couldn't find the node 
    if(getUser(string,&secondHash,users) == NULL) return 5;

    if(users->userCount - previousUserCount != 0) return 6;
    
    //4: test needs to check if createUser will refuse a username that already exists
    createResult = createUser(string,users,error);
    if(createResult != NULL) return 7;

    //5 test needs to test deletion of the user that was created in the third test
    previousUserCount = users->userCount;
    int deleteResult = deleteUser(string,users,error);

    if(deleteResult < 0) return 8;
    if(previousUserCount - users->userCount != 1) return 9;
    if(users->buckets[hashValue] != NULL) return 10;
    
    //6 test: needs to check if the getUser return value is correct when the list is empty
    searchResult = getUser(string,&secondHash,users);
    if(searchResult != NULL) return 11;

    //7 test: needs to check if the return value of getUser is correct when searching for a string that doesn't exist on a list that is not empty
    createResult = createUser(string,users,error);
    if(createResult == NULL) return 12;

    //7.1 getUser is called on to search for a username that doesn't exist should return NULL (since it doesn't exist)
    searchResult = getUser(string2,&secondHash,users);
    if(searchResult != NULL) return 13;

    deleteResult = deleteUser(string,users,error);
    if(deleteResult < 0) return 14;

    //8: collision test (8.1 createUser, 8.2 getUser, 8.3 deleteUser) 
    //checks that colliding names are linked correctly in the same bucket
    
    //8.1: createUser for test 8 (testData) and check that users are created correctly
    //with hash collisions: next and previous ptr must be linked correctly    
    createResult = createUser(string4,users,error);
    if(createResult == NULL) return 15;
    
    createResult = createUser(string2,users,error);
    if(createResult == NULL) return 16;

    createResult = createUser(string3,users,error);
    if(createResult == NULL) return 17;
    
    //8.2: collision test: getUser for the colliding names from testData,
    //checking that each name returns its own node (not another one in the same bucket)

    //check if the users were added correctly
    searchResult = getUser(string4,&secondHash,users);
    if(searchResult == NULL && strcmp(searchResult->username,string4) != 0) return 18;

    searchResult = getUser(string2,&secondHash,users);
    if(searchResult == NULL && strcmp(searchResult->username,string2) != 0) return 19;
    
    searchResult = getUser(string3,&secondHash,users);
    if(searchResult == NULL && strcmp(searchResult->username,string3) != 0) return 20;

    previousUserCount = users->userCount;

    //the list order right now should be: 4->2->3

    //8.3: collision test: deleteUser for the colliding names from testData,
    //checking that removing a node from the middle, head or tail of the bucket keeps the next and previous ptrs correct

    //delete the middle user
    deleteResult = deleteUser(string2,users,error);
    if(deleteResult != 0) return 21;
    
    searchResult = getUser(string2,&secondHash,users);
    if(searchResult != NULL) return 22;

    struct UserLists *first = getUser(string4,&secondHash,users);
    struct UserLists *second = getUser(string3,&secondHash,users);

    //checks if the next and previous ptr are correct if the middle node is removed
    if(first->nextptr != second || second->previousptr != first || first->previousptr != NULL || second->nextptr != NULL) return 23;

    //delete the node at the end user in the list
    deleteResult = deleteUser(string3,users,error);
    if(deleteResult != 0) return 24;
   
    searchResult = getUser(string3,&secondHash,users);
    if(searchResult != NULL) return 25;

    //checks if the next and previous ptr are correct when only one node remains
    if(first->nextptr != NULL || first->previousptr != NULL) return 26;

    //delete the final remaining node
    deleteResult = deleteUser(string4,users,error);
    if(deleteResult != 0) return 27;
    
    searchResult = getUser(string4,&secondHash,users);
    if(searchResult != NULL) return 28;
    
    if(previousUserCount - users->userCount != 3) return 29;

    if(users->buckets[secondHash] != NULL) return 30;

    //9 test: needs to check if the deleting a user that doesn't exist fails
    deleteResult = deleteUser(string2,users,error);
    if(deleteResult == 0) return 31;
    
    return 0;
}

//TODO: write description that explains the return value
int testLists(Users *users, ErrorInfo *error){
    //TODO: write the test
    //This will test the functions in lists.c

    //1 test : needs to test createUserIfMissing

    //1.1: needs to test if it doesn't create a user if the username already exists and if the error is properly dealt with

    //1.2: needs to test if i can create user if one already exists in both different buckets and in the same bucket


    //2 test: needs to test deleteUserIfExists 

    //2.1: needs to test if deleteUserIfExists can deal with errors correctly and rejects an attempt to delete something that doesn't exist

    //2.2: needs to test if deleteUserIfExists can delete users in a bucket with users already in it (collision)

    //2.3 needs to test if deleteUserIfExists can delete users in a bucket with no more users (only one user in the list)


    //3 test: needs to test addTask
    
    //3.1: needs to test if the addTask can create the task if the user doesn't exist

    //3.2: needs to test if the addTask can create the task if the user already exists but has no tasks

    //3.3: needs to test if the addTask can create the task if the user already exists and already has a task (collision)

    //3.4: verify that tasks are added on to the txt ? i think i should test this in storage


    //4 test: needs to test updateTask
    
    //4.1: needs to test if the updateTask can update a task if only one user exists in the entire list

    //4.2: needs to test if the updateTask can update a task if more than one user exist in list (not collision)

    //4.3: needs to test if the updateTask fails when the user doesn't exist

    //4.4: needs to test if the updateTask can update a task if more than one user exist in the bucket (collision)


    //5 test: needs to test removeTask

    //5.1: needs to test if the removeTask can remove a task if there is only one task in the user

    //5.2: needs to test if the removeTask can remove a task if there are multiple tasks in the user

    //5.3: needs to test if the removeTask fails when given a taskId that doesn't exist

    //5.4: needs to test if the removeTask fails when given an invalid argument (other than taskId)

    //5.5: needs to test if the removeTask fails when given an incorrect category

    //5.6: needs to test multiple valid task deletions 

    //5.7: needs to test multiple invalid task deletions when the tasks ids outnumber the amount of tasks the user has  

    return 0;//if the test doesn't return earlier than this line it means it passed
}

//TODO: write description that explains the return value
int testStorage(){
    //TODO: write the test
    //This will tests the functions in storage.c

    return 0;//if the test doesn't return earlier than this line it means it passed
}

//---------- Case tests bellow this line ---------- 



//========== Test helpers bellow this line ==========

void findHashCollisionsHelper(){
    printf("\n==========\n");
    for (char a = 'a'; a <= 'z'; a++){
        for (char b = 'a'; b <= 'z'; b++){
            char nome[3] = {a, b, '\0'};
            if (hash(nome) == 47){
                printf("%s\n", nome);
            }
        }
    }
    printf("\n==========\n");
}