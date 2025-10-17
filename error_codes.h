#ifndef ERROR_CODES_H
#define ERROR_CODES_H

typedef enum {
    ERR_OK = 0,
    ERR_NO_NODE = 1,
    ERR_MEM = 2,
    ERR_EMPTY_GRAPH = 5,
    ERR_NAME_EXIST = 4,
    ERR_EOF = 3,
    ERR_FROM_TO = 6,
    ERR_INVALID_ARG = 7,
    ERR_EDGE_IS_EXISTS = 8,
    ERR_EDGE_NOT_FOUND = 9,
    ERR_EMPTY_QUEUE = 10,
    ERR_FIND_SCC = 11,
} Err;

#endif
