#include "errors.h"
//This file will include the logic responsible for setting errors and reporting these errors

int setError(ErrorInfo *error, char *functionName,int errorType){
    //TODO: write the logic for error setting

    reportError(error,functionName);//this will print the error message

    return 0;//if sucessfull in setting error
}

int reportError(ErrorInfo *error, char *functionName){
    //TODO: write the logic for error reporting

    return 0;//if sucessfull in reporting error
}