#ifndef TYPES_H
#define TYPES_H

//will contain the enums, structs that both storage and lists need to use
//this is done to avoid sharing uneeded information to storage 

typedef enum{
    URGENT,
    DAILY,
    WEEKLY,
} Categories;

struct Tasks{
    char *text;
    struct Tasks *nextptr;
    struct Tasks *prevptr;
};

//list of the tasks nodes (each user will have 3 lists one per each field of Categories)
typedef struct{
    struct Tasks *head;
    struct Tasks *tail;
    int activeNodes;
} TaskList;

//node that will contain the task itself as well as the link to the next and previous tasks



#endif  