#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include "errors.h"
#include "storage.h"
#include "types.h"
#include "users.h"
#include "lists.h"

//Operations on the in-memory task lists (add, move, search, remove tasks). No file I/O.

//also every function will include ErrorInfo error as arg so i won't meantion that in the TODO:

struct UserLists *createUserIfMissing(char *username, Users *users, ErrorInfo *error){
    //TODO:
    //createUserIfMissing: receives username
    //calls createUser and handles the error it might receive 

    return NULL;
}

int deleteUserIfExists(char *username, Users *users, ErrorInfo *error){
    //TODO:
    //deleteUserIfExists: receives username
    //calls deleteUser and handles the error it might have 

    return error->code;
}

int addTask(char *username,Categories category,ErrorInfo *error){
    //TODO: 
    //addTask: receives a username and the category
    //asks createUserIfMissing for the node with that specific username 
    //and the places the task based on the category
    //calls a storage.c function to add the task onto the txt
    return error->code;
}

int updateTask(char *username,int taskId,bool status,Categories category,ErrorInfo *error){
    //TODO: 
    //updateTask : receives username, status, taskId and category
    //asks getUser for the node with that specific username
    //check the specified taskList using category until you find a comparison or reach the of the list
    //update the values 
    //call storage.c function to alter the txt
    return error->code;
}

int removeTask(char *username,int *taskIds,int deleteAmount,Categories category,ErrorInfo *error){
    //TODO: 
    //removeTask: receives a username, taskId, deleteAmount and the category
    //asks getUser for the node with that specific username 
    //compares nodes tasksId until it finds a match 
    //in case it can't find the specific task warn the user with printf(?) and continue onto the next
    //calls deleteNode passing the node that matches 
    //repeats the steps above until it has iterated deleteAmount amount of times
    return error->code;
}

int removeAllTasks(char *username,Categories category,ErrorInfo *error){
    //TODO:
    //removeAllTasks: receives a username, category
    //asks getUser for the node with that specific username
    //calls deleteNode and passes a Task node that belongs to the taskList specified in the argument
    //no need to taskList = NULL that is will be done by deleteNode
    return error->code;
}

int deleteNode(struct Tasks *task, TaskList *taskList,ErrorInfo *error){
    //TODO:
    //deleteNode: receives one node struct Task and one list TaskList
    //checks if TaskList is NULL (not sure if should do this since that way i would be checking everytime and that would be redudant)
    //updates the next and previous pointers of the neighbor nodes that belong to the same Task to not include the node to be deleted
    //deletes the node struct Task that it received as an argument
    //calls storage.c function to remove the task from the txt
    //if the last node was deleted from the list taskList = NULL    
    return error->code;
}

int deleteList(TaskList *taskList,ErrorInfo *error){
    //TODO:
    //deleteList: receives TaskList
    //checks if the TaskList is null
    //calls deleteNode on a loop to delete every node on the list
    return error->code;
}