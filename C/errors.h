#ifndef ERRORS_H
#define ERRORS_H

//This file contains errorCodes that i will use in the program as well the declaration of the ErrorInfo struct

//I will add more if needed but for now this is enough to serve as a skeleton
#define ERROR_INVALID_LENGTH -1
#define ERROR_OPERATION_FAILED -2  
#define ERROR_MEMORY_ALLOCATION -4
#define ERROR_TEST_FAILED -5
#define ERROR_INVALID_ARGUMENT -11

typedef struct{
    int code;
    const char *functionName;
    int errorVersion;
}ErrorInfo;


#endif