#ifndef USERS_H
#define USERS_H

typedef struct{
    int userCount;

} Users; 

typedef struct{
    TaskList urgent;//don't use the enum value here that would be an error 
    TaskList daily;
    TaskList weekly;
    UserLists *nextptr;
    
} UserLists;



#endif