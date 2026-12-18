#ifndef LISTS_H
#define LISTS_H

//header of the file that will contain the logic related to using lists

int createUserIfMissing(char *username, Users *users, ErrorInfo *error);
int deleteUserIfExists(char *username, Users *users, ErrorInfo *error);
int addTask(char *username,Categories category,ErrorInfo *error);
int updateTask(char *username,int taskId,bool status,Categories category,ErrorInfo *error);
int removeTask(char *username,int *taskIds,int deleteAmount,Categories category,ErrorInfo *error);
int removeAllTasks(char *username,Categories category,ErrorInfo *error);
int deleteNode(struct Tasks *task, TaskList *taskList,ErrorInfo *error);
int deleteList(TaskList *taskList,ErrorInfo *error);

#endif