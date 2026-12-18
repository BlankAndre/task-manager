#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "errors.h"
#include "lists.h"
#include "storage.h"
#include "testData.h"
#include "users.h"

int testHash(Users *users, ErrorInfo *error);
int testCreate();
int testRead();
int testDelete();
int testUpdate();
void findHashCollisionsHelper();


//Wil contain the functions related to testing the program 

int main(){
    int errorCode = 0;//could switch this with error->code since most functions will need ErrorInfo
    int errorFinal = 0;
    char testName[64];
    Users users = {0};
    ErrorInfo error = {0};

    //findHashCollisionsHelper();
    //TODO: call the test functions 
    errorCode = testHash(&users,&error);
    memmove(testName,"testHash",strlen("testHash") + 1);
    //if a test fails I will update the errorFinal so that the it returns the test number where it failed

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
int testHash(Users *users, ErrorInfo *error){
    //TODO: write the test
    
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

    //3 test needs to test creating Usernames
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
int testCreate(){
    //TODO: write the test

    //This will test the creating lists and saving it in the .txt 
    //will have to include a argument just for testing that asks if should write or append
    //or perhaps writes in a diferent txt file just for testing

    return 0;//if the test doesn't return earlier than this line it means it passed
}

//TODO: write description that explains the return value
int testRead(){
    //TODO: write the test

    //This will test reading the txt in normal situations 

    return 0;//if the test doesn't return earlier than this line it means it passed
}

//TODO: write description that explains the return value
int testDelete(){
    //TODO: write the test

    //This will test deleting the txt(parts of it not the whole file), nodes, list(one node or one list or all of them) 
    //in normal situations

    return 0;//if the test doesn't return earlier than this line it means it passed
}

//TODO: write description that explains the return value
int testUpdate(){
    //TODO: write the test

    //This will test the updating the list and txt in normal situations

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