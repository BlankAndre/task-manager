#ifndef USERS_H
#define USERS_H
#define BUCKET_COUNT 64

typedef struct UserLists{
    char *username;
    TaskList urgent;//don't use the enum value here that would be an error 
    TaskList daily;
    TaskList weekly;
    struct UserLists *nextptr;
    struct UserLists *previousptr;
} UserLists;

typedef struct{
    int userCount;
    struct UserLists *buckets[BUCKET_COUNT];
} Users; 

unsigned int hash(const char *s);
struct UserLists *getUser(const char *string,unsigned int *hashCode, Users *users);
struct UserLists *createUser(const char *string, Users *users, ErrorInfo *error);
int deleteUser(const char *string,Users *users,ErrorInfo *error);

#endif